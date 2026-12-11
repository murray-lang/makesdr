#pragma once

#include <QObject>
#include <QString>
#include <QThread>

#include <transport/IDispatchThreadHost.h>

#include "QtDispatcher.h"

//*****************************************************************************
// A QtDispatcher with a thread of its own: the Qt dispatch thread for
// transports that deliver on their own thread (e.g. IqCapableRadioTransportT).
// The counterpart of TaskDispatchThread.
//
// start() moves the registered recipients to a QThread, whose event loop then
// delivers their messages. Call start() from the thread the recipients were
// constructed on. The host attaches as the thread starts, and detaches as it
// finishes, both on the thread.
//
// The recipients stay on the thread after stop(), so may be restarted, and
// are destroyed (with the transport) once it has finished.
//*****************************************************************************
class QtDispatchThread : public QtDispatcher
{
public:
  QtDispatchThread()
  {
    QObject::connect(&m_thread, &QThread::started, &m_thread, [this]() {
      bindToCurrentThread();
      m_pHost->dispatchThreadStarted();
    }, Qt::DirectConnection);
    QObject::connect(&m_thread, &QThread::finished, &m_thread, [this]() {
      m_pHost->dispatchThreadStopping();
    }, Qt::DirectConnection);
  }

  ~QtDispatchThread() { stop(); }

  bool start(const DispatchThreadOptions& options, IDispatchThreadHost& host)
  {
    if (m_thread.isRunning()) {
      return true;
    }
    m_pHost = &host;
    m_thread.setObjectName(QString::fromUtf8(options.name));
    moveRecipientsTo(&m_thread);
    m_thread.start();
    return true;
  }

  // Returns once the thread has stopped dispatching.
  void stop()
  {
    if (!m_thread.isRunning()) {
      return;
    }
    m_thread.quit();
    m_thread.wait();
  }

  [[nodiscard]] bool isRunning() const { return m_thread.isRunning(); }

private:
  QThread              m_thread;
  IDispatchThreadHost* m_pHost = nullptr;
};
