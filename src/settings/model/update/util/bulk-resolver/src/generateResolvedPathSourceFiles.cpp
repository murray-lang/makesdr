
#include <vector>
#include <iostream>
#include <sstream>
#include <fstream>

#include "settings/model/update/generateResolvedPathSourceFiles.h"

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

  const FieldEntry* entry = table;
  while (entry->name != nullptr) {
    std::string currentPath = prefix.empty()
        ? std::string(entry->name)
        : prefix + "." + entry->name;

    // Add current tag to path
    std::vector<uint32_t> tags = currentTags;
    tags.push_back(entry->tag);

    // Accumulate isIndirect: true if any ancestor or current node is indirect
    bool isIndirect = parentIsIndirect || entry->isIndirect;

    // Store this resolved path with all metadata
    paths.push_back({currentPath, tags, isIndirect, entry->needsAutoComplete});

    // Recurse into submessages, passing accumulated isIndirect flag
    if (entry->submsg != nullptr) {
      generatePaths(entry->submsg, currentPath, tags, paths, isIndirect);
    }

    entry++;
  }
}

void generateResolvedPathSourceFiles(
    const FieldEntry* fieldEntries,
    const char* baseName,
    const std::unordered_set<std::string>& usedIdentifiers)
{
  std::vector<ResolvedPath> allPaths;

    // Generate all dotted paths with their resolved tags
    std::vector<uint32_t> emptyTags;
    generatePaths(fieldEntries, "", emptyTags, allPaths);

    // Output files
    std::ostringstream oss;
    oss << baseName << ".h";
    std::string headerFile = oss.str();
    // std::string headerFile = std::format("{}.h", baseName);
    oss.str("");  // Clear the string content
    oss.clear();  // Clear the error flags
    oss << baseName << ".cpp";
    std::string sourceFile = oss.str();
    // std::string sourceFile = std::format("{}.cpp", baseName);


    // Generate header file
    std::unordered_set<std::string> foundIdentifiers;

    std::ofstream hFile(headerFile);
    hFile << "#pragma once\n";
    hFile << "#include <settings/model/update/FieldDescriptor.h>\n\n";
    hFile << "// Auto-generated pre-resolved field descriptors\n";
    hFile << "// Do not edit: regenerate with all-resolved-generator.\n";
    hFile << "// To enable a descriptor, add it to the used list in all-resolved-generator/main.cpp\n\n";
    hFile << "namespace " << baseName << "{\n";

    for (const auto& path : allPaths) {
        // Convert dotted path to valid C++ identifier
        std::string identifier = path.dottedPath;
        for (char& c : identifier) {
            if (c == '.') c = '_';
        }

        const bool used = usedIdentifiers.count(identifier) != 0;
        if (used) foundIdentifiers.insert(identifier);
        hFile << (used ? "" : "// ") << "extern const FieldDescriptor " << identifier << ";\n";
    }

    hFile << "\n}\n";
    hFile.close();

    // Generate source file
    std::ofstream cppFile(sourceFile);
    cppFile << "#include \"" << headerFile << "\"\n\n";
    cppFile << "// Pre-resolved field descriptors (no string processing at runtime)\n";
    cppFile << "// Do not edit: regenerate with all-resolved-generator.\n";
    cppFile << "// To enable a descriptor, add it to the used list in all-resolved-generator/main.cpp\n\n";
    cppFile << "namespace " << baseName << "{\n";

    for (const auto& path : allPaths) {
        // Convert dotted path to valid C++ identifier
        std::string identifier = path.dottedPath;
        for (char& c : identifier) {
            if (c == '.') c = '_';
        }

        // Generate the FieldDescriptor with FieldPath, trigger, and isIndirect
        const bool used = usedIdentifiers.count(identifier) != 0;
        if (!used) cppFile << "/*\n";
        cppFile << "const FieldDescriptor " << identifier << " = FieldDescriptor(\n";
        cppFile << "    FieldPath{";
        for (size_t i = 0; i < path.tags.size(); ++i) {
            if (i > 0) cppFile << ", ";
            cppFile << path.tags[i];
        }
        cppFile << "},\n";
        cppFile << "    " << (path.needsAutoComplete ? "true" : "false") << ",\n";
        cppFile << "    " << (path.isIndirect ? "true" : "false") << "\n";
        cppFile << ");\n";
        if (!used) cppFile << "*/\n";
    }

    cppFile << "\n}\n";
    cppFile.close();

    for (const auto& name : usedIdentifiers) {
        if (foundIdentifiers.count(name) == 0) {
            std::cerr << "  WARNING: used descriptor '" << name << "' not found in " << baseName << "\n";
        }
    }

    std::cout << "Generated " << allPaths.size() << " pre-resolved field descriptors ("
              << foundIdentifiers.size() << " used):\n";
    std::cout << "  " << headerFile << "\n";
    std::cout << "  " << sourceFile << "\n";
}