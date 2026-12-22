/**
 * Hands the eMMC driver to the common FatFs store. See storage/FatFsPlatform.h.
 */
#include "storage/FatFsPlatform.h"
#include "stm32h745i/storage/mmc_diskio.h"
#include "stm32h745i/fatfs/ff_gen_drv.h"

bool Storage_PlatformLink(char path[STORAGE_DRIVE_PATH_SIZE])
{
  return FATFS_LinkDriver(&MMC_Driver, path) == 0;
}
