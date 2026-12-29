#include "tone_classifier.h"
#include <math.h>

#define PI_F 3.14159265358979323846f
#define MIN_RMS_COUNTS 35.0f
#define MIN_CONFIDENCE 0.65f
#define MIN_DOMINANCE 2.0f

/* Only the three fixed classroom tone categories are evaluated.
 * Evaluate 3 adjacent 10 Hz bins per category. */
static const unsigned tone_bins[3][3] = {
    {9u, 10u, 11u},
    {24u, 25u, 26u},
    {39u, 40u, 41u}
};

/* Goertzel evaluates one DFT bin without a full FFT. */
static float bin_energy(const uint16_t *samples, float mean, unsigned bin)
{
    const float coefficient =
        2.0f * cosf(2.0f * PI_F * (float)bin / TONE_SAMPLE_COUNT);
    float previous = 0.0f;
    float older = 0.0f;

    for (unsigned i = 0; i < TONE_SAMPLE_COUNT; ++i) {
        const float current = (float)samples[i] - mean
                            + coefficient * previous - older;
        older = previous;
        previous = current;
    }
    const float power = previous * previous + older * older
                      - coefficient * previous * older;
    return fmaxf(power, 0.0f);
}

ToneResult classify_audio_tone(const uint16_t samples[TONE_SAMPLE_COUNT])
{
    ToneResult result = {TONE_UNKNOWN, 0.0f, 0.0f};
    float mean = 0.0f;
    float energy = 0.0f;
    float bands[3] = {0.0f, 0.0f, 0.0f};
    unsigned clipped = 0;

    if (!samples) return result;
    for (unsigned i = 0; i < TONE_SAMPLE_COUNT; ++i) {
        if (samples[i] > 4095u) return result;
        if (samples[i] <= 5u || samples[i] >= 4090u) ++clipped;
        mean += (float)samples[i];
    }
    mean /= TONE_SAMPLE_COUNT;
    for (unsigned i = 0; i < TONE_SAMPLE_COUNT; ++i) {
        const float x = (float)samples[i] - mean;
        energy += x * x;
    }
    result.rms_counts = sqrtf(energy / TONE_SAMPLE_COUNT);
    if (clipped > 0u || result.rms_counts < MIN_RMS_COUNTS)
        return result;

    for (unsigned group = 0; group < 3u; ++group) {
        for (unsigned j = 0; j < 3u; ++j) {
            bands[group] += bin_energy(samples, mean, tone_bins[group][j]);
        }
    }

    unsigned best = 0;
    for (unsigned i = 1; i < 3u; ++i)
        if (bands[i] > bands[best]) best = i;
    float second = 0.0f;
    for (unsigned i = 0; i < 3u; ++i)
        if (i != best && bands[i] > second) second = bands[i];

    /* Parseval: one-sided, non-DC bin energy relative to total energy. */
    result.confidence = fminf(1.0f, 2.0f * bands[best] /
                                  (TONE_SAMPLE_COUNT * energy));
    if (result.confidence >= MIN_CONFIDENCE &&
        bands[best] > MIN_DOMINANCE * second) {
        result.tone = (ToneType)(best + 1u);
    }
    return result;
}
