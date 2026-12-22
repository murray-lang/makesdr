#pragma once

#include <settings/persist/SettingsObserverT.h>
#include <settings/model/proto/ProtobufIo.h>
#include <settings/model/update/MessageTraverser.h>
#include <storage/FileStore.h>
#include <storage/record/FramedRecord.h>
#include <thread/Mutex.h>
#include <thread/Runnable.h>
#include <thread/Thread.h>
#include <thread/WaitCondition.h>
#include <time/Timestamp.h>

#include <atomic>
#include <cstdint>

enum class SettingsLoadResult
{
  OK,
  NOT_FOUND,    // No saved settings
  INVALID,      // A file exists but is corrupt, truncated or of the wrong type
  UNAVAILABLE,  // Storage couldn't be read
};

enum class SettingsSaveResult
{
  OK,
  ENCODE_FAILED,
  WRITE_FAILED,
};

/**
 * Saves a radio's settings to a file some time after they change, and loads
 * them back at startup.
 *
 * Saving on every change would wear the storage and take time from the radio,
 * and the power can be removed at any moment, so saves are debounced: a save
 * happens once the settings have been quiet for Options::quietMs, or once they
 * have been changing continuously for Options::maxDelayMs.
 *
 * The radio calls settingsApplied() (as its SettingsObserverT) after applying
 * each change. That copies the settings into a snapshot under a short lock and
 * wakes the persister's own thread, which does the encoding and the (slow,
 * blocking) write. Run that thread at a lower priority than anything
 * time-critical: it only needs spare CPU.
 *
 * A radio clears every has_* flag once it has applied a change, so its settings
 * are mostly "not present" and would encode to almost nothing. The persister
 * sets every flag on its own working copy before encoding, leaving the radio's
 * settings untouched.
 *
 * The file is a FramedRecord (magic, length, CRC) around the encoded payload,
 * so a truncated or corrupt file reads as SettingsLoadResult::INVALID.
 *
 * @tparam Settings          the radio's settings class (e.g. SingleIqRxSettings)
 * @tparam FileStore         see storage/FileStore.h
 * @tparam payloadDescriptor nanopb descriptor of Settings::Payload
 */
template<typename Settings, typename FileStore, const pb_msgdesc_t* payloadDescriptor>
class SettingsPersisterT : public SettingsObserverT<Settings>, private Runnable
{
public:
  using Payload = typename Settings::Payload;

  /** Clears fields that must not be restored at startup (e.g. PTT). */
  using ScrubFunc = void (*)(Payload& payload);

  struct Options
  {
    const char* fileName = "settings.binpb";
    uint32_t quietMs = 3000;      // Save once there have been no changes for this long...
    uint32_t maxDelayMs = 30000;  // ...or once changes have been pending for this long
    ScrubFunc scrub = nullptr;
  };

  explicit SettingsPersisterT(const Options& options)
    : m_options(options)
    , m_thread(*this)
  {
  }

  SettingsPersisterT(const SettingsPersisterT&) = delete;
  SettingsPersisterT& operator=(const SettingsPersisterT&) = delete;

  /** Read saved settings into payload. Leaves payload unchanged unless the result is OK. */
  SettingsLoadResult load(Payload& payload)
  {
    LockGuard io(m_ioMutex);
    size_t length = 0;
    FileStoreResult fr = FileStore::read(m_options.fileName, m_buffer, sizeof(m_buffer), length);
    if (fr == FileStoreResult::NOT_FOUND) {
      return SettingsLoadResult::NOT_FOUND;
    }
    if (fr == FileStoreResult::TOO_BIG) {
      return SettingsLoadResult::INVALID;
    }
    if (fr != FileStoreResult::OK) {
      return SettingsLoadResult::UNAVAILABLE;
    }

    const uint8_t* encoded = nullptr;
    size_t encodedLength = 0;
    if (FramedRecord::open(m_buffer, length, RECORD_TYPE, encoded, encodedLength) != FramedRecord::Result::OK) {
      return SettingsLoadResult::INVALID;
    }
    const Payload zero{};
    if (ProtobufIo::readProtobuf(encoded, encodedLength, payloadDescriptor, zero, m_work) != ResultCode::OK) {
      return SettingsLoadResult::INVALID;
    }
    if (!m_work.has_header || !m_work.has_body || m_work.header.payloadType != Settings::payloadType) {
      return SettingsLoadResult::INVALID;
    }
    payload = m_work;
    return SettingsLoadResult::OK;
  }

  /** Save payload now, on the caller's thread (e.g. the built-in settings at first boot). */
  SettingsSaveResult save(const Payload& payload)
  {
    LockGuard io(m_ioMutex);
    m_work = payload;
    return saveWorkLocked();
  }

  /** Start saving changes reported through settingsApplied(). */
  bool start(uint32_t stackSize, uint32_t priority, const char* name = "SettingsSave")
  {
    return m_thread.start(stackSize, priority, name);
  }

