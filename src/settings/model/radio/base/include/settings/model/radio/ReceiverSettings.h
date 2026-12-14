#pragma once

#include "AfSettings.h"

class ReceiverSettings
{
public:
	using Proto = makesdr_ReceiverSettingsPb;

	ReceiverSettings(Proto& rawSettings)
		: m_rawSettings(rawSettings)
		,  m_afSettings(rawSettings.af)
	{}

	[[nodiscard]] bool hasAf() const { return m_rawSettings.has_af; }
	[[nodiscard]] AfSettings& af() { return m_afSettings; }
	[[nodiscard]] const AfSettings& af() const { return m_afSettings; }

protected:
	Proto& m_rawSettings;
	AfSettings m_afSettings;
};