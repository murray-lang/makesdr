#pragma once

#include <transport/MetaMessageRingsT.h>
#include <transport/RxMeteringMessageRingsT.h>
#include <transport/SettingsMessageRingsT.h>
#include <transport/SpectrumMessageRingsT.h>
#include <transport/UpdateMessageRingsT.h>

#include "TaskNotifier.h"

// The ring families for a radio and a client that are tasks of the same program image: the
// counterparts of QtMetaMessageRings, Stm32H745MetaMessageRings and so on.
using TaskMetaMessageRings       = MetaMessageRingsT<TaskNotifier>;
using TaskRxMeteringMessageRings = RxMeteringMessageRingsT<TaskNotifier>;
using TaskUpdateMessageRings     = UpdateMessageRingsT<TaskNotifier>;
using TaskSpectrumMessageRings   = SpectrumMessageRingsT<TaskNotifier>;

template<typename RadioSettingsT>
using TaskSettingsMessageRingsT = SettingsMessageRingsT<RadioSettingsT, TaskNotifier>;
