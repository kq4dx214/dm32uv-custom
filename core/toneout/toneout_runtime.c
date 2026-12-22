// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The DX25 Project

#include "toneout_runtime.h"
#include <string.h>

#define TONEOUT_AUDIO_TIMEOUT_MS 100u

bool toneout_runtime_start(
    toneout_runtime_t *s,
    const toneout_config_t *cfg,
    const hal_afsk_t *capture)
{
    if (!s || s->running)
        return false;

    memset(s, 0, sizeof(*s));

    if (!toneout_config_valid(cfg) ||
        !capture ||
        capture->rx_rate_hz != 8000 ||
        !capture->rx_start ||
        !capture->rx_read ||
        !capture->rx_stop ||
        !capture->rx_dropped)
        return false;

    if (!toneout_init(&s->decoder, cfg->tone_a, cfg->tone_b))
        return false;

    if (!capture->rx_start())
        return false;

    s->capture = capture;
    s->rearm_seconds = cfg->rearm_seconds;
    s->monitor = cfg->monitor;
    s->dropped = capture->rx_dropped();
    s->running = true;

    return true;
}

void toneout_runtime_stop(toneout_runtime_t *s)
{
    if (!s)
        return;

    if (s->running && s->capture)
        s->capture->rx_stop();

    memset(s, 0, sizeof(*s));
}

bool toneout_runtime_poll(
    toneout_runtime_t *s,
    bool carrier,
    uint32_t now_ms)
{
    if (!s || !s->running)
        return false;

    const hal_afsk_t *h = s->capture;
    int16_t pcm[64];

    if (s->alerted) {
        if (carrier) {
            s->quiet = false;
        } else if (!s->quiet) {
            s->quiet = true;
            s->quiet_since = now_ms;
        } else if ((uint32_t)(now_ms - s->quiet_since) >=
                   (uint32_t)s->rearm_seconds * 1000u) {
            s->alerted = false;
            s->quiet = false;
            toneout_reset(&s->decoder);
        }
    }

    uint32_t dropped = h->rx_dropped();
    if (dropped != s->dropped || !carrier)
        s->discard = true;

    // Never join tone fragments across a stalled audio stream.
    if (s->audio_seen &&
        (uint32_t)(now_ms - s->last_audio_ms) >=
            TONEOUT_AUDIO_TIMEOUT_MS) {
        toneout_reset(&s->decoder);
        s->discard = true;
        s->audio_seen = false;
    }

    bool clean = !s->discard;
    bool detected = false;

    if (!clean || !carrier)
        toneout_reset(&s->decoder);

    for (unsigned block = 0; block < 16; block++) {
        uint16_t n = h->rx_read(pcm, 64);

        if (!n) {
            s->discard = false;
            break;
        }

        s->last_audio_ms = now_ms;
        s->audio_seen = true;

        if (clean && carrier && !s->alerted) {
            for (uint16_t i = 0; i < n; i++) {
                if (toneout_feed(&s->decoder, pcm[i]))
                    detected = true;
            }
        }
    }

    uint32_t after = h->rx_dropped();

    if (after != dropped)
        s->discard = true;

    if (!clean || after != dropped) {
        toneout_reset(&s->decoder);
        detected = false;
    }

    s->dropped = after;

    if (detected) {
        s->alerted = true;
        s->quiet = false;
    }

    return s->alerted;
}
