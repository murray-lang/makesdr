#pragma once

/**
 * Places a CM4 variable in the top 128K of D1 AXI SRAM (RAM_D1_CM4) instead of
 * D2 SRAM, leaving more D2 SRAM for the heap (and so for task stacks).
 *
 * For bulky data that isn't touched in time-critical code: D1 is slower for
 * the CM4 than D2. Startup zeroes the region before static constructors run,
 * so any variable may go there, as in .bss.
 *
 * Needs the .cm4_d1 output section and _scm4_d1/_ecm4_d1 in the linker script.
 */
#define CM4_D1_BSS __attribute__((section(".bss.cm4_d1")))
