#pragma once
#include "settings/model/update/FieldEntry.h"

#include <filesystem>

/**
 * Write <outputDir>/<baseName>.h containing every path in the field table as
 * an inline constexpr FieldDescriptor in namespace <baseName>.
 *
 * Inline constexpr variables are only emitted where odr-used, so unused
 * descriptors cost nothing in the final image.
 *
 * Returns false (and writes nothing) if any path can't be represented by
 * FieldPath (too many tags, or a tag above FieldPath::MAX_TAG).
 */
extern bool generateResolvedPathSourceFiles(
    const FieldEntry* fieldEntries,
    const char* baseName,
    const std::filesystem::path& outputDir);
