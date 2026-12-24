#pragma once

#include <cstdint>

/**
 * Finding out what went wrong without a debugger, which the Teensy doesn't have. Linking this
 * and calling start() reports on the console (SDK PRINTF), with code addresses to look up
 * with arm-none-eabi-addr2line -Cfe <elf>:
 *   TRAP / FAULT  a failed assertion, stack overflow, fault etc. The LED then flickers fast.
 *   STUCK         the main task hasn't called alive() for a while: where each task is.
 *   BLOCKED       as STUCK, but no task can run: an interrupt that never stops, or a loop with
 *                 FreeRTOS's interrupts masked.
 * It defines the FreeRTOS hooks, assert(), _exit(), HardFault_Handler and PIT_IRQHandler, so
 * the application mustn't.
 */
namespace teensy41::diagnostics {

/** Before starting the scheduler. pTaskNames: the tasks to report on, ending with nullptr. */
void start(const char* const* pTaskNames);

/** Call at least every 3 seconds, from the task that matters most. */
void alive();

/** Prints each task's unused stack and the free FreeRTOS heap. */
void printMemory();

/** The CPU time, in percent, that everything but the idle task has used since last called. */
uint32_t takeCpuLoad();

/**
 * Finds out where the CPU time goes, interrupts included, by looking 9973 times a second at
 * what is running. Takes `seconds` (up to 6), blocking only the calling task, then prints the
 * busiest addresses, for profile.py in this directory to turn into functions.
 */
void profile(uint32_t seconds);

/**
 * For memory that gets overwritten: checks 9973 times a second that `count` (up to 4) words
 * haven't changed, and stops everything with a report of what was running when they do.
 */
void watchConstant(const volatile uint32_t* pWords, uint32_t count);

} // namespace teensy41::diagnostics
