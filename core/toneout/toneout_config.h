// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The DX25 Project
#ifndef DX25_TONEOUT_CONFIG_H
#define DX25_TONEOUT_CONFIG_H

#include <stdint.h>
#include <stdbool.h>

#define TONEOUT_CONFIG_VERSION 2u
#define TONEOUT_CONFIG_VERSION_LEGACY 1u
#define TONEOUT_CONFIG_BYTES 6u
#define TONEOUT_REARM_DEFAULT 10u
#define TONEOUT_REARM_MIN 1u
#define TONEOUT_REARM_MAX 120u
#define TONEOUT_MONITOR_FLAG 0x80u

typedef struct {
    uint16_t tone_a;
    uint16_t tone_b;
    uint8_t rearm_seconds;
    bool monitor;
} toneout_config_t;

bool toneout_config_valid(const toneout_config_t *cfg);

bool toneout_config_encode(
    const toneout_config_t *cfg,
    uint8_t out[TONEOUT_CONFIG_BYTES]);

bool toneout_config_decode(
    toneout_config_t *cfg,
    const uint8_t *data,
    uint16_t len);

#endif
