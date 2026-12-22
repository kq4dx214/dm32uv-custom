// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The DX25 Project
#ifndef DX25_TONEOUT_RUNTIME_H
#define DX25_TONEOUT_RUNTIME_H

#include "toneout.h"
#include "toneout_config.h"
#include "hal_afsk.h"

typedef struct {
    toneout_t decoder;
    const hal_afsk_t *capture;
    uint32_t dropped;
    uint32_t quiet_since;
    uint32_t last_audio_ms;
    uint8_t rearm_seconds;
    bool monitor;
    bool running;
    bool alerted;
    bool quiet;
    bool discard;
    bool audio_seen;
} toneout_runtime_t;

bool toneout_runtime_start(
    toneout_runtime_t *s,
    const toneout_config_t *cfg,
    const hal_afsk_t *capture);

void toneout_runtime_stop(toneout_runtime_t *s);

bool toneout_runtime_poll(
    toneout_runtime_t *s,
    bool carrier,
    uint32_t now_ms);

#endif
