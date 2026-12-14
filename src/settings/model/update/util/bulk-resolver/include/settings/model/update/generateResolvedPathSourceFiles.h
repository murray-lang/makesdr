#pragma once
#include "settings/model/update/FieldEntry.h"

#include <string>
#include <unordered_set>

// usedIdentifiers: descriptor identifiers (e.g. "active_bands_focus_band_rf_frequency")
// that are generated uncommented. All others are generated commented out.
extern void generateResolvedPathSourceFiles(
    const FieldEntry* fieldEntries,
    const char* baseName,
    const std::unordered_set<std::string>& usedIdentifiers = {});
