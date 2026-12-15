#pragma once

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <vector>

#include <QCoreApplication>
#include <QEventLoop>
#include <QThread>
#include <QTimer>

//*****************************************************************************
// The Qt counterpart of TaskDispatcher, for the platform-neutral transports.
//
// QtNotifier posts MessageEvents to QtRecipientT objects, and Qt delivers
// them on the thread each recipient lives in. So on a thread running an
// event loop (e.g. the GUI thread) there is nothing to call: the loop
// dispatches.
//
// The recipients live on the thread that constructed them, so a hosted
// transport must be attached on that thread. QtDispatchThread moves them to a
// thread of its own instead.
//
// waitAndDispatch() is for a host that is not running an event loop at the
// time: it delivers what is waiting, or waits up to timeoutMs for something.
//*****************************************************************************
class QtDispatcher
{
public:
  QtDispatcher() = default;

  QtDispatcher(const QtDispatcher&) = delete;
  QtDispatcher& operator=(const QtDispatcher&) = delete;

  void bindToCurrentThread() { m_thread = QThread::currentThread(); }
  [[nodiscard]] QThread* thread() const { return m_thread; }

  // Called by QtRecipientT on construction and destruction.
  void add(QObject* recipient) { m_recipients.push_back(recipient); }
  void remove(QObject* recipient)
  {
    m_recipients.erase(std::remove(m_recipients.begin(), m_recipients.end(), recipient), m_recipients.end());
  }

  //--- the bound thread only -------------------------------------------------

  // Returns true if anything was delivered before timeoutMs.
  bool waitAndDispatch(uint32_t timeoutMs)
  {
    Q_ASSERT(QThread::currentThread() == m_thread);
    m_dispatched = false;
    QCoreApplication::sendPostedEvents();
    if (!m_dispatched && timeoutMs > 0) {
      QEventLoop loop;
      m_pWaitLoop = &loop;
      QTimer::singleShot(static_cast<int>(timeoutMs), &loop, &QEventLoop::quit);
      loop.exec();
      m_pWaitLoop = nullptr;
    }
    return m_dispatched;
  }

  // Called by QtRecipientT after each delivery, on the bound thread.
  void noteDispatched()
  {
    m_dispatched = true;
    if (m_pWaitLoop != nullptr) {
      m_pWaitLoop->quit();
    }
  }

  // Monotonic milliseconds, wrapping at 32 bits.
  static uint32_t nowMs()
  {
    using namespace std::chrono;
    return static_cast<uint32_t>(
      duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count());
  }

protected:
  // From the recipients' current thread.
  void moveRecipientsTo(QThread* thread)
  {
    for (QObject* recipient : m_recipients) {
      recipient->moveToThread(thread);
    }
  }

private:
  std::vector<QObject*> m_recipients;
  QThread*    m_thread = nullptr;
  QEventLoop* m_pWaitLoop = nullptr;
  bool        m_dispatched = false;
};
