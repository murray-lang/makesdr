#pragma once

#include <cstdint>

#include "fsl_edma.h"
#include "fsl_sai.h"

namespace teensy41::audio {

/**
 * One SAI (SAI1 or SAI2) as I2S clock master, streaming continuously in one
 * or both directions through circular eDMA buffers.
 *
 * Each direction's buffer holds two halves of `halfFrames` stereo frames,
 * interleaved L,R as int32 (32-bit slots; the codec's 24-bit samples are
 * MSB-aligned). The callbacks run in DMA interrupt context once per half:
 * the receive callback gets the half that has just been filled, the transmit
 * callback fills the half that has just been sent. Each has a whole half
 * period (halfFrames / sampleRate) before the DMA comes back round.
 *
 * Buffers must be DMA-accessible and not cached: declare them with
 * AT_NONCACHEABLE_SECTION_ALIGN (DTCM on this board).
 */
class SaiDuplex
{
public:
  using RxCallback = void (*)(void* pContext, const int32_t* pFrames, uint32_t frameCount);
  using TxCallback = void (*)(void* pContext, int32_t* pFrames, uint32_t frameCount);

  struct Config
  {
    I2S_Type* sai;              ///< SAI1 or SAI2
    uint32_t sampleRate;        ///< frame rate (LRCLK)
    uint32_t mclkHz;            ///< from the audio PLL, see AudioClocks.h
    bool rxIsClockMaster;       ///< which half drives BCLK/LRCLK pins (SAI1: rx, SAI2: tx on Teensy)
    uint32_t rxDmaChannel;      ///< eDMA channel 0..31
    uint32_t txDmaChannel;
    int32_t* pRxBuffer;         ///< 2 x halfFrames x 2 words, or nullptr for no receive
    int32_t* pTxBuffer;         ///< 2 x halfFrames x 2 words, or nullptr for no transmit
    uint32_t halfFrames;
    uint8_t dmaIrqPriority;     ///< NVIC priority; >= configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY to use FromISR APIs
  };

  explicit SaiDuplex(const Config& config);
  SaiDuplex(const SaiDuplex&) = delete;
  SaiDuplex& operator=(const SaiDuplex&) = delete;

  void setRxCallback(RxCallback callback, void* pContext);
  void setTxCallback(TxCallback callback, void* pContext);

  /**
   * Sets up the clock root, SAI and DMA, then starts streaming. The transmit
   * buffer is cleared, then each half is filled by the transmit callback
   * before starting (if one is set).
   */
  bool start();
  void stop();

  const Config& config() const { return m_config; }
  uint32_t rxHalfCount() const { return m_rxHalfCount; }
  uint32_t txHalfCount() const { return m_txHalfCount; }
  uint32_t rxFifoErrors() const { return m_rxFifoErrors; }
  uint32_t txFifoErrors() const { return m_txFifoErrors; }

private:
  static void rxDmaCallback(edma_handle_t* pHandle, void* pUser, bool transferDone, uint32_t tcds);
  static void txDmaCallback(edma_handle_t* pHandle, void* pUser, bool transferDone, uint32_t tcds);
  void onRxDma();
  void onTxDma();

  void configureSai();
  void configureDma(edma_handle_t* pHandle, uint32_t channel, int32_t request, bool receive);
  uint32_t bufferBytes() const { return m_config.halfFrames * 2U * 2U * sizeof(int32_t); }

  Config m_config;
  edma_handle_t m_rxDma{};
  edma_handle_t m_txDma{};
  RxCallback m_rxCallback = nullptr;
  void* m_pRxContext = nullptr;
  TxCallback m_txCallback = nullptr;
  void* m_pTxContext = nullptr;
  volatile uint32_t m_rxHalfCount = 0;
  volatile uint32_t m_txHalfCount = 0;
  volatile uint32_t m_rxFifoErrors = 0;
  volatile uint32_t m_txFifoErrors = 0;
  bool m_running = false;
};

} // namespace teensy41::audio
