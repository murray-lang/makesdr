#pragma once
#include <settings/model/proto/RadioSettings.pb.h>

class AfSettings
{
public:
	using Proto = makesdr_AfSettingsPb;

  AfSettings(Proto& rawSettings)
    : m_rawSettings(rawSettings)
  {}

  [[nodiscard]] bool hasVolume() const { return m_rawSettings.has_volume; }
  [[nodiscard]] float volume() const { return m_rawSettings.volume.value; }
  [[nodiscard]] bool hasMute() const { return m_rawSettings.has_mute; }
  [[nodiscard]] bool mute() const { return m_rawSettings.mute; }


protected:
  Proto& m_rawSettings;
};
