// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The DX25 Project
#ifndef DX25_TONEOUT_CODEPLUG_H
#define DX25_TONEOUT_CODEPLUG_H

#include "codeplug/codeplug.h"
#include "toneout_config.h"

bool toneout_codeplug_read(
    uint16_t number,
    const channel_t *ch,
    toneout_config_t *cfg);

bool toneout_codeplug_save(
    uint16_t number,
    const channel_t *ch,
    const toneout_config_t *cfg);

#endif
