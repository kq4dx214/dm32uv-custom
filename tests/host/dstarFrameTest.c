/* SPDX-License-Identifier: MIT */
/* DX25 D-STAR native frame encoder tests */

#include "../../core/dstar/dstar_frame.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(x) do { \
    if (!(x)) { \
        fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #x); \
        return EXIT_FAILURE; \
    } \
} while (0)

static const uint8_t expected_header[41] = {
    0x40, 0x00, 0x00, 0x4B, 0x51, 0x34, 0x44, 0x58,
    0x20, 0x20, 0x47, 0x4B, 0x51, 0x34, 0x44, 0x58,
    0x20, 0x20, 0x43, 0x43, 0x51, 0x43, 0x51, 0x43,
    0x51, 0x20, 0x20, 0x4B, 0x51, 0x34, 0x44, 0x58,
    0x20, 0x20, 0x20, 0x44, 0x58, 0x32, 0x35, 0xE4,
    0x39
};

static const uint8_t expected_encoded[83] = {
    0xC0, 0xBF, 0xFD, 0x39, 0xE8, 0xD2, 0xFB, 0x8D,
    0x23, 0xCA, 0x56, 0x66, 0xAF, 0x03, 0xDA, 0x68,
    0xB5, 0x32, 0x0E, 0x77, 0x37, 0x2D, 0x80, 0x2C,
    0xA2, 0x39, 0x31, 0x23, 0x31, 0x41, 0x3C, 0x9B,
    0xFB, 0x38, 0x74, 0x45, 0x85, 0x83, 0xD1, 0x05,
    0x28, 0xD8, 0x62, 0x75, 0xBA, 0xA4, 0x38, 0x85,
    0xAF, 0xE8, 0x7B, 0xF6, 0xD7, 0xE0, 0xCA, 0x68,
    0x87, 0xE9, 0xCA, 0x25, 0x84, 0x9D, 0x37, 0xD7,
    0xEA, 0x06, 0x43, 0x71, 0x30, 0x3A, 0xD3, 0x5C,
    0x71, 0x21, 0x44, 0x12, 0xBC, 0x64, 0xF7, 0x61,
    0xB7, 0xE4, 0xAE
};

int main(void)
{
    dstar_calls_t calls = {
        .mycall = "KQ4DX   ",
        .suffix = "DX25",
        .urcall = "CQCQCQ  ",
        .rpt1 = "KQ4DX  C",
        .rpt2 = "KQ4DX  G"
    };

    uint8_t header[DSTAR_HEADER_BYTES];
    uint8_t encoded[DSTAR_ENCODED_BYTES];
    uint8_t frame[DSTAR_DV_BYTES];

    CHECK(dstar_crc16(
        (const uint8_t *)"123456789", 9) == 0x906E);

    puts("PASS: CRC16");

    CHECK(dstar_build_header(&calls, header));
    CHECK(memcmp(header, expected_header, 41) == 0);

    puts("PASS: 41-byte radio header");

    dstar_encode_header(header, encoded);

    CHECK(memcmp(encoded, expected_encoded, 83) == 0);

    puts("PASS: 83-byte encoded header");

    static const uint8_t sync_frame[12] = {
        0x9E, 0x8D, 0x32, 0x88, 0x26, 0x1A,
        0x3F, 0x61, 0xE8, 0x55, 0x2D, 0x16
    };

    static const uint8_t idle_frame[12] = {
        0x9E, 0x8D, 0x32, 0x88, 0x26, 0x1A,
        0x3F, 0x61, 0xE8, 0x16, 0x29, 0xF5
    };

    dstar_silent_frame(0, frame);
    CHECK(memcmp(frame, sync_frame, 12) == 0);

    dstar_silent_frame(1, frame);
    CHECK(memcmp(frame, idle_frame, 12) == 0);

    dstar_silent_frame(21, frame);
    CHECK(memcmp(frame, sync_frame, 12) == 0);

    puts("PASS: silent DV frames");

    uint8_t data = 0xAA;
    uint8_t normal[2];
    uint8_t inverted[2];

    dstar_pack_symbols(&data, 1, false, normal);
    dstar_pack_symbols(&data, 1, true, inverted);

    CHECK(normal[0] == 0x77 && normal[1] == 0x77);
    CHECK(inverted[0] == 0xDD && inverted[1] == 0xDD);

    puts("PASS: modem symbol polarity");

    calls.mycall[0] = '@';
    CHECK(!dstar_build_header(&calls, header));

    memset(calls.mycall, ' ', 8);
    CHECK(!dstar_build_header(&calls, header));

    puts("PASS: invalid callsign rejection");

    puts("DX25 D-STAR frame tests: ALL PASS");

    return EXIT_SUCCESS;
}
