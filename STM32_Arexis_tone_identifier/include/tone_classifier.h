#ifndef TONE_CLASSIFIER_H
#define TONE_CLASSIFIER_H

#include <stdint.h>

#define TONE_SAMPLE_RATE_HZ 2000u
#define TONE_SAMPLE_COUNT 200u

typedef enum {
    TONE_UNKNOWN = 0,
    TONE_A,
    TONE_B,
    TONE_C
} ToneType;

typedef struct {
    ToneType tone;
    float rms_counts;
    float confidence;
} ToneResult;

/* A block of 200 unsigned 12-bit samples from a low-frequency lab source. */
ToneResult classify_audio_tone(const uint16_t samples[TONE_SAMPLE_COUNT]);

#endif
