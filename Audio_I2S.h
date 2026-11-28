
#pragma once

#include <Arduino.h>
#include "Crossover.h"

struct AudioChannels {
  float sub;
  float low;
  float mid;
  float high;
};

class AudioI2S {
public:
  AudioI2S();

  void begin(float sampleRate);

  AudioChannels processStereo(
    int32_t left,
    int32_t right
  );

  void setCrossover(
    float subLow,
    float lowMid,
    float midHigh
  );

  void reset();

private:
  float sampleRate;
  FourWayCrossover crossover;
};
