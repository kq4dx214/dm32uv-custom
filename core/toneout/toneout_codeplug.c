// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The DX25 Project
#include "toneout_codeplug.h"
#include "codeplug/codeplug_tag.h"
#include "storage/storage.h"

bool toneout_codeplug_read(
    uint16_t number,
    const channel_t *ch,
    toneout_config_t *cfg)
{
    if (!ch || !cfg ||
        ch->kind != CODEPLUG_KIND_TONE_OUT ||
        ch->system != CODEPLUG_SYSTEM_NONE ||
        ch->mode != RADIO_MODE_DMR ||
        !ch->rx_only)
        return false;

    codeplug_tag_t tag;

    if (!codeplug_tag_read(number, &tag) ||
        tag.kind != CODEPLUG_KIND_TONE_OUT ||
        tag.system != CODEPLUG_SYSTEM_NONE ||
        tag.flags != 0)
        return false;

    uint8_t buf[CODEPLUG_TAG_HEAD_MAX +
                TONEOUT_CONFIG_BYTES];

    int n = codeplug_tag_params(
        number, ch, buf, TONEOUT_CONFIG_BYTES);

    if (n != TONEOUT_CONFIG_BYTES)
        return false;

    return toneout_config_decode(
        cfg, buf, TONEOUT_CONFIG_BYTES);
}

bool toneout_codeplug_save(
    uint16_t number,
    const channel_t *ch,
    const toneout_config_t *cfg)
{
    uint8_t blk[TONEOUT_CONFIG_BYTES];

    if (!ch || !toneout_config_encode(cfg, blk))
        return false;

    channel_t c = *ch;

    c.kind = CODEPLUG_KIND_TONE_OUT;
    c.system = CODEPLUG_SYSTEM_NONE;
    c.mode = RADIO_MODE_DMR;
    c.rx_only = true;
    c.tx_hz = c.rx_hz;

    codeplug_tag_t t = {
        .kind = CODEPLUG_KIND_TONE_OUT,
        .system = CODEPLUG_SYSTEM_NONE,
        .flags = 0
    };

    storage_lock();

    bool ok = codeplug_set_channel(number, &c) &&
              codeplug_tag_write(
                  number, c.name, &t,
                  blk, sizeof blk);

    storage_unlock();

    return ok;
}
