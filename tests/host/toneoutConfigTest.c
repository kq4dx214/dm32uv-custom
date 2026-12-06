// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The DX25 Project
#include <stdio.h>
#include "toneout_config.h"

static int failures;

static void check(const char *name, bool ok)
{
    printf("%s: %s\n", name, ok ? "PASS" : "FAIL");
    failures += !ok;
}

int main(void)
{
    toneout_config_t a = {6005, 9007, 10};
    toneout_config_t b = {0};
    uint8_t data[TONEOUT_CONFIG_BYTES] = {0};

    check("Valid configuration",
          toneout_config_valid(&a));

    check("Encode configuration",
          toneout_config_encode(&a, data));

    check("Decode configuration",
          toneout_config_decode(&b, data, sizeof(data)));

    check("Decimal frequency preservation",
          a.tone_a == b.tone_a &&
          a.tone_b == b.tone_b);

    check("Rearm preservation",
          b.rearm_seconds == 10);

    check("Truncated record rejected",
          !toneout_config_decode(&b, data, 5));

    data[0] = 99;
    check("Unknown version rejected",
          !toneout_config_decode(&b, data, sizeof(data)));

    a.tone_a = 1000;
    check("Invalid frequency rejected",
          !toneout_config_valid(&a));

    a.tone_a = a.tone_b;
    check("Identical tones rejected",
          !toneout_config_valid(&a));

    a.tone_a = 6005;
    a.rearm_seconds = 0;
    check("Zero rearm rejected",
          !toneout_config_valid(&a));

    a.rearm_seconds = 120;
    check("Maximum rearm accepted",
          toneout_config_valid(&a));

    a.rearm_seconds = 121;
    check("Excessive rearm rejected",
          !toneout_config_valid(&a));

    printf("Failures: %d\n", failures);
    return failures != 0;
}
