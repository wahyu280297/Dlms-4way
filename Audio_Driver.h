
#pragma once

#include <Arduino.h>
#include "driver/i2s.h"

#define AUDIO_SAMPLE_RATE 48000
#define AUDIO_BITS        I2S_BITS_PER_SAMPLE_32BIT

class AudioDriver {
public:
  bool beginADC();
  bool beginDAC1();
  bool beginDAC2();

  bool readStereo(int32_t &left, int32_t &right);

  bool writeDAC1(int32_t sub, int32_t low);
  bool writeDAC2(int32_t mid, int32_t high);

  void stop();
};
