#pragma once

#include <samples/SampleTypes.h>
#include <algorithm>
#include <cstdint>

/**
 * Lets a FIR filter see a block's samples and the ones before it as if contiguous, without
 * copying the whole block: only the windows that reach back before the block are read from
 * here, the rest from the block itself. MAX_TAPS is the longest filter.
 */
template<uint32_t MAX_TAPS>
class SampleHistory
{
public:
  void reset(uint32_t taps)
  {
    m_length = taps - 1U;
    std::fill(std::begin(m_samples), std::end(m_samples), sdrcomplex(0.0f, 0.0f));
  }

  /** Before processing a block. */
  void append(const sdrcomplex* pBlock, uint32_t blockLength)
  {
    std::copy_n(pBlock, std::min(blockLength, m_length), m_samples + m_length);
  }

  /** The window of `taps` samples ending with pBlock[last]. */
  [[nodiscard]] const sdrcomplex* windowEndingAt(const sdrcomplex* pBlock, uint32_t last) const
  {
    return (last < m_length) ? m_samples + last : pBlock + (last - m_length);
  }

  /** After processing it. */
  void retain(const sdrcomplex* pBlock, uint32_t blockLength)
  {
    if (blockLength >= m_length) {
      std::copy_n(pBlock + (blockLength - m_length), m_length, m_samples);
    }
    else {
      std::copy_n(m_samples + blockLength, m_length, m_samples); // forwards, so may overlap
    }
  }

private:
  uint32_t m_length = 0;                   // samples kept from before the block
  sdrcomplex m_samples[2 * (MAX_TAPS - 1U)];  // those, then the start of the block
};
