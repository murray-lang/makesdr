#pragma once

#include <cstddef>
#include <cstdint>

#include "FreeRTOS.h"
#include "semphr.h"

#include "fsl_edma.h"

namespace teensy41::display {

/**
 * The SPI bus of a display controller such as the ILI9341, on LPSPI4 with chip select, D/C and
 * reset as GPIO: see BOARD_InitDisplayPins(). Commands are short, so are sent by polling;
 * pixels go by DMA.
 *
 * There is one of these, used by one task, with the scheduler running.
 */
class DisplaySpi
{
public:
  static constexpr uint32_t MAX_PIXELS = 32767;   ///< per transfer: the DMA's loop counter

  DisplaySpi() = default;
  DisplaySpi(const DisplaySpi&) = delete;
  DisplaySpi& operator=(const DisplaySpi&) = delete;

  /** Sets up pins, SPI and DMA, and resets the display. */
  void start(uint32_t clockHz);

  /** Waits for any pixels being sent. Returns the rate it got: the fastest possible up to clockHz. */
  uint32_t setClock(uint32_t clockHz);

  void sendCommand(uint8_t command, const uint8_t* pParams, size_t count);

  /** Reads up to 8 bytes that follow a command, slowly, as reading has a lower speed limit. */
  void readRegister(uint8_t command, uint8_t* pData, size_t count);

  /**
   * Sends a command, then starts sending RGB565 pixels (up to MAX_PIXELS) and returns. The
   * pixels must not change until waitForPixels(). They can be in cached memory.
   */
  void sendPixels(uint8_t command, const uint16_t* pPixels, uint32_t count);

  /** Sleeps until the last sendPixels() has finished, if it hasn't yet. */
  void waitForPixels();

private:
  static void onDmaDone(edma_handle_t* pHandle, void* pUser, bool transferDone, uint32_t tcds);
  uint32_t configure(uint32_t clockHz);
  void setFrame(uint32_t bits, bool receive);
  void sendBytes(const uint8_t* pBytes, size_t count);
  void beginCommand(uint8_t command);
  static void waitUntilIdle();
  static void reportTimeout();

  uint32_t m_clockHz = 0;
  uint32_t m_prescaler = 0;       // as TCR holds it
  bool m_sendingPixels = false;   // the task's view: true until waitForPixels()
  edma_handle_t m_dma{};
  SemaphoreHandle_t m_done = nullptr;
  StaticSemaphore_t m_doneStorage{};
};

} // namespace teensy41::display
