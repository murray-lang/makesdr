#pragma once

#include "ConfigBase.h"
#include "FieldDescriptorConfig.h"

/**
 * Source-agnostic configuration of what each control input (slot) drives, per context.
 *
 * contexts[c][s] is the binding for slot s (e.g. the s-th digital input) while context c is active.
 * Each binding has a primary target and an optional alternative target. Which one is used is decided
 * by the input itself (e.g. an encoder uses alt while its press switch is held). An empty path means
 * "no target", so a slot can be inert in a given context.
 */
namespace Config::FieldBindings
{
  struct Pair
  {
#ifdef USE_DOTTED_STRING_PATHS
    FieldPathString path;
    FieldPathString altPath;
#else
    FieldDescriptor::Fields descriptor;
    FieldDescriptor::Fields altDescriptor;
#endif
  };

  using Context  = Vector<Pair, MAX_FIELD_BINDING_SLOTS>;
  using Contexts = Vector<Context, MAX_FIELD_BINDING_CONTEXTS>;
}
