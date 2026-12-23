/*
 * TinyUSB host configuration for Teensy 4.1 (i.MX RT1062).
 */
#ifndef TUSB_CONFIG_H_
#define TUSB_CONFIG_H_

// Root hub port 0 is USB1 (micro-B), 1 is USB2 (host port pads).
#define BOARD_TUH_RHPORT              1

#define CFG_TUSB_OS                   OPT_OS_FREERTOS

#define CFG_TUD_ENABLED               0
#define CFG_TUH_ENABLED               1
// High speed is needed for high speed hubs; low speed (SoftRock) and full speed
// (FunCube) devices also work, directly or through a hub.
#define CFG_TUH_MAX_SPEED             OPT_MODE_HIGH_SPEED

// 0 none, 1 error, 2 warning, 3 info. Goes to the SDK debug console.
#ifndef CFG_TUSB_DEBUG
#define CFG_TUSB_DEBUG                1
#endif
#define CFG_TUSB_DEBUG_PRINTF         DbgConsole_Printf

// The controller's own DMA structures must not be cached: NonCacheable is DTCM
// (see the linker script). Transfer buffers elsewhere (OCRAM) must be 32-byte
// aligned: TinyUSB does their cache maintenance but asserts on alignment.
#define CFG_TUH_UNCACHED_MEM_SECTION  __attribute__((section("NonCacheable,\"aw\",%nobits @")))

// Must hold a device's whole configuration descriptor: large on audio devices.
#define CFG_TUH_ENUMERATION_BUFSIZE   512

#define CFG_TUH_HUB                   1
#define CFG_TUH_DEVICE_MAX            4
#define CFG_TUH_ENDPOINT_MAX          8

#define CFG_TUH_HID                   4
#define CFG_TUH_HID_EPIN_BUFSIZE      64
#define CFG_TUH_HID_EPOUT_BUFSIZE     64

// USB Audio 1.0 capture: sized for the FunCube Pro+ (192 kHz, 16-bit stereo, 792-byte
// endpoint). It must be plugged in directly: behind a high speed hub TinyUSB limits
// full speed isochronous IN packets to 564 bytes.
#define CFG_TUH_AUDIO                 1
#define CFG_TUH_AUDIO_EPIN_BUFSIZE    1024
#define CFG_TUH_AUDIO_STREAM_BUFSIZE  8192    // 10.7 ms at that rate

#define CFG_TUH_CDC                   0
#define CFG_TUH_MSC                   0
#define CFG_TUH_VENDOR                0

#endif // TUSB_CONFIG_H_
