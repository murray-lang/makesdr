#pragma once

#include <cstddef>

#include <etl/queue.h>

#include <settings/model/update/FieldUpdate.h>
#include <settings/model/update/FieldUpdateSink.h>
#include <thread/Mutex.h>

#include "TaskDispatcher.h"
#include "TaskNotify.h"

//*****************************************************************************
// Hands field updates from other tasks (e.g. the GPIO task) over to a dispatch
// thread, for a radio whose settings are only touched on that thread. It wakes
// the thread, whose IDispatchThreadPoll then calls drain().
//*****************************************************************************
class FieldUpdateQueue : public FieldUpdateSink
{
public:
  static constexpr size_t Capacity = 16;

  explicit FieldUpdateQueue(const TaskDispatcher& dispatcher) : m_dispatcher(dispatcher) {}

  // Any task, but not an interrupt.
  ResultCode applyFieldUpdate(const FieldUpdate& update) override
  {
    {
      LockGuard lock(m_mutex);
      if (m_updates.full()) {
        return ResultCode::ERR_CHANNEL_FULL;
      }
      m_updates.push(update);
    }
    // No task before the thread starts, but its first poll will find the update.
    if (TaskHandle_t task = m_dispatcher.taskHandle()) {
      TaskNotify::setBits(task, 0);
    }
    return ResultCode::OK;
  }

  // The dispatch thread. The lock isn't held while sink handles an update.
  void drain(FieldUpdateSink& sink)
  {
    while (true) {
      optional<FieldUpdate> update;
      {
        LockGuard lock(m_mutex);
        if (m_updates.empty()) {
          return;
        }
        update.emplace(m_updates.front());
        m_updates.pop();
      }
      (void)sink.applyFieldUpdate(*update);
    }
  }

private:
  const TaskDispatcher& m_dispatcher;
  Mutex m_mutex;
  etl::queue<FieldUpdate, Capacity> m_updates;
};
