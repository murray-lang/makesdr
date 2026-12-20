#include "teensy41/audio/SaiDuplex.h"

#include <cstring>

#include "fsl_dmamux.h"
#include "teensy41/audio/AudioClocks.h"

namespace teensy41::audio {

namespace {

void
initDmaControllersOnce()
{
  static bool initialised = false;
  if (initialised) {
    return;
  }
  edma_config_t config;
  EDMA_GetDefaultConfig(&config);
  EDMA_Init(DMA0, &config);
  DMAMUX_Init(DMAMUX);
  initialised = true;
}

IRQn_Type
dmaIrqFor(uint32_t channel)
{
  // Channels n and n + 16 share an IRQ: DMA0_DMA16_IRQn .. DMA15_DMA31_IRQn
  return static_cast<IRQn_Type>(DMA0_DMA16_IRQn + static_cast<int>(channel % 16U));
}

int32_t
txRequestFor(I2S_Type* sai)
{
  return (sai == SAI1) ? static_cast<int32_t>(kDmaRequestMuxSai1Tx) : static_cast<int32_t>(kDmaRequestMuxSai2Tx);
}

int32_t
rxRequestFor(I2S_Type* sai)
{
  return (sai == SAI1) ? static_cast<int32_t>(kDmaRequestMuxSai1Rx) : static_cast<int32_t>(kDmaRequestMuxSai2Rx);
}

} // namespace

SaiDuplex::SaiDuplex(const Config& config)
  : m_config(config)
{
}

void
SaiDuplex::setRxCallback(RxCallback callback, void* pContext)
{
  m_rxCallback = callback;
  m_pRxContext = pContext;
}

void
SaiDuplex::setTxCallback(TxCallback callback, void* pContext)
{
  m_txCallback = callback;
  m_pTxContext = pContext;
}

bool
SaiDuplex::start()
{
  if (m_running) {
    return true;
  }
  if ((m_config.sai != SAI1 && m_config.sai != SAI2) || m_config.halfFrames == 0 ||
      (m_config.pRxBuffer == nullptr && m_config.pTxBuffer == nullptr)) {
    return false;
  }
  if (!configureSaiMclk(m_config.sai, m_config.mclkHz)) {
    return false;
  }

  SAI_Init(m_config.sai);
  configureSai();

  initDmaControllersOnce();
  const uint32_t halfWords = m_config.halfFrames * 2U;
  if (m_config.pTxBuffer != nullptr) {
    std::memset(m_config.pTxBuffer, 0, bufferBytes());
    if (m_txCallback != nullptr) {
      m_txCallback(m_pTxContext, m_config.pTxBuffer, m_config.halfFrames);
      m_txCallback(m_pTxContext, m_config.pTxBuffer + halfWords, m_config.halfFrames);
    }
    configureDma(&m_txDma, m_config.txDmaChannel, txRequestFor(m_config.sai), false);
    SAI_TxEnableDMA(m_config.sai, kSAI_FIFORequestDMAEnable, true);
    EDMA_EnableChannelRequest(DMA0, m_config.txDmaChannel);
  }
  if (m_config.pRxBuffer != nullptr) {
    configureDma(&m_rxDma, m_config.rxDmaChannel, rxRequestFor(m_config.sai), true);
    SAI_RxEnableDMA(m_config.sai, kSAI_FIFORequestDMAEnable, true);
    EDMA_EnableChannelRequest(DMA0, m_config.rxDmaChannel);
  }

  // Enable the synchronous half first, then the clock master. (The SDK's
  // enable functions also turn on the master when enabling its follower, so
  // a single direction still gets its clocks.)
  if (m_config.rxIsClockMaster) {
    if (m_config.pTxBuffer != nullptr) {
      SAI_TxEnable(m_config.sai, true);
    }
    SAI_RxEnable(m_config.sai, true);
  }
  else {
    if (m_config.pRxBuffer != nullptr) {
      SAI_RxEnable(m_config.sai, true);
    }
    SAI_TxEnable(m_config.sai, true);
  }
  m_running = true;
  return true;
}

void
SaiDuplex::stop()
{
  if (!m_running) {
    return;
  }
  if (m_config.pTxBuffer != nullptr) {
    SAI_TxEnableDMA(m_config.sai, kSAI_FIFORequestDMAEnable, false);
    DMA0->CERQ = static_cast<uint8_t>(m_config.txDmaChannel);
  }
  if (m_config.pRxBuffer != nullptr) {
    SAI_RxEnableDMA(m_config.sai, kSAI_FIFORequestDMAEnable, false);
    DMA0->CERQ = static_cast<uint8_t>(m_config.rxDmaChannel);
  }
  // Disable the follower before the master. The transmitter can only be
  // disabled while the receiver isn't synchronous to it (and vice versa).
  if (m_config.rxIsClockMaster) {
    SAI_TxEnable(m_config.sai, false);
    SAI_RxEnable(m_config.sai, false);
  }
  else {
    SAI_RxEnable(m_config.sai, false);
    SAI_TxEnable(m_config.sai, false);
  }
  m_running = false;
}

void
SaiDuplex::configureSai()
{
  sai_transceiver_t master;
  SAI_GetClassicI2SConfig(&master, kSAI_WordWidth32bits, kSAI_Stereo, kSAI_Channel0Mask);
  master.masterSlave = kSAI_Master;
  master.syncMode = kSAI_ModeAsync;
  master.bitClock.bclkSource = kSAI_BclkSourceMclkDiv; // MSEL = MCLK1 = this SAI's clock root

  sai_transceiver_t follower = master;
  follower.syncMode = kSAI_ModeSync;

  // Transmit FIFO: ask for data when half empty. Receive: as soon as a word arrives.
  const uint8_t txWatermark = static_cast<uint8_t>(FSL_FEATURE_SAI_FIFO_COUNTn(m_config.sai) / 2);
  const uint8_t rxWatermark = 0;

  if (m_config.rxIsClockMaster) {
    master.fifo.fifoWatermark = rxWatermark;
    follower.fifo.fifoWatermark = txWatermark;
    SAI_RxSetConfig(m_config.sai, &master);
    SAI_TxSetConfig(m_config.sai, &follower); // also leaves the receiver async
    SAI_RxSetBitClockRate(m_config.sai, m_config.mclkHz, m_config.sampleRate, kSAI_WordWidth32bits, 2U);
  }
  else {
    master.fifo.fifoWatermark = txWatermark;
    follower.fifo.fifoWatermark = rxWatermark;
    SAI_TxSetConfig(m_config.sai, &master);
    SAI_RxSetConfig(m_config.sai, &follower); // also leaves the transmitter async
    SAI_TxSetBitClockRate(m_config.sai, m_config.mclkHz, m_config.sampleRate, kSAI_WordWidth32bits, 2U);
  }
}

void
SaiDuplex::configureDma(edma_handle_t* pHandle, uint32_t channel, int32_t request, bool receive)
{
  DMAMUX_SetSource(DMAMUX, channel, request);
  DMAMUX_EnableChannel(DMAMUX, channel);

  EDMA_CreateHandle(pHandle, DMA0, channel); // also enables the channel's NVIC IRQ
  EDMA_SetCallback(pHandle, receive ? &SaiDuplex::rxDmaCallback : &SaiDuplex::txDmaCallback, this);

  const uint32_t bytes = bufferBytes();
  edma_transfer_config_t transfer;
  if (receive) {
    EDMA_PrepareTransfer(&transfer,
                         reinterpret_cast<void*>(SAI_RxGetDataRegisterAddress(m_config.sai, 0)), sizeof(int32_t),
                         m_config.pRxBuffer, sizeof(int32_t),
                         sizeof(int32_t), bytes, kEDMA_PeripheralToMemory);
  }
  else {
    EDMA_PrepareTransfer(&transfer,
                         m_config.pTxBuffer, sizeof(int32_t),
                         reinterpret_cast<void*>(SAI_TxGetDataRegisterAddress(m_config.sai, 0)), sizeof(int32_t),
                         sizeof(int32_t), bytes, kEDMA_MemoryToPeripheral);
  }
  EDMA_SetTransferConfig(DMA0, channel, &transfer, nullptr);

  // Circular: after each major loop, step the memory address back to the
  // buffer start, and keep the request enabled.
  const int32_t rewind = -static_cast<int32_t>(bytes);
  EDMA_SetMajorOffsetConfig(DMA0, channel, receive ? 0 : rewind, receive ? rewind : 0);
  EDMA_EnableAutoStopRequest(DMA0, channel, false);
  EDMA_EnableChannelInterrupts(DMA0, channel, kEDMA_MajorInterruptEnable | kEDMA_HalfInterruptEnable);
  NVIC_SetPriority(dmaIrqFor(channel), m_config.dmaIrqPriority);
}

void
SaiDuplex::rxDmaCallback(edma_handle_t*, void* pUser, bool, uint32_t)
{
  static_cast<SaiDuplex*>(pUser)->onRxDma();
}

void
SaiDuplex::txDmaCallback(edma_handle_t*, void* pUser, bool, uint32_t)
{
  static_cast<SaiDuplex*>(pUser)->onTxDma();
}

void
SaiDuplex::onRxDma()
{
  // Which half just completed follows from where the DMA is writing now: the
  // half interrupt leaves it at the start of the second half, the major one
  // back at the buffer start.
  const uint32_t halfWords = m_config.halfFrames * 2U;
  const uintptr_t base = reinterpret_cast<uintptr_t>(m_config.pRxBuffer);
  const uintptr_t now = DMA0->TCD[m_config.rxDmaChannel].DADDR;
  const int32_t* pDone = (now < base + halfWords * sizeof(int32_t)) ? m_config.pRxBuffer + halfWords
                                                                    : m_config.pRxBuffer;
  m_rxHalfCount = m_rxHalfCount + 1;
  if ((SAI_RxGetStatusFlag(m_config.sai) & kSAI_FIFOErrorFlag) != 0U) {
    SAI_RxClearStatusFlags(m_config.sai, kSAI_FIFOErrorFlag);
    m_rxFifoErrors = m_rxFifoErrors + 1;
  }
  if (m_rxCallback != nullptr) {
    m_rxCallback(m_pRxContext, pDone, m_config.halfFrames);
  }
}

void
SaiDuplex::onTxDma()
{
  const uint32_t halfWords = m_config.halfFrames * 2U;
  const uintptr_t base = reinterpret_cast<uintptr_t>(m_config.pTxBuffer);
  const uintptr_t now = DMA0->TCD[m_config.txDmaChannel].SADDR;
  int32_t* pFree = (now < base + halfWords * sizeof(int32_t)) ? m_config.pTxBuffer + halfWords
                                                              : m_config.pTxBuffer;
  m_txHalfCount = m_txHalfCount + 1;
  if ((SAI_TxGetStatusFlag(m_config.sai) & kSAI_FIFOErrorFlag) != 0U) {
    SAI_TxClearStatusFlags(m_config.sai, kSAI_FIFOErrorFlag);
    m_txFifoErrors = m_txFifoErrors + 1;
  }
  if (m_txCallback != nullptr) {
    m_txCallback(m_pTxContext, pFree, m_config.halfFrames);
  }
}

} // namespace teensy41::audio