  /** Save any pending change now, e.g. before the storage is handed to USB MSC. */
  SettingsSaveResult flush()
  {
    m_mutex.lock();
    if (!m_dirty) {
      m_mutex.unlock();
      return SettingsSaveResult::OK;
    }
    return saveSnapshotAndUnlock();
  }

  /** Result of the most recent save, for diagnostics. */
  [[nodiscard]] SettingsSaveResult lastSaveResult() const { return m_lastSaveResult.load(); }

  /** Number of saves made, for diagnostics. */
  [[nodiscard]] uint32_t saveCount() const { return m_saveCount.load(); }

  // SettingsObserverT
  void settingsApplied(const Settings& settings) override
  {
    LockGuard lock(m_mutex);
    m_snapshot = settings.payload();
    const Timestamp t = now();
    if (!m_dirty) {
      m_dirty = true;
      m_firstChange = t;
    }
    m_lastChange = t;
    m_changed.wakeOne();
  }

private:
  static constexpr uint16_t RECORD_TYPE = static_cast<uint16_t>(Settings::payloadType);

  // Runnable: the save thread.
  void run() override
  {
    m_mutex.lock();
    while (!m_thread.shouldStop()) {
      if (!m_dirty) {
        m_changed.wait(&m_mutex);
        continue;
      }
      const Timestamp t = now();
      const uint32_t sinceLast = static_cast<uint32_t>(t - m_lastChange);
      const uint32_t sinceFirst = static_cast<uint32_t>(t - m_firstChange);
      if (sinceLast >= m_options.quietMs || sinceFirst >= m_options.maxDelayMs) {
        saveSnapshotAndUnlock();
        m_mutex.lock();
        continue;
      }
      const uint32_t untilQuiet = m_options.quietMs - sinceLast;
      const uint32_t untilMax = m_options.maxDelayMs - sinceFirst;
      // Woken early by another change, or spuriously: the loop re-evaluates either way.
      m_changed.waitFor(&m_mutex, untilQuiet < untilMax ? untilQuiet : untilMax);
    }
    m_mutex.unlock();
  }

  /**
   * Call with m_mutex held; returns with it released. The snapshot is copied
   * under m_mutex, then encoded and written without it, so the radio is only
   * ever held up for the copy.
   *
   * A failed save isn't retried until the next change, so that missing storage
   * doesn't cause a write attempt every few seconds.
   */
  SettingsSaveResult saveSnapshotAndUnlock()
  {
    m_ioMutex.lock();
    m_work = m_snapshot;
    m_dirty = false;
    m_mutex.unlock();
    SettingsSaveResult result = saveWorkLocked();
    m_ioMutex.unlock();
    return result;
  }

  /** Encode m_work and write it. Call with m_ioMutex held. Modifies m_work. */
  SettingsSaveResult saveWorkLocked()
  {
    MessageTraverser::setAllFieldsPresence(&m_work, payloadDescriptor, true);
    m_work.header.payloadType = static_cast<decltype(m_work.header.payloadType)>(Settings::payloadType);
    if (m_options.scrub != nullptr) {
      m_options.scrub(m_work);
    }

    SettingsSaveResult result = SettingsSaveResult::OK;
    size_t encodedLength = 0;
    if (ProtobufIo::writeProtobuf(
          m_buffer + FramedRecord::HEADER_SIZE,
          sizeof(m_buffer) - FramedRecord::HEADER_SIZE,
          &encodedLength,
          payloadDescriptor,
          m_work) != ResultCode::OK) {
      result = SettingsSaveResult::ENCODE_FAILED;
    } else {
      const size_t recordLength = FramedRecord::seal(m_buffer, encodedLength, RECORD_TYPE);
      if (FileStore::write(m_options.fileName, m_buffer, recordLength) != FileStoreResult::OK) {
        result = SettingsSaveResult::WRITE_FAILED;
      }
    }
    m_lastSaveResult.store(result);
    if (result == SettingsSaveResult::OK) {
      m_saveCount.fetch_add(1);
    }
    return result;
  }

private:
  const Options m_options;
  Thread m_thread;

  // Lock order: m_mutex before m_ioMutex.
  Mutex m_mutex;          // Guards the snapshot and change tracking
  WaitCondition m_changed;
  Payload m_snapshot{};
  bool m_dirty = false;
  Timestamp m_firstChange = 0;
  Timestamp m_lastChange = 0;

  Mutex m_ioMutex;        // Guards m_work and m_buffer
  Payload m_work{};
  uint8_t m_buffer[FramedRecord::HEADER_SIZE + Settings::maxPayloadSize]{};

  std::atomic<SettingsSaveResult> m_lastSaveResult{SettingsSaveResult::OK};
  std::atomic<uint32_t> m_saveCount{0};
};
