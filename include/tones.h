#ifndef TONES_H
#define TONES_H

#include <stdint.h>

typedef struct {
    int freq_hz;        // Frequency in Hz
    int duration_ms;    // Duration in milliseconds
} tone_t;

// Editable tone table for demos/tests. Update freely.
extern const tone_t g_demo_tones[];
extern const int g_demo_tone_count;

#endif // TONES_H
