/* Minimal TS3 plugin skeleton for SCBA / Radio processing (scaffold).
 * Conservative defaults: transparent unless user increases settings.
 */

#ifdef _WIN32
#include <windows.h>
#define PLUGINS_EXPORTDLL __declspec(dllexport)
#else
#define PLUGINS_EXPORTDLL __attribute__ ((visibility("default")))
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

#include "dsp.h"

/* Minimal subset of TS3 functions / types to compile scaffold without SDK.
 * Replace with real TeamSpeak headers when integrating. */
typedef unsigned long long uint64;
typedef unsigned int anyID;
struct TS3Functions { void (*printMessageToCurrentTab)(const char*); };

static struct TS3Functions ts3Functions;

static volatile int   g_master  = 1;
static volatile float g_crunch  = 0.0f; /* transparent by default */
static volatile float g_noise   = 0.003f;
static volatile float g_digital = 0.0f;

PLUGINS_EXPORTDLL const char* ts3plugin_name()    { return "SCBA Radio (scaffold)"; }
PLUGINS_EXPORTDLL const char* ts3plugin_version() { return "0.1"; }
PLUGINS_EXPORTDLL int ts3plugin_apiVersion()      { return 26; }
PLUGINS_EXPORTDLL const char* ts3plugin_author()  { return "scaffold"; }

/* Very small per-connection state for demo */
typedef struct {
    int inited;
    BiquadFilter hpf, lpf, presence;
    Distortion sat;
    int decimCnt;
    float decimHold;
    uint32_t prng;
} CState;

#define MAX_CONNS 8
static CState conns[MAX_CONNS];

static CState* getState(uint64 handlerID) {
    if (handlerID == 0) return NULL;
    int freei = -1;
    for (int i=0;i<MAX_CONNS;i++) {
        if (conns[i].inited && conns[i].prng == handlerID) return &conns[i];
        if (!conns[i].inited && freei < 0) freei = i;
    }
    if (freei < 0) return NULL;
    CState* s = &conns[freei];
    memset(s,0,sizeof(*s));
    s->inited = 1; s->prng = (uint32_t)handlerID;
    BiquadFilter_InitHighpass(&s->hpf, 300.0f, 0.707f, 48000.0f);
    BiquadFilter_InitLowpass(&s->lpf, 3000.0f, 0.707f, 48000.0f);
    BiquadFilter_InitPeakEQ(&s->presence, 1500.0f, 1.4f, 2.0f, 48000.0f);
    Distortion_Init(&s->sat, 1.0f);
    s->decimCnt = 0; s->decimHold = 0.0f;
    return s;
}

/* Lightweight LCG */
static uint32_t lcg(uint32_t* s) { *s = (*s) * 1664525u + 1013904223u; return *s; }
static float lcg_noise(uint32_t* s) { return (float)(int32_t)lcg(s) * (1.0f/2147483648.0f); }

/* Called by TS3 when capturing microphone audio. This is a minimal
 * implementation that mirrors the previous project's conservative defaults. */
PLUGINS_EXPORTDLL void ts3plugin_onEditCapturedVoiceDataEvent(uint64 handlerID,
                                                              short* samples,
                                                              int sampleCount,
                                                              int channels,
                                                              int* edited) {
    if (!g_master || !samples || sampleCount<=0) return;
    CState* s = getState(handlerID);
    if (!s) return;
    float crunch = g_crunch; float noise = g_noise; float digital = g_digital;
    s->sat.drive = 1.0f + crunch * 1.0f;
    for (int i=0;i<sampleCount;i++) {
        float x = samples[i] / 32768.0f;
        x = BiquadFilter_Process(&s->hpf, x);
        x = BiquadFilter_Process(&s->lpf, x);
        x = BiquadFilter_Process(&s->presence, x);
        x = Distortion_Process(&s->sat, x);
        x += lcg_noise(&s->prng) * noise;
        if (digital > 0.001f) {
            int dec = 1 + (int)(digital * 15.0f);
            if (--s->decimCnt <= 0) { s->decimCnt = dec; s->decimHold = x; } else x = s->decimHold;
        }
        if (x > 1.0f) x = 1.0f; if (x < -1.0f) x = -1.0f;
        samples[i] = (short)(x * 32767.0f);
    }
    int modified = (crunch > 0.001f) || (noise > 0.0001f) || (digital > 0.001f);
    if (modified) *edited = 1;
}

/* Minimal stubs so the plugin can be extended */
PLUGINS_EXPORTDLL void ts3plugin_setFunctionPointers(const struct TS3Functions funcs) { ts3Functions = funcs; }
PLUGINS_EXPORTDLL int ts3plugin_init() { memset(conns,0,sizeof(conns)); return 0; }
PLUGINS_EXPORTDLL void ts3plugin_shutdown() { /* free resources if needed */ }
