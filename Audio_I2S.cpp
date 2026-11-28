
#include "Audio_I2S.h"

AudioI2S::AudioI2S() {
  sampleRate = 48000.0f;
}

void AudioI2S::begin(float fs) {
  sampleRate = fs;

  crossover.configure(
    sampleRate,
    100.0f,
    500.0f,
    3000.0f
  );

  crossover.reset();
}

AudioChannels AudioI2S::processStereo(
  int32_t left,
  int32_t right
) {
  // PCM 24-bit dalam slot 32-bit
  float L = (float)left / 2147483648.0f;
  float R = (float)right / 2147483648.0f;

  // Stereo menjadi mono
  float mono = (L + R) * 0.5f;

  FourWayOutput bands = crossover.process(mono);

  AudioChannels out;

  out.sub  = bands.sub;
  out.low  = bands.low;
  out.mid  = bands.mid;
  out.high = bands.high;

  return out;
}

void AudioI2S::setCrossover(
  float subLow,
  float lowMid,
  float midHigh
) {
  crossover.configure(
    sampleRate,
    subLow,
    lowMid,
    midHigh
  );
}

void AudioI2S::reset() {
  crossover.reset();
}
