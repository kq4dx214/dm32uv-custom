/* SPDX-License-Identifier: MIT */
/* DX25 experimental D-STAR frame encoder */

#ifndef DX25_DSTAR_FRAME_H
#define DX25_DSTAR_FRAME_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define DSTAR_HEADER_BYTES 41
#define DSTAR_ENCODED_BYTES 83
#define DSTAR_VOICE_BYTES 9
#define DSTAR_DV_BYTES 12
#define DSTAR_PREAMBLE_BYTES 60

typedef struct {
    char mycall[8];
    char suffix[4];
    char urcall[8];
    char rpt1[8];
    char rpt2[8];
} dstar_calls_t;

uint16_t dstar_crc16(const uint8_t *data, size_t len);

bool dstar_build_header(
    const dstar_calls_t *calls,
    uint8_t out[DSTAR_HEADER_BYTES]);

void dstar_encode_header(
    const uint8_t header[DSTAR_HEADER_BYTES],
    uint8_t out[DSTAR_ENCODED_BYTES]);

void dstar_silent_frame(
    uint8_t index,
    uint8_t out[DSTAR_DV_BYTES]);

void dstar_pack_symbols(
    const uint8_t *data,
    size_t len,
    bool invert,
    uint8_t *out);

#endif
