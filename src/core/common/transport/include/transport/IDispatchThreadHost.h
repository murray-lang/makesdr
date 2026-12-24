#pragma once

#include <cstdint>

// How a platform's dispatch thread should be created. Fields a platform has
// no use for are ignored (Qt ignores the stack size and priority).
struct DispatchThreadOptions
{
  const char* name;
  uint32_t    stackBytes;
  uint32_t    priority;
};

//*****************************************************************************
// The owner of a platform dispatch thread (TaskDispatchThread,
// QtDispatchThread): a transport whose incoming messages are delivered on a
// thread of its own rather than on a hosting thread.
//
// Both calls are made on the dispatch thread itself, so a notifier that reads
// the consumer from its recipient when attached (e.g. TaskNotifier) sees the
// right one:
//
//   dispatchThreadStarted():  before anything is dispatched; attach here.
//   dispatchThreadStopping(): after the last dispatch; detach here.
//*****************************************************************************
class IDispatchThreadHost
{
public:
  virtual void dispatchThreadStarted() = 0;
  virtual void dispatchThreadStopping() = 0;

  // Several times a second, between dispatches, on platforms whose thread wakes regularly
  // (TaskDispatchThread, not QtDispatchThread): for work that no message brings.
  virtual void dispatchThreadPolled() {}

protected:
  ~IDispatchThreadHost() = default;
};

// What a transport passes dispatchThreadPolled() on to: normally the radio, whose settings
// are only touched on that thread.
class IDispatchThreadPoll
{
public:
  virtual void dispatchThreadPolled() = 0;

protected:
  ~IDispatchThreadPoll() = default;
};
