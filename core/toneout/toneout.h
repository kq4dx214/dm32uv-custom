// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The DX25 Project
#ifndef DX25_TONEOUT_H
#define DX25_TONEOUT_H

#include <stdint.h>
#include <stdbool.h>

#define TONEOUT_RATE 8000u
#define TONEOUT_WINDOW 320u
#define TONEOUT_MIN_WINDOWS 15u
#define TONEOUT_GAP_WINDOWS 12u

typedef struct {
    float coeff[2];
    float q1[2];
    float q2[2];
    float energy;
    uint16_t samples;
    uint16_t held;
    uint16_t gap;
    uint8_t stage;
    bool valid;
    bool alert;
} toneout_t;

bool toneout_init(toneout_t *d, uint16_t a, uint16_t b);
void toneout_reset(toneout_t *d);
bool toneout_feed(toneout_t *d, int16_t sample);

#endif
