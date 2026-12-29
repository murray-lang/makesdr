#include "teensy41/display/DisplaySpi.h"

#include "task.h"

#include "board.h"
#include "fsl_dmamux.h"
#include "fsl_debug_console.h"
#include "fsl_edma.h"
#include "fsl_gpio.h"
#include "fsl_lpspi.h"
#include "pin_mux.h"

namespace teensy41::display {

namespace {

// LPSPI4 is selected by the pins, CS, D/C and RST: see BOARD_InitDisplayPins()
GPIO_Type* const CS_GPIO = GPIO2;
constexpr uint32_t CS_PIN = 0;
GPIO_Type* const DC_GPIO = GPIO2;
constexpr uint32_t DC_PIN = 11;
GPIO_Type* const RESET_GPIO = GPIO4;
constexpr uint32_t RESET_PIN = 4;

constexpr uint32_t DMA_CHANNEL = 8;         // audio has 0 to 3
constexpr uint8_t IRQ_PRIORITY = 4;         // may call FreeRTOS; after the audio's
constexpr uint32_t TIMEOUT_MS = 500;        // the most pixels take 30 ms at 17.6 MHz
constexpr uint32_t FIFO_WORDS = 16;
constexpr uint32_t READ_CLOCK_HZ = 2000000; // the ILI9341's limit is about 6 MHz

bool
isIdle()
{
  return LPSPI_GetTxFifoCount(LPSPI4) == 0U && (LPSPI4->SR & LPSPI_SR_MBF_MASK) == 0U;
}

} // namespace

void
DisplaySpi::start(uint32_t clockHz)
{
  if (m_done == nullptr) {
    m_done = xSemaphoreCreateBinaryStatic(&m_doneStorage);
  }

  const gpio_pin_config_t high = { kGPIO_DigitalOutput, 1, kGPIO_NoIntmode };
  GPIO_PinInit(CS_GPIO, CS_PIN, &high);
  GPIO_PinInit(DC_GPIO, DC_PIN, &high);
  GPIO_PinInit(RESET_GPIO, RESET_PIN, &high);
  BOARD_InitDisplayPins();

  setClock(clockHz);

  BOARD_InitDma();
  DMAMUX_SetSource(DMAMUX, DMA_CHANNEL, static_cast<int32_t>(kDmaRequestMuxLPSPI4Tx));
  DMAMUX_EnableChannel(DMAMUX, DMA_CHANNEL);
  EDMA_CreateHandle(&m_dma, DMA0, DMA_CHANNEL); // also enables its interrupt
  EDMA_SetCallback(&m_dma, onDmaDone, this);
  NVIC_SetPriority(DMA8_DMA24_IRQn, IRQ_PRIORITY);

  vTaskDelay(pdMS_TO_TICKS(5));
  GPIO_PinWrite(RESET_GPIO, RESET_PIN, 0);
  vTaskDelay(pdMS_TO_TICKS(10));
  GPIO_PinWrite(RESET_GPIO, RESET_PIN, 1);
  vTaskDelay(pdMS_TO_TICKS(150));
}

uint32_t
DisplaySpi::setClock(uint32_t clockHz)
{
  waitForPixels();
  m_clockHz = clockHz;
  return configure(clockHz);
}

uint32_t
DisplaySpi::configure(uint32_t clockHz)
{
  lpspi_master_config_t config;
  LPSPI_MasterGetDefaultConfig(&config);         // mode 0, most significant bit first
  config.baudRate = clockHz;
  config.pcsToSckDelayInNanoSec = 0;             // between every two frames, so make them short
  config.lastSckToPcsDelayInNanoSec = 0;
  config.betweenTransferDelayInNanoSec = 0;
  LPSPI_MasterInit(LPSPI4, &config, BOARD_BOOTCLOCKRUN_LPSPI_CLK_ROOT);
  LPSPI_SetFifoWatermarks(LPSPI4, FIFO_WORDS / 2U, 0);
  m_prescaler = LPSPI4->TCR & LPSPI_TCR_PRESCALE_MASK;
  const uint32_t divider = ((LPSPI4->CCR & LPSPI_CCR_SCKDIV_MASK) >> LPSPI_CCR_SCKDIV_SHIFT) + 2U;
  return (BOARD_BOOTCLOCKRUN_LPSPI_CLK_ROOT >> (m_prescaler >> LPSPI_TCR_PRESCALE_SHIFT)) / divider;
}

/** Only when idle. */
void
DisplaySpi::setFrame(uint32_t bits, bool receive)
{
  // When not receiving, what comes in must be masked, or the full receive FIFO stops everything
  LPSPI4->TCR = m_prescaler | LPSPI_TCR_FRAMESZ(bits - 1U) | LPSPI_TCR_RXMSK(receive ? 0U : 1U);
}

void
DisplaySpi::waitUntilIdle()
{
  while (!isIdle()) {
  }
}

void
DisplaySpi::sendBytes(const uint8_t* pBytes, size_t count)
{
  for (size_t i = 0; i < count; ++i) {
    while (LPSPI_GetTxFifoCount(LPSPI4) >= FIFO_WORDS) {
    }
    LPSPI_WriteData(LPSPI4, pBytes[i]);
  }
  waitUntilIdle(); // as D/C and CS mustn't change before the last bit has gone
}

/** Leaves the display selected, and expecting the command's data. */
void
DisplaySpi::beginCommand(uint8_t command)
{
  waitForPixels();
  setFrame(8, false);
  GPIO_PinWrite(DC_GPIO, DC_PIN, 0);
  GPIO_PinWrite(CS_GPIO, CS_PIN, 0);
  sendBytes(&command, 1);
  GPIO_PinWrite(DC_GPIO, DC_PIN, 1);
}

void
DisplaySpi::sendCommand(uint8_t command, const uint8_t* pParams, size_t count)
{
  beginCommand(command);
  sendBytes(pParams, count);
  GPIO_PinWrite(CS_GPIO, CS_PIN, 1);
}

void
DisplaySpi::readRegister(uint8_t command, uint8_t* pData, size_t count)
{
  waitForPixels();
  configure(READ_CLOCK_HZ);
  beginCommand(command);
  setFrame(8, true);
  count = (count > 8U) ? 8U : count;
  for (size_t i = 0; i < count; ++i) {
    LPSPI_WriteData(LPSPI4, 0);
  }
  for (size_t i = 0; i < count; ++i) {
    while (LPSPI_GetRxFifoCount(LPSPI4) == 0U) {
    }
    pData[i] = static_cast<uint8_t>(LPSPI_ReadData(LPSPI4));
  }
  waitUntilIdle();
  GPIO_PinWrite(CS_GPIO, CS_PIN, 1);
  configure(m_clockHz);
}

void
DisplaySpi::sendPixels(uint8_t command, const uint16_t* pPixels, uint32_t count)
{
  configASSERT(count > 0 && count <= MAX_PIXELS);
  beginCommand(command);
  // As 16-bit frames, the high byte goes first, as the display wants, without swapping bytes
  setFrame(16, false);

  // The DMA reads memory, not the cache
  constexpr uintptr_t LINE = 32;
  const uintptr_t start = reinterpret_cast<uintptr_t>(pPixels) & ~(LINE - 1U);
  const uintptr_t end = reinterpret_cast<uintptr_t>(pPixels + count);
  SCB_CleanDCache_by_Addr(reinterpret_cast<uint32_t*>(start), static_cast<int32_t>(end - start));

  edma_transfer_config_t transfer;
  EDMA_PrepareTransfer(&transfer,
                       const_cast<uint16_t*>(pPixels), sizeof(uint16_t),
                       reinterpret_cast<void*>(LPSPI_GetTxRegisterAddress(LPSPI4)), sizeof(uint16_t),
                       sizeof(uint16_t), count * sizeof(uint16_t), kEDMA_MemoryToPeripheral);
  EDMA_ClearChannelStatusFlags(DMA0, DMA_CHANNEL, kEDMA_DoneFlag | kEDMA_ErrorFlag);
  EDMA_SetTransferConfig(DMA0, DMA_CHANNEL, &transfer, nullptr);
  EDMA_EnableAutoStopRequest(DMA0, DMA_CHANNEL, true);
  EDMA_EnableChannelInterrupts(DMA0, DMA_CHANNEL, kEDMA_MajorInterruptEnable);

  m_sendingPixels = true;
  LPSPI_EnableDMA(LPSPI4, kLPSPI_TxDmaEnable);
  EDMA_EnableChannelRequest(DMA0, DMA_CHANNEL);
}

/**
 * The DMA has written the last pixels to the SPI's FIFO, which still has to send them. That takes
 * a few microseconds, which is for waitForPixels() to wait rather than an interrupt.
 */
void
DisplaySpi::onDmaDone(edma_handle_t*, void* pUser, bool, uint32_t)
{
  BaseType_t woken = pdFALSE;
  xSemaphoreGiveFromISR(static_cast<DisplaySpi*>(pUser)->m_done, &woken);
  portYIELD_FROM_ISR(woken);
}

void
DisplaySpi::waitForPixels()
{
  if (!m_sendingPixels) {
    return;
  }
  if (xSemaphoreTake(m_done, pdMS_TO_TICKS(TIMEOUT_MS)) != pdTRUE) {
    reportTimeout();
    EDMA_DisableChannelRequest(DMA0, DMA_CHANNEL);
  }
  waitUntilIdle();
  LPSPI_DisableDMA(LPSPI4, kLPSPI_TxDmaEnable);
  GPIO_PinWrite(CS_GPIO, CS_PIN, 1);
  m_sendingPixels = false;
}

/** Should never happen, but without a debugger this is the only way to find out why. */
void
DisplaySpi::reportTimeout()
{
  const auto& tcd = DMA0->TCD[DMA_CHANNEL];
  PRINTF("display: pixels not sent. DMA CSR %x CITER %x ES %x ERQ %x INT %x, SPI SR %x FSR %x DER %x TCR %x\r\n",
         (unsigned)tcd.CSR, (unsigned)tcd.CITER_ELINKNO, (unsigned)DMA0->ES, (unsigned)DMA0->ERQ, (unsigned)DMA0->INT,
         (unsigned)LPSPI4->SR, (unsigned)LPSPI4->FSR, (unsigned)LPSPI4->DER, (unsigned)LPSPI4->TCR);
}

} // namespace teensy41::display
