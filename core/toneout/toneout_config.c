// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The DX25 Project
#include "toneout_config.h"

bool toneout_config_valid(const toneout_config_t *cfg)
{
    return cfg &&
           cfg->tone_a >= 2500u &&
           cfg->tone_a <= 30000u &&
           cfg->tone_b >= 2500u &&
           cfg->tone_b <= 30000u &&
           cfg->tone_a != cfg->tone_b &&
           cfg->rearm_seconds >= TONEOUT_REARM_MIN &&
           cfg->rearm_seconds <= TONEOUT_REARM_MAX;
}

bool toneout_config_encode(
    const toneout_config_t *cfg,
    uint8_t out[TONEOUT_CONFIG_BYTES])
{
    if (!out || !toneout_config_valid(cfg))
        return false;

    out[0] = cfg->monitor ?
        TONEOUT_CONFIG_VERSION :
        TONEOUT_CONFIG_VERSION_LEGACY;

    out[1] = (uint8_t)cfg->tone_a;
    out[2] = (uint8_t)(cfg->tone_a >> 8);
    out[3] = (uint8_t)cfg->tone_b;
    out[4] = (uint8_t)(cfg->tone_b >> 8);
    out[5] = cfg->rearm_seconds |
        (cfg->monitor ? TONEOUT_MONITOR_FLAG : 0u);

    return true;
}

bool toneout_config_decode(
    toneout_config_t *cfg,
    const uint8_t *data,
    uint16_t len)
{
    if (!cfg || !data ||
        len < TONEOUT_CONFIG_BYTES ||
        (data[0] != TONEOUT_CONFIG_VERSION &&
         data[0] != TONEOUT_CONFIG_VERSION_LEGACY))
        return false;

    bool modern = data[0] == TONEOUT_CONFIG_VERSION;

    toneout_config_t next = {
        .tone_a = (uint16_t)(data[1] |
                  ((uint16_t)data[2] << 8)),
        .tone_b = (uint16_t)(data[3] |
                  ((uint16_t)data[4] << 8)),
        .rearm_seconds = modern ?
            (uint8_t)(data[5] & 0x7Fu) : data[5],
        .monitor = modern &&
            (data[5] & TONEOUT_MONITOR_FLAG) != 0
    };

    if (!toneout_config_valid(&next))
        return false;

    *cfg = next;
    return true;
}
