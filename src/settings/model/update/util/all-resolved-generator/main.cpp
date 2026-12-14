#include <settings/model/update/generateResolvedPathSourceFiles.h>

// Include all tag lookup headers
#include <settings/model/update/SplitBandDualIqTagLookup.h>
#include <settings/model/update/BasicRxTagLookup.h>
#include <settings/model/update/BasicRxTxTagLookup.h>
#include <settings/model/update/SingleIqRxTagLookup.h>
#include <settings/model/update/SingleIqRxTxTagLookup.h>
#include <settings/model/update/DualIqRxTagLookup.h>
#include <settings/model/update/DualIqRxTxTagLookup.h>

#include <filesystem>
#include <iostream>
#include <string>
#include <unordered_set>

struct RadioConfig
{
  const char* name;
  const FieldEntry* fieldTable;
  const char* outputBaseName;
  const char* relativePath;
  std::unordered_set<std::string> used;
};

// Descriptors referenced by the RadioSettingsUpdater implementations
// (src/settings/model/radio/**/src/*Updater.cpp). These are generated
// uncommented; everything else is generated commented out.
// Add to these lists as new descriptors are needed.

// SingleIqRxUpdater.cpp
static const std::unordered_set<std::string> singleIqRxUsed = {
  "active_bands_focus_band_band_request",
  "active_bands_focus_band_rf_frequency",
  "active_bands_focus_band_focus_pipeline_base_mode_request",
  "active_bands_focus_band_focus_pipeline_base_rf_frequency",
  "active_bands_focus_band_focus_pipeline_base_rf_frequency_value",
  "active_bands_focus_band_focus_pipeline_mute",
  "active_bands_focus_band_focus_pipeline_agc_speed",
  "ptt",
  "receiver_af_volume_value",
  "receiver_af_mute",
  "ptt",
};

// DualIqRxUpdater.cpp
static const std::unordered_set<std::string> dualIqRxUsed = {
  "active_bands_focus_band_band_request",
  "active_bands_focus_band_rf_frequency",
  "active_bands_focus_band_focus_pipeline_base_mode_request",
  "active_bands_focus_band_focus_pipeline_base_rf_frequency",
  "active_bands_focus_band_focus_pipeline_base_rf_frequency_value",
  "active_bands_focus_band_focus_pipeline_mute",
  "active_bands_focus_band_focus_pipeline_agc_speed",
  "active_bands_focus_band_is_multi_pipeline",
  "active_bands_focus_band_focus_pipeline_id",
  "ptt",
  "receiver_af_volume_value",
  "receiver_af_mute",
};

// DualIqRxTxUpdater.cpp
static const std::unordered_set<std::string> dualIqRxTxUsed = {
  "active_bands_focus_band_band_request",
  "active_bands_focus_band_rf_frequency",
  "active_bands_focus_band_focus_pipeline_base_mode_request",
  "active_bands_focus_band_focus_pipeline_base_rf_frequency",
  "active_bands_focus_band_focus_pipeline_base_rf_frequency_value",
  "active_bands_focus_band_focus_pipeline_mute",
  "active_bands_focus_band_focus_pipeline_agc_speed",
  "active_bands_focus_band_is_multi_pipeline",
  "active_bands_focus_band_focus_pipeline_id",
  "active_bands_focus_band_tx_pipeline_id",
  "ptt",
  "receiver_af_volume_value",
  "receiver_af_mute",
};

