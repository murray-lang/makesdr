#pragma once
#include <config/struct/RadioConfig.h>

/**
 * The radio's configuration.
 *
 * With CONFIG_IS_CONSTEXPR (the CM4 presets) it is a constexpr object in flash, declared in
 * radioConfigConstexpr.cpp: no RAM, nothing built at startup. Otherwise it is built at
 * runtime by radioConfig.cpp (with digitalInputConfigs.cpp), which is the path a config
 * read from JSON would take. single-iq-rx.cmake picks which files are compiled.
 */
const Config::Radio::Fields& radioConfig();
