#ifndef SCBA_DSP_H
#define SCBA_DSP_H

#include <stdint.h>

typedef struct { float a0,a1,a2,b1,b2; float z1,z2; } BiquadFilter;
void BiquadFilter_InitLowpass(BiquadFilter* f, float cutoff, float q, float sampleRate);
void BiquadFilter_InitHighpass(BiquadFilter* f, float cutoff, float q, float sampleRate);
void BiquadFilter_InitPeakEQ(BiquadFilter* f, float freq, float q, float gainDB, float sampleRate);
float BiquadFilter_Process(BiquadFilter* f, float in);

typedef struct { float drive; } Distortion;
void Distortion_Init(Distortion* d, float drive);
float Distortion_Process(Distortion* d, float in);

#endif
