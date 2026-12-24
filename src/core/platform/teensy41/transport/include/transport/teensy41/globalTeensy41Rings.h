#pragma once

#include <transport/freertos/TaskMessageRings.h>

// The one set of rings that the radio and its client share, reached through global accessors
// as the Qt build's are (globalQtMetaRings() etc.), so neither needs to know about the other.
// The settings rings, whose type depends on the radio, are defined with the radio.
//
// Each is constructed on first use, which must not be by two tasks at once: construct the
// radio (or call these) before starting the client's task.
TaskMetaMessageRings&       globalTeensy41MetaRings();
TaskRxMeteringMessageRings& globalTeensy41RxMeteringRings();
TaskUpdateMessageRings&     globalTeensy41UpdateRings();
TaskSpectrumMessageRings&   globalTeensy41SpectrumRings();
