#ifndef STM32H745I_FFT_H
#define STM32H745I_FFT_H

#include <samples/SampleTypes.h>
#include <stm32h745i/math/arm_math.h>
#include <stm32h745i/math/arm_const_structs.h>
#include <dsp/window/Window.h>

#include <cstring>


template<uint32_t MAX_SIZE>
class Fft
{
public:
  explicit Fft(WindowType window = WindowType::NONE)
  : m_windowType(window)
  {
    m_window =  window == WindowType::HAMMING ? window_hamming
            : window == WindowType::HANNING ? window_hanning
            : window == WindowType::BLACKMAN ? window_blackman
            : window_none;
  }

  uint32_t transform(
  const sdrcomplex* input,
  sdrcomplex* output,
  uint32_t inputLength,
  bool forward,
  bool normalise
  )
  {
    // STM32 FFT is done in-place, so copy the input to the output now and perform
    // the FFT on the output buffer.
    if (forward &&  m_windowType != WindowType::NONE ) {
      for (uint32_t i = 0; i < inputLength; ++i) {
        output[i] = input[i] * m_window(i, inputLength);
      }
    } else if (output != input){
      memcpy(output, input, inputLength * sizeof(sdrcomplex) );
    }

    auto* interleavedBuffer = reinterpret_cast<sdrreal*>(output);

    // Perform FFT (0 = forward, 1 = inverse)
    uint32_t ifftFlag = forward ? 0 : 1;

    arm_cfft_f32(instanceFor(inputLength), interleavedBuffer, ifftFlag, 1);

    // CMSIS divides an inverse transform by its length, but not a forward one. The other
    // Fft implementations divide only if asked to, whichever the direction.
    const bool isNormalised = !forward;
    if (normalise != isNormalised) {
      const auto length = static_cast<sdrreal>(inputLength);
      const sdrreal scale = normalise ? static_cast<sdrreal>(1.0) / length : length;
      for (uint32_t i = 0; i < 2 * inputLength; ++i) {
        interleavedBuffer[i] *= scale;
      }
    }

    return inputLength;
  }

protected:
  static_assert(MAX_SIZE >= 1024 && MAX_SIZE <= 4096);

  // Mentions only the lengths up to MAX_SIZE: each has tables of up to 40KB, which would be
  // linked in even if not needed, unless the optimiser happened to see that
  static const arm_cfft_instance_f32* instanceFor(uint32_t length)
  {
    if constexpr (MAX_SIZE >= 4096) {
      if (length == 4096) {
        return &arm_cfft_sR_f32_len4096;
      }
    }
    if constexpr (MAX_SIZE >= 2048) {
      if (length == 2048) {
        return &arm_cfft_sR_f32_len2048;
      }
    }
    return length == 1024 ? &arm_cfft_sR_f32_len1024 : nullptr;
  }

  WindowType m_windowType;
  WindowFunction m_window;

};

#endif // STM32H745I_FFT_H
