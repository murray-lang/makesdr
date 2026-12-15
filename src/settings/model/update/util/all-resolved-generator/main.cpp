#include <settings/model/update/generateResolvedPathSourceFiles.h>

// Include all tag lookup headers
#include <settings/model/radio/iq/SplitBandDualIqRxTxTagLookup.h>
#include <settings/model/radio/basic/BasicRxTagLookup.h>
#include <settings/model/radio/basic/BasicRxTxTagLookup.h>
#include <settings/model/radio/iq/SingleIqRxTagLookup.h>
#include <settings/model/radio/iq/SingleIqRxTxTagLookup.h>
#include <settings/model/radio/iq/DualIqRxTagLookup.h>
#include <settings/model/radio/iq/DualIqRxTxTagLookup.h>

#include <filesystem>
#include <iostream>

struct RadioConfig
{
  const char* name;
  const FieldEntry* fieldTable;
  const char* outputBaseName;
  const char* relativePath;
};

int main(int argc, char* argv[])
{
  // Configuration for all radio types
  RadioConfig configs[] = {
    {"Basic Rx", basic_rx_radio_fields, "BasicRxResolved", "radio/basic/rx"},
    {"Basic Rx/Tx", basic_rxtx_radio_fields, "BasicRxTxResolved", "radio/basic/rxtx"},
    {"Single IQ Rx", single_iq_rx_radio_fields, "SingleIqRxResolved", "radio/iq/single/rx"},
    {"Single IQ Rx/Tx", single_iq_rxtx_radio_fields, "SingleIqRxTxResolved", "radio/iq/single/rxtx"},
    {"Dual IQ Rx", dual_iq_rx_radio_fields, "DualIqRxResolved", "radio/iq/dual/rx"},
    {"Dual IQ Rx/Tx", dual_iq_rxtx_radio_fields, "DualIqRxTxResolved", "radio/iq/dual/rxtx"},
    {"Split-band Dual IQ", split_band_dual_iq_radio_fields, "SplitBandDualIqResolved", "radio/iq/dual/split"},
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

  bool ok = true;
  for (const auto& config : configs) {
    std::cout << "Processing: " << config.name << "\n";
    const std::filesystem::path incDir =
      sourceRoot / config.relativePath / "all-resolved" / "include/settings/model/update";
    if (!generateResolvedPathSourceFiles(config.fieldTable, config.outputBaseName, incDir)) {
      ok = false;
    }
  }

  if (!ok) {
    std::cerr << "Generation failed.\n";
    return 1;
  }
  std::cout << "All files generated successfully.\n";
  return 0;
}
