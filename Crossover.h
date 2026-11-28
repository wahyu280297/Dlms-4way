
#pragma once

struct FourWayOutput {
  float sub;
  float low;
  float mid;
  float high;
};

class Biquad {
public:
  Biquad();

  void setLowPass(float sampleRate, float frequency);
  void setHighPass(float sampleRate, float frequency);
  float process(float input);
  void reset();

private:
  float b0, b1, b2;
  float a1, a2;
  float z1, z2;
};

class LR4Split {
public:
  void configure(float sampleRate, float frequency);
  void process(float input, float &low, float &high);
  void reset();

private:
  Biquad lp1, lp2;
  Biquad hp1, hp2;
};

class FourWayCrossover {
public:
  void configure(float sampleRate,
                 float frequency1,
                 float frequency2,
                 float frequency3);

  FourWayOutput process(float input);
  void reset();

private:
  LR4Split split1;
  LR4Split split2;
  LR4Split split3;
};
