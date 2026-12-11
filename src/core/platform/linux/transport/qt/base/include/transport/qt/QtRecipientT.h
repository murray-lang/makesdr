#pragma once

#include <QEvent>
#include <QObject>

#include <settings/model/message/PayloadType.h>

#include "QtDispatcher.h"

//*****************************************************************************
// The Qt glue that notifies a transport: a QObject that QtNotifier posts
// MessageEvents to, and which passes each one's payload type to the
// transport's dispatch() on whatever thread this object lives in.
//
// It owns no thread. Move it to the thread that should do the consuming
// before attaching it (the radio's QThread, or leave it on the GUI thread
// for the client).
//
// A transport with a QtDispatcher passes it: the recipient registers with it
// (so a QtDispatchThread can move it to its thread), and tells it of each
// delivery.
//*****************************************************************************
template<typename RingsInterfaceT>
class QtRecipientT : public QObject
{
public:
  explicit QtRecipientT(RingsInterfaceT& transport)
    : m_ringsInterface(transport)
  {
  }

  QtRecipientT(RingsInterfaceT& transport, QtDispatcher& dispatcher)
    : m_ringsInterface(transport)
    , m_pDispatcher(&dispatcher)
  {
    m_pDispatcher->add(this);
  }

  ~QtRecipientT() override
  {
    if (m_pDispatcher != nullptr) {
      m_pDispatcher->remove(this);
    }
  }

  QtRecipientT(const QtRecipientT&) = delete;
  QtRecipientT& operator=(const QtRecipientT&) = delete;

  bool event(QEvent* e) override
  {
    if (e->type() < QEvent::User) {
      return QObject::event(e);
    }
    m_ringsInterface.dispatch(static_cast<PayloadType>(e->type() - QEvent::User));
    if (m_pDispatcher != nullptr) {
      m_pDispatcher->noteDispatched();
    }
    return true;
  }

private:
  RingsInterfaceT& m_ringsInterface;
  QtDispatcher*    m_pDispatcher = nullptr;
};
