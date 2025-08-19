#include "tones.h"

// Edit this table to change the test sequence without touching audio code.
const tone_t g_demo_tones[] = {
    { 440, 600 },
    { 660, 400 },
    { 880, 400 },
    { 523, 600 },
};

const int g_demo_tone_count = sizeof(g_demo_tones) / sizeof(g_demo_tones[0]);