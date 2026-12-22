#pragma once

/**
 * Told by a radio each time it has applied a change to its settings, with the
 * complete settings as they now stand. Called on the radio's thread with the
 * radio's settings lock held, so implementations must be quick and must not
 * call back into the radio.
 */
template<typename Settings>
class SettingsObserverT
{
public:
  virtual ~SettingsObserverT() = default;

  virtual void settingsApplied(const Settings& settings) = 0;
};
