#include "dsp.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void BiquadFilter_InitLowpass(BiquadFilter* f, float cutoff, float q, float sampleRate) {
    if (!f) return;
    if (sampleRate <= 0.0f) sampleRate = 48000.0f;
    if (cutoff <= 0.0f || cutoff >= sampleRate * 0.499f) cutoff = sampleRate * 0.25f;
    if (q <= 0.0f) q = 0.707f;
    float w0 = 2.0f * (float)M_PI * cutoff / sampleRate;
    float cosw0 = cosf(w0);
    float alpha = sinf(w0) / (2.0f * q);
    float a0inv = 1.0f / (1.0f + alpha);
    f->a0 = ((1.0f - cosw0) * 0.5f) * a0inv;
    f->a1 =  (1.0f - cosw0)         * a0inv;
    f->a2 = ((1.0f - cosw0) * 0.5f) * a0inv;
    f->b1 = (-2.0f * cosw0)         * a0inv;
    f->b2 =  (1.0f - alpha)         * a0inv;
    f->z1 = f->z2 = 0.0f;
}

void BiquadFilter_InitHighpass(BiquadFilter* f, float cutoff, float q, float sampleRate) {
    if (!f) return;
    if (sampleRate <= 0.0f) sampleRate = 48000.0f;
    if (cutoff <= 0.0f || cutoff >= sampleRate * 0.499f) cutoff = sampleRate * 0.25f;
    if (q <= 0.0f) q = 0.707f;
    float w0 = 2.0f * (float)M_PI * cutoff / sampleRate;
    float cosw0 = cosf(w0);
    float alpha = sinf(w0) / (2.0f * q);
    float a0inv = 1.0f / (1.0f + alpha);
    f->a0 =  ((1.0f + cosw0) * 0.5f) * a0inv;
    f->a1 = -(1.0f + cosw0)          * a0inv;
    f->a2 =  ((1.0f + cosw0) * 0.5f) * a0inv;
    f->b1 =  (-2.0f * cosw0)         * a0inv;
    f->b2 =   (1.0f - alpha)         * a0inv;
    f->z1 = f->z2 = 0.0f;
}

void BiquadFilter_InitPeakEQ(BiquadFilter* f, float freq, float q, float gainDB, float sampleRate) {
    if (!f) return;
    if (sampleRate <= 0.0f) sampleRate = 48000.0f;
    if (freq <= 0.0f || freq >= sampleRate * 0.499f) freq = 1000.0f;
    if (q <= 0.0f) q = 1.0f;
    float A = powf(10.0f, gainDB / 40.0f);
    float w0 = 2.0f * (float)M_PI * freq / sampleRate;
    float cosw0 = cosf(w0);
    float alpha = sinf(w0) / (2.0f * q);
    float a0inv = 1.0f / (1.0f + alpha / A);
    f->a0 =  (1.0f + alpha * A) * a0inv;
    f->a1 = (-2.0f * cosw0)     * a0inv;
    f->a2 =  (1.0f - alpha * A) * a0inv;
    f->b1 = (-2.0f * cosw0)     * a0inv;
    f->b2 =  (1.0f - alpha / A) * a0inv;
    f->z1 = f->z2 = 0.0f;
}

float BiquadFilter_Process(BiquadFilter* f, float in) {
    float out = in * f->a0 + f->z1;
    f->z1 = in * f->a1 - out * f->b1 + f->z2;
    f->z2 = in * f->a2 - out * f->b2;
    return out;
}

void Distortion_Init(Distortion* d, float drive) {
    if (!d) return;
    d->drive = (drive > 0.0f) ? drive : 1.0f;
}

float Distortion_Process(Distortion* d, float in) {
    float x = d->drive * in;
    float ax = x < 0.0f ? -x : x;
    return x / (1.0f + ax);
}
