// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The DX25 Project
#include "toneout.h"
#include <math.h>
#include <string.h>

#define PI 3.14159265358979323846f

void toneout_reset(toneout_t *d)
{
    d->q1[0] = d->q1[1] = 0;
    d->q2[0] = d->q2[1] = 0;
    d->energy = 0;
    d->samples = 0;
    d->held = 0;
    d->gap = 0;
    d->stage = 0;
    d->alert = false;
}

bool toneout_init(toneout_t *d, uint16_t a, uint16_t b)
{
    memset(d, 0, sizeof(*d));

    // Frequencies stored in tenths of a hertz.
    if (a < 2500u || a > 30000u ||
        b < 2500u || b > 30000u ||
        a == b)
        return false;

    d->coeff[0] = 2.0f * cosf(2.0f * PI * a /
                              (10.0f * TONEOUT_RATE));
    d->coeff[1] = 2.0f * cosf(2.0f * PI * b /
                              (10.0f * TONEOUT_RATE));
    d->valid = true;
    return true;
}

bool toneout_feed(toneout_t *d, int16_t sample)
{
    if (!d->valid)
        return false;

    if (d->alert)
        return true;

    float x = (float)sample / 32768.0f;
    d->energy += x * x;

    for (unsigned i = 0; i < 2; i++) {
        float q = x + d->coeff[i] * d->q1[i]
                    - d->q2[i];
        d->q2[i] = d->q1[i];
        d->q1[i] = q;
    }

    if (++d->samples < TONEOUT_WINDOW)
        return false;

    float p[2];

    for (unsigned i = 0; i < 2; i++) {
        p[i] = d->q1[i] * d->q1[i]
             + d->q2[i] * d->q2[i]
             - d->coeff[i] * d->q1[i] * d->q2[i];

        d->q1[i] = d->q2[i] = 0;
    }

    float threshold = d->energy * TONEOUT_WINDOW * 0.30f;
    bool level = d->energy > 0.0005f;
    bool a = level && p[0] > threshold &&
             p[0] > 2.0f * p[1];
    bool b = level && p[1] > threshold &&
             p[1] > 2.0f * p[0];

    d->samples = 0;
    d->energy = 0;

    switch (d->stage) {
    case 0:
        if (a) {
            if (++d->held >= TONEOUT_MIN_WINDOWS) {
                d->stage = 1;
                d->held = 0;
            }
        } else {
            d->held = 0;
        }
        break;

    case 1:
        if (a) {
            d->gap = 0;
        } else if (b) {
            d->stage = 2;
            d->held = 1;
        } else if (++d->gap > TONEOUT_GAP_WINDOWS) {
            toneout_reset(d);
        }
        break;

    case 2:
        if (b) {
            if (++d->held >= TONEOUT_MIN_WINDOWS)
                d->alert = true;
        } else {
            toneout_reset(d);
        }
        break;

    default:
        toneout_reset(d);
        break;
    }

    return d->alert;
}
