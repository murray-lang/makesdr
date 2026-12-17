/*
 * FlexSPI NOR configuration block (FCB) for the Teensy 4.1's Winbond W25Q64JV
 * (8 MB QSPI). The boot ROM reads this from 0x60000000 to learn how to talk to
 * the flash before it can execute anything from it.
 *
 * Values are taken verbatim from PJRC's Teensy core (teensy4/bootdata.c,
 * ARDUINO_TEENSY41 branch, cores @ 27adf000), which is known to boot on this
 * board. Copyright (c) 2019 PJRC.COM, LLC; MIT-style licence.
 *
 * Layout reference: i.MX RT1060 Reference Manual, "FlexSPI Configuration Block".
 *
 * The IVT and boot data that follow at 0x60001000 come from the SDK's
 * fsl_flexspi_nor_boot.c.
 */
#include <stdint.h>

__attribute__((section(".boot_hdr.conf"), used))
const uint32_t teensy41_flexspi_nor_config[128] = {
    /* 0x000 */ 0x42464346,  /* Tag "FCFB" */
                0x56010000,  /* Version 1.0 */
                0,           /* reserved */
                0x00020101,  /* readSampleClkSrc=1 (loopback from DQS pad), csHoldTime=1, csSetupTime=2, columnAddressWidth=0 */
    /* 0x010 */ 0x00000000,  /* waitTimeCfgCommands, deviceModeCfgEnable */
                0,           /* deviceModeSeq */
                0,           /* deviceModeArg */
                0x00000000,  /* configCmdEnable */
    /* 0x020 */ 0, 0, 0, 0,  /* configCmdSeqs */
    /* 0x030 */ 0, 0, 0, 0,  /* cfgCmdArgs */
    /* 0x040 */ 0x00000000,  /* controllerMiscOption */
                0x01060401,  /* deviceType=1 (serial NOR), sflashPadType=4 (quad), serialClkFreq=6, lutCustomSeqEnable=0 */
                0,           /* reserved */
                0,           /* reserved */
    /* 0x050 */ 0x00800000,  /* sflashA1Size = 8 MB */
                0,           /* sflashA2Size */
                0,           /* sflashB1Size */
                0,           /* sflashB2Size */
    /* 0x060 */ 0, 0, 0, 0,  /* cs/sclk/data/dqs pad setting overrides */
    /* 0x070 */ 0,           /* timeoutInMs */
                0,           /* commandInterval */
                0,           /* dataValidTime */
                0x00000000,  /* busyOffset, busyBitPolarity */
    /* 0x080 LUT[0]: quad I/O fast read (0xEB) */
                0x0A1804EB,  /* CMD_SDR(0xEB, 1 pad), RADDR_SDR(24 bits, 4 pads) */
                0x32041EFF,  /* MODE8_SDR(0xFF, 4 pads), DUMMY_SDR(4, 4 pads) */
                0x00002601,  /* READ_SDR(1, 4 pads), STOP */
                0,
    /* 0x090 .. 0x17F: remaining LUT entries unused */
    0, 0, 0, 0,  0, 0, 0, 0,  0, 0, 0, 0,  0, 0, 0, 0,
    0, 0, 0, 0,  0, 0, 0, 0,  0, 0, 0, 0,  0, 0, 0, 0,
    0, 0, 0, 0,  0, 0, 0, 0,  0, 0, 0, 0,  0, 0, 0, 0,
    0, 0, 0, 0,  0, 0, 0, 0,  0, 0, 0, 0,
    /* 0x180 */ 0, 0, 0, 0,  /* lutCustomSeq */
    /* 0x190 */ 0, 0, 0, 0,
    /* 0x1A0 */ 0, 0, 0, 0,
    /* 0x1B0 */ 0, 0, 0, 0,  /* reserved */
    /* 0x1C0 Serial NOR specific */
                256,         /* pageSize */
                4096,        /* sectorSize */
                1,           /* ipCmdSerialClkFreq */
                0,           /* reserved */
    /* 0x1D0 */ 0x00010000,  /* blockSize = 64 KB */
                0, 0, 0,
    /* 0x1E0 */ 0, 0, 0, 0,
    /* 0x1F0 */ 0, 0, 0, 0,
};

_Static_assert(sizeof(teensy41_flexspi_nor_config) == 512, "FCB must be 512 bytes");
