// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The DX25 Project

#include "toneout_runtime.h"
#include <math.h>
#include <stdio.h>

static unsigned failures;
static unsigned starts, stops;
static uint32_t dropped, now;
static uint16_t remaining;
static double frequency, phase;
static bool allow_start = true;

static void check(bool ok, const char *name)
{
    printf("%s: %s\n", name, ok ? "PASS" : "FAIL");
    if (!ok) failures++;
}

static bool rx_start(void)
{
    starts++;
    return allow_start;
}

static void rx_stop(void)
{
    stops++;
    remaining = 0;
}

static uint32_t rx_dropped(void)
{
    return dropped;
}

static uint16_t rx_read(int16_t *buf, uint16_t max)
{
    uint16_t n = remaining < max ? remaining : max;

    for (uint16_t i = 0; i < n; i++) {
        buf[i] = frequency == 0.0 ? 0 : (int16_t)(12000.0 * sin(phase));
        phase += 6.283185307179586 * frequency / 8000.0;
    }

    remaining -= n;
    return n;
}

static const hal_afsk_t capture = {
    .rx_rate_hz = 8000,
    .rx_start = rx_start,
    .rx_stop = rx_stop,
    .rx_read = rx_read,
    .rx_dropped = rx_dropped
};

static bool feed(toneout_runtime_t *s, double hz,
                 unsigned ms, bool carrier)
{
    frequency = hz;

    for (unsigned t = 0; t < ms; t += 25) {
        remaining = 200;
        now += 25;
        toneout_runtime_poll(s, carrier, now);
    }

    return s->alerted;
}

int main(void)
{
    toneout_runtime_t s = {0};
    toneout_config_t cfg = {6005, 9007, 10, false};

    check(toneout_runtime_start(&s, &cfg, &capture),
          "Capture start");

    check(!toneout_runtime_start(&s, &cfg, &capture),
          "Duplicate capture rejected");

    check(!feed(&s, 600.5, 1000, true),
          "Tone A remains muted");

    check(feed(&s, 900.7, 1000, true),
          "Correct pair alerts");

    check(feed(&s, 0, 15000, true),
          "Carrier holds alert");

    check(feed(&s, 0, 5000, false),
          "Alert held during rearm delay");

    check(feed(&s, 0, 1000, true),
          "Returning carrier cancels rearm");

    check(feed(&s, 0, 9975, false),
          "Full quiet interval required");

    check(!feed(&s, 0, 50, false),
          "Automatic rearm");

    check(!feed(&s, 900.7, 1000, true),
          "Tone B alone rejected after rearm");

    toneout_runtime_stop(&s);

    check(!s.running && !s.alerted && stops == 1,
          "Capture released");

    check(toneout_runtime_start(&s, &cfg, &capture),
          "Capture restart");

    feed(&s, 600.5, 1000, true);
    dropped++;

    check(!feed(&s, 900.7, 1000, true),
          "Dropped audio invalidates sequence");

    feed(&s, 600.5, 1000, true);
    feed(&s, 0, 25, false);

    check(!feed(&s, 900.7, 1000, true),
          "Carrier loss invalidates sequence");

    toneout_runtime_stop(&s);

    check(toneout_runtime_start(&s, &cfg, &capture),
          "Capture stall test start");

    feed(&s, 600.5, 1000, true);

    remaining = 0;
    for (unsigned t = 0; t < 500; t += 25) {
        now += 25;
        toneout_runtime_poll(&s, true, now);
    }

    check(!feed(&s, 900.7, 1000, true),
          "Capture stall invalidates incomplete pair");

    feed(&s, 600.5, 1000, true);

    check(feed(&s, 900.7, 1000, true),
          "Valid pair accepted after capture recovery");

    toneout_runtime_stop(&s);

    allow_start = false;

    check(!toneout_runtime_start(&s, &cfg, &capture),
          "Capture failure handled");

    check(!s.running && !s.alerted,
          "Capture failure remains unarmed");

    allow_start = true;
    cfg.rearm_seconds = 1;

    check(toneout_runtime_start(&s, &cfg, &capture),
          "Custom rearm configuration");

    feed(&s, 600.5, 1000, true);
    check(feed(&s, 900.7, 1000, true),
          "Custom rearm pair alerts");

    check(!feed(&s, 0, 1025, false),
          "One-second automatic rearm");

    toneout_runtime_stop(&s);

    cfg.monitor = true;
    cfg.rearm_seconds = 1;

    check(toneout_runtime_start(&s, &cfg, &capture),
          "Monitor capture start");

    check(s.running && s.monitor && !s.alerted,
          "Monitor armed without alert");

    check(!feed(&s, 1200.0, 1000, true),
          "Monitor unrelated audio does not alert");

    feed(&s, 0, 100, false);

    check(!feed(&s, 600.5, 1000, true),
          "Monitor Tone A alone does not alert");

    check(feed(&s, 900.7, 1000, true),
          "Monitor correct pair alerts");

    check(!feed(&s, 0, 1025, false),
          "Monitor automatic rearm");

    check(s.running && s.monitor,
          "Monitor remains enabled after rearm");

    toneout_runtime_stop(&s);

    check(!s.running && !s.monitor && !s.alerted,
          "Monitor capture released");

    printf("Runtime state: %u bytes\n",
           (unsigned)sizeof(s));

    printf("Failures: %u\n", failures);

    return failures ? 1 : 0;
}
