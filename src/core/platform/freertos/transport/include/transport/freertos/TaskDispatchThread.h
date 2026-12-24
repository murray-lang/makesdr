#pragma once

#include <cstdint>

#include <thread/Runnable.h>
#include <thread/Thread.h>
#include <transport/IDispatchThreadHost.h>

#include "TaskDispatcher.h"
#include "TaskNotify.h"

//*****************************************************************************
// A TaskDispatcher with a task of its own: the FreeRTOS dispatch thread for
// transports that deliver on their own thread (e.g. IqCapableRadioTransportT).
// The counterpart of QtDispatchThread.
//
// The task binds the dispatcher to itself, has its host attach, then waits
// and dispatches until stop(), when its host detaches.
//*****************************************************************************
class TaskDispatchThread : public TaskDispatcher, private Runnable
{
public:
  TaskDispatchThread() : m_thread(*this) {}
  ~TaskDispatchThread() override { stop(); }

  TaskDispatchThread(const TaskDispatchThread&) = delete;
  TaskDispatchThread& operator=(const TaskDispatchThread&) = delete;

  bool start(const DispatchThreadOptions& options, IDispatchThreadHost& host)
  {
    if (m_thread.isRunning()) {
      return true;
    }
    m_pHost = &host;
    return m_thread.start(options.stackBytes / sizeof(StackType_t), options.priority, options.name);
  }

  // Returns once the task has stopped dispatching.
  void stop()
  {
    if (!m_thread.isRunning()) {
      return;
    }
    // Wake the task so it notices the stop request without waiting for its
    // timeout.
    if (TaskHandle_t task = taskHandle()) {
      TaskNotify::setBits(task, 0);
    }
    m_thread.stop();
  }

  [[nodiscard]] bool isRunning() const { return m_thread.isRunning(); }

private:
  void run() override
  {
    bindToCurrentTask();
    m_pHost->dispatchThreadStarted();
    while (!m_thread.shouldStop()) {
      waitAndDispatch(WaitTimeoutMs);
      m_pHost->dispatchThreadPolled();
    }
    m_pHost->dispatchThreadStopping();
  }

  // For dispatchThreadPolled(), and a backstop: stop() wakes the task directly.
  static constexpr uint32_t WaitTimeoutMs = 100;

  Thread               m_thread;
  IDispatchThreadHost* m_pHost = nullptr;
};
