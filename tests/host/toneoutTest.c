// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The DX25 Project
#include <stdio.h>
#include <math.h>
#include "toneout.h"

#define PI 3.14159265358979323846

static void feed(toneout_t *d, double hz, unsigned ms)
{
    unsigned n = ms * 8u;

    for (unsigned i = 0; i < n; i++) {
        double x = sin(2.0 * PI * hz * i / 8000.0);
        toneout_feed(d, (int16_t)(x * 12000.0));
    }
}

int main(void)
{
    toneout_t d;
    int failures = 0;

    if (!toneout_init(&d, 6000, 9000))
        return 1;

    feed(&d, 600.0, 1000);
    feed(&d, 900.0, 1000);

    printf("Correct A/B: %s\n", d.alert ? "PASS" : "FAIL");
    failures += !d.alert;

    toneout_reset(&d);
    feed(&d, 900.0, 1000);
    feed(&d, 600.0, 1000);

    printf("Reversed B/A: %s\n", !d.alert ? "PASS" : "FAIL");
    failures += d.alert;

    toneout_reset(&d);
    feed(&d, 600.0, 1000);
    feed(&d, 1200.0, 1000);

    printf("Wrong Tone B: %s\n", !d.alert ? "PASS" : "FAIL");
    failures += d.alert;

    toneout_reset(&d);
    feed(&d, 600.0, 200);
    feed(&d, 900.0, 1000);

    printf("Short Tone A: %s\n", !d.alert ? "PASS" : "FAIL");
    failures += d.alert;

    toneout_reset(&d);
    feed(&d, 600.0, 1000);
    feed(&d, 0.0, 1000);
    feed(&d, 900.0, 1000);

    printf("Excessive gap: %s\n", !d.alert ? "PASS" : "FAIL");
    failures += d.alert;

    toneout_reset(&d);
    feed(&d, 600.0, 1000);
    feed(&d, 900.0, 200);
    printf("Short Tone B: %s\n", !d.alert ? "PASS" : "FAIL");
    failures += d.alert;

    toneout_reset(&d);
    feed(&d, 600.0, 10000);
    printf("Continuous Tone A: %s\n", !d.alert ? "PASS" : "FAIL");
    failures += d.alert;

    toneout_reset(&d);
    feed(&d, 900.0, 10000);
    printf("Continuous Tone B: %s\n", !d.alert ? "PASS" : "FAIL");
    failures += d.alert;

    toneout_reset(&d);
    feed(&d, 605.0, 1000);
    feed(&d, 895.0, 1000);
    printf("Frequency drift: %s\n", d.alert ? "PASS" : "FAIL");
    failures += !d.alert;

    toneout_reset(&d);
    feed(&d, 600.0, 1000);
    feed(&d, 0.0, 200);
    feed(&d, 900.0, 1000);
    printf("Valid short gap: %s\n", d.alert ? "PASS" : "FAIL");
    failures += !d.alert;

    toneout_reset(&d);
    feed(&d, 600.0, 1000);
    feed(&d, 900.0, 1000);
    printf("Repeat after reset: %s\n", d.alert ? "PASS" : "FAIL");
    failures += !d.alert;

    toneout_reset(&d);
    feed(&d, 630.0, 1000);
    feed(&d, 900.0, 1000);
    printf("Neighboring Tone A: %s\n", !d.alert ? "PASS" : "FAIL");
    failures += d.alert;

    toneout_reset(&d);
    feed(&d, 600.0, 1000);
    feed(&d, 930.0, 1000);
    printf("Neighboring Tone B: %s\n", !d.alert ? "PASS" : "FAIL");
    failures += d.alert;

    toneout_reset(&d);
    uint32_t rng = 12345u;

    for (unsigned i = 0; i < 480000u; i++) {
        rng = rng * 1664525u + 1013904223u;
        int32_t noise = (int32_t)(rng >> 16) - 32768;
        toneout_feed(&d, (int16_t)(noise / 2));
    }

    printf("60 seconds noise: %s\n", !d.alert ? "PASS" : "FAIL");
    failures += d.alert;

    toneout_reset(&d);
    feed(&d, 600.0, 1000);
    toneout_reset(&d);
    feed(&d, 900.0, 1000);
    printf("Interrupted capture: %s\n", !d.alert ? "PASS" : "FAIL");
    failures += d.alert;

    printf("Decoder state: %zu bytes\n", sizeof(d));
    printf("Failures: %d\n", failures);

    return failures != 0;
}