// SplitBandDualIqRxTxUpdater.cpp
static const std::unordered_set<std::string> splitBandDualIqUsed = {
  "active_bands_focus_band_band_request",
  "active_bands_focus_band_rf_frequency",
  "active_bands_focus_band_focus_pipeline_base_mode_request",
  "active_bands_focus_band_focus_pipeline_base_rf_frequency",
  "active_bands_focus_band_focus_pipeline_base_rf_frequency_value",
  "active_bands_focus_band_focus_pipeline_agc_speed",
  "active_bands_band_1_pipeline_a_mute",
  "active_bands_band_1_pipeline_b_mute",
  "active_bands_band_1_is_multi_pipeline",
  "active_bands_band_1_focus_pipeline_id",
  "active_bands_band_1_tx_pipeline_id",
  "active_bands_band_2_pipeline_a_mute",
  "active_bands_band_2_pipeline_b_mute",
  "active_bands_band_2_is_multi_pipeline",
  "active_bands_band_2_focus_pipeline_id",
  "active_bands_band_2_tx_pipeline_id",
  "active_bands_focus_band_id",
  "active_bands_tx_band_id",
  "active_bands_is_split",
  "ptt",
  "receiver_af_volume_value",
  "receiver_af_mute",
};

int main(int argc, char* argv[])
{
  // Configuration for all radio types
  RadioConfig configs[] = {
    {"Basic Rx", basic_rx_radio_fields, "BasicRxResolved", "radio/basic/rx", {}},
    {"Basic Rx/Tx", basic_rxtx_radio_fields, "BasicRxTxResolved", "radio/basic/rxtx", {}},
    {"Single IQ Rx", single_iq_rx_radio_fields, "SingleIqRxResolved", "radio/iq/single/rx", singleIqRxUsed},
    {"Single IQ Rx/Tx", single_iq_rxtx_radio_fields, "SingleIqRxTxResolved", "radio/iq/single/rxtx", {}},
    {"Dual IQ Rx", dual_iq_rx_radio_fields, "DualIqRxResolved", "radio/iq/dual/rx", dualIqRxUsed},
    {"Dual IQ Rx/Tx", dual_iq_rxtx_radio_fields, "DualIqRxTxResolved", "radio/iq/dual/rxtx", dualIqRxTxUsed},
    {"Split-band Dual IQ", split_band_dual_iq_radio_fields, "SplitBandDualIqResolved", "radio/iq/dual/split", splitBandDualIqUsed},
  };

  // Get the source root
  std::filesystem::path sourceRoot;

  if (argc > 1) {
    // Use provided source root path
    sourceRoot = argv[1];
  } else {
#ifdef SOURCE_PATH
    // Use the path compiled in from CMake
    sourceRoot = SOURCE_PATH;
#else
    std::cerr << "Error: No source path provided and SOURCE_PATH not defined.\n";
    std::cerr << "Usage: " << argv[0] << " <source-path>\n";
    std::cerr << "Example: " << argv[0] << " /path/to/src/settings/model/update\n";
    return 1;
#endif
  }

  std::cout << "Generating resolved path source files...\n";
  std::cout << "Source root: " << sourceRoot << "\n\n";

  for (const auto& config : configs) {
    std::cout << "Processing: " << config.name << "\n";

    // Build output directory path
    std::filesystem::path outputDir = sourceRoot / config.relativePath / "all-resolved";
    std::filesystem::path srcDir = outputDir / "src";
    std::filesystem::path incDir = outputDir / "include/settings/model/update";

    // Create directories if they don't exist
    std::filesystem::create_directories(srcDir);
    std::filesystem::create_directories(incDir);

    // Change to src directory for generation
    auto originalPath = std::filesystem::current_path();
    std::filesystem::current_path(srcDir);

    // Generate files
    generateResolvedPathSourceFiles(config.fieldTable, config.outputBaseName, config.used);

    // Move header to include directory
    std::string headerName = std::string(config.outputBaseName) + ".h";
    std::filesystem::path headerInSrc = srcDir / headerName;
    std::filesystem::path headerInInc = incDir / headerName;

    if (std::filesystem::exists(headerInSrc)) {
      std::filesystem::rename(headerInSrc, headerInInc);
    }

    // Restore original directory
    std::filesystem::current_path(originalPath);

    std::cout << "  Generated: " << outputDir << "\n\n";
  }

  std::cout << "All files generated successfully!\n";
  return 0;
}
