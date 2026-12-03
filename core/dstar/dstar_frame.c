/* SPDX-License-Identifier: MIT */
/* DX25 experimental D-STAR frame encoder */

#include "dstar_frame.h"
#include <string.h>

static bool valid_call(const char *s, size_t n, bool required)
{
    bool present = false;

    for (size_t i = 0; i < n; i++) {
        char c = s[i];

        if (!((c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') ||
              c == ' ' || c == '/'))
            return false;

        if (c != ' ')
            present = true;
    }

    return !required || present;
}

uint16_t dstar_crc16(const uint8_t *data, size_t len)
{
    uint16_t crc = 0xFFFF;

    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];

        for (unsigned j = 0; j < 8; j++)
            crc = (crc & 1)
                ? (crc >> 1) ^ 0x8408
                : crc >> 1;
    }

    return crc ^ 0xFFFF;
}

bool dstar_build_header(
    const dstar_calls_t *calls,
    uint8_t out[DSTAR_HEADER_BYTES])
{
    if (!calls || !out)
        return false;

    if (!valid_call(calls->mycall, 8, true) ||
        !valid_call(calls->urcall, 8, true) ||
        !valid_call(calls->rpt1, 8, true) ||
        !valid_call(calls->rpt2, 8, true) ||
        !valid_call(calls->suffix, 4, false))
        return false;

    memset(out, 0, DSTAR_HEADER_BYTES);

    out[0] = 0x40;

    memcpy(out + 3, calls->rpt2, 8);
    memcpy(out + 11, calls->rpt1, 8);
    memcpy(out + 19, calls->urcall, 8);
    memcpy(out + 27, calls->mycall, 8);
    memcpy(out + 35, calls->suffix, 4);

    uint16_t crc = dstar_crc16(out, 39);

    out[39] = (uint8_t)crc;
    out[40] = (uint8_t)(crc >> 8);

    return true;
}

static unsigned get_bit(const uint8_t *data, unsigned i)
{
    return (data[i / 8] >> (i % 8)) & 1u;
}

static void set_bit(uint8_t *data, unsigned i, unsigned bit)
{
    if (bit)
        data[i / 8] |= (uint8_t)(1u << (i % 8));
}

void dstar_encode_header(
    const uint8_t header[DSTAR_HEADER_BYTES],
    uint8_t out[DSTAR_ENCODED_BYTES])
{
    uint8_t encoded[83] = {0};
    unsigned d1 = 0, d2 = 0;

    memset(out, 0, DSTAR_ENCODED_BYTES);

    for (unsigned i = 0; i < 330; i++) {
        unsigned bit = i < 328 ? get_bit(header, i) : 0;

        set_bit(encoded, i * 2, bit ^ d1 ^ d2);
        set_bit(encoded, i * 2 + 1, bit ^ d2);

        d2 = d1;
        d1 = bit;
    }

    unsigned src = 0;

    for (unsigned col = 0; col < 28; col++) {
        unsigned pos = col + 4;

        for (unsigned row = 0; row < 24; row++) {
            if (pos < 664 && src < 660)
                set_bit(out, pos, get_bit(encoded, src++));

            pos += row < 12 ? 28 : 27;
        }
    }

    uint8_t seq[7] = {1, 1, 1, 0, 1, 1, 1};

    for (unsigned i = 8; i < 664; i++) {
        unsigned j = i - 8;
        unsigned bit;

        if (j < 7) {
            bit = seq[j];
        } else {
            bit = seq[j % 7] ^ seq[(j + 3) % 7];
            seq[j % 7] = (uint8_t)bit;
        }

        if (bit)
            out[i / 8] ^= (uint8_t)(1u << (i % 8));
    }
}

void dstar_silent_frame(
    uint8_t index,
    uint8_t out[DSTAR_DV_BYTES])
{
    static const uint8_t silence[9] = {
        0x9E, 0x8D, 0x32, 0x88, 0x26,
        0x1A, 0x3F, 0x61, 0xE8
    };

    static const uint8_t sync[3] = {
        0x55, 0x2D, 0x16
    };

    static const uint8_t idle[3] = {
        0x16, 0x29, 0xF5
    };

    memcpy(out, silence, 9);
    memcpy(out + 9, index % 21 == 0 ? sync : idle, 3);
}

void dstar_pack_symbols(
    const uint8_t *data,
    size_t len,
    bool invert,
    uint8_t *out)
{
    for (size_t i = 0; i < len; i++) {
        for (unsigned half = 0; half < 2; half++) {
            uint8_t packed = 0;

            for (unsigned j = 0; j < 4; j++) {
                unsigned bit =
                    (data[i] >> (half * 4 + j)) & 1u;

                bit ^= invert ? 1u : 0u;

                packed |= (uint8_t)(
                    (bit ? 3u : 1u) << (6 - 2 * j));
            }

            out[i * 2 + half] = packed;
        }
    }
}
