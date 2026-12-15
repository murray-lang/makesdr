#include "settings/model/update/generateResolvedPathSourceFiles.h"
#include "settings/model/update/FieldPath.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct ResolvedPath {
  std::string dottedPath;
  std::vector<uint32_t> tags;
  bool isIndirect;
  bool needsAutoComplete;
};

static void generatePaths(
    const FieldEntry* table,
    const std::string& prefix,
    const std::vector<uint32_t>& currentTags,
    std::vector<ResolvedPath>& paths,
    bool parentIsIndirect = false)
{
  if (table == nullptr) return;

  for (const FieldEntry* entry = table; entry->name != nullptr; ++entry) {
    std::string currentPath = prefix.empty()
        ? std::string(entry->name)
        : prefix + "." + entry->name;

    std::vector<uint32_t> tags = currentTags;
    tags.push_back(entry->tag);

    // Accumulate isIndirect: true if any ancestor or current node is indirect
    bool isIndirect = parentIsIndirect || entry->isIndirect;

    paths.push_back({currentPath, tags, isIndirect, entry->needsAutoComplete});

    if (entry->submsg != nullptr) {
      generatePaths(entry->submsg, currentPath, tags, paths, isIndirect);
    }
  }
}

static std::string toIdentifier(const std::string& dottedPath)
{
  std::string identifier = dottedPath;
  for (char& c : identifier) {
    if (c == '.') c = '_';
  }
  return identifier;
}

bool generateResolvedPathSourceFiles(
    const FieldEntry* fieldEntries,
    const char* baseName,
    const std::filesystem::path& outputDir)
{
  std::vector<ResolvedPath> allPaths;
  generatePaths(fieldEntries, "", {}, allPaths);

  // Validate before writing anything. (The compiler would also reject these,
  // but failing here gives a clearer message.)
  bool valid = true;
  for (const auto& path : allPaths) {
    if (path.tags.size() > FieldPath::CAPACITY) {
      std::cerr << "  ERROR: " << path.dottedPath << " has " << path.tags.size()
                << " tags; FieldPath capacity is " << FieldPath::CAPACITY << "\n";
      valid = false;
    }
    for (uint32_t tag : path.tags) {
      if (tag > FieldPath::MAX_TAG) {
        std::cerr << "  ERROR: " << path.dottedPath << " has tag " << tag
                  << " > " << FieldPath::MAX_TAG << "\n";
        valid = false;
      }
    }
  }
  if (!valid) return false;

  std::ostringstream out;
  out << "#pragma once\n";
  out << "#include <settings/model/update/FieldDescriptor.h>\n\n";
  out << "// Auto-generated pre-resolved field descriptors.\n";
  out << "// Do not edit: regenerate with settings-model-update-all-resolved-generator.\n";
  out << "//\n";
  out << "// Every path is generated. Each is an inline constexpr constant, so only\n";
  out << "// those actually used are emitted (as read-only data); the rest cost nothing.\n\n";
  out << "namespace " << baseName << "\n{\n";

  for (const auto& path : allPaths) {
    out << "// " << path.dottedPath << "\n";
    out << "inline constexpr FieldDescriptor " << toIdentifier(path.dottedPath) << "{FieldPath{";
    for (size_t i = 0; i < path.tags.size(); ++i) {
      if (i > 0) out << ", ";
      out << path.tags[i];
    }
    out << "}, " << (path.needsAutoComplete ? "true" : "false")
        << ", " << (path.isIndirect ? "true" : "false") << "};\n";
  }

  out << "}\n";

  // Only rewrite when the content changes, so dependants don't rebuild needlessly.
  const std::filesystem::path headerPath = outputDir / (std::string(baseName) + ".h");
  const std::string content = out.str();
  {
    std::ifstream existing(headerPath, std::ios::binary);
    if (existing) {
      std::string current((std::istreambuf_iterator<char>(existing)), std::istreambuf_iterator<char>());
      if (current == content) {
        std::cout << "  " << headerPath << " unchanged (" << allPaths.size() << " descriptors)\n";
        return true;
      }
    }
  }

  std::filesystem::create_directories(outputDir);
  std::ofstream hFile(headerPath, std::ios::binary);
  hFile << content;
  if (!hFile) {
    std::cerr << "  ERROR: failed to write " << headerPath << "\n";
    return false;
  }
  std::cout << "  Wrote " << headerPath << " (" << allPaths.size() << " descriptors)\n";
  return true;
}
