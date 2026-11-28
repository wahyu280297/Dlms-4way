
#include "Crossover.h"
#include <math.h>

Biquad::Biquad() {
  b0 = b1 = b2 = 0.0f;
  a1 = a2 = 0.0f;
  reset();
}

void Biquad::reset() {
  z1 = 0.0f;
  z2 = 0.0f;
}

void Biquad::setLowPass(float fs, float fc) {
  const float Q = 0.70710678f;
  float w = 2.0f * 3.14159265f * fc / fs;
  float c = cosf(w);
  float a = sinf(w) / (2.0f * Q);
  float d = 1.0f + a;

  b0 = ((1.0f - c) * 0.5f) / d;
  b1 = (1.0f - c) / d;
  b2 = b0;
  a1 = (-2.0f * c) / d;
  a2 = (1.0f - a) / d;

  reset();
}

void Biquad::setHighPass(float fs, float fc) {
  const float Q = 0.70710678f;
  float w = 2.0f * 3.14159265f * fc / fs;
  float c = cosf(w);
  float a = sinf(w) / (2.0f * Q);
  float d = 1.0f + a;

  b0 = ((1.0f + c) * 0.5f) / d;
  b1 = -(1.0f + c) / d;
  b2 = b0;
  a1 = (-2.0f * c) / d;
  a2 = (1.0f - a) / d;

  reset();
}

float Biquad::process(float x) {
  float y = b0 * x + z1;

  z1 = b1 * x - a1 * y + z2;
  z2 = b2 * x - a2 * y;

  return y;
}

void LR4Split::configure(float fs, float fc) {
  lp1.setLowPass(fs, fc);
  lp2.setLowPass(fs, fc);

  hp1.setHighPass(fs, fc);
  hp2.setHighPass(fs, fc);
}

void LR4Split::process(
  float input,
  float &low,
  float &high
) {
  low = lp2.process(lp1.process(input));
  high = hp2.process(hp1.process(input));
}

void LR4Split::reset() {
  lp1.reset();
  lp2.reset();
  hp1.reset();
  hp2.reset();
}

void FourWayCrossover::configure(
  float fs,
  float f1,
  float f2,
  float f3
) {
  if (fs <= 0.0f ||
      f1 <= 0.0f ||
      f1 >= f2 ||
      f2 >= f3 ||
      f3 >= fs * 0.45f) {
    return;
  }

  split1.configure(fs, f1);
  split2.configure(fs, f2);
  split3.configure(fs, f3);
}

FourWayOutput FourWayCrossover::process(float input) {
  FourWayOutput out;

  float high1;
  float high2;

  split1.process(input, out.sub, high1);
  split2.process(high1, out.low, high2);
  split3.process(high2, out.mid, out.high);

  return out;
}

void FourWayCrossover::reset() {
  split1.reset();
  split2.reset();
  split3.reset();
}
