# SPDX-License-Identifier: MIT
# DX25 D-STAR experimental frame generator

import struct


def callsign(value, width=8):
    value = value.upper().strip()
    if len(value) > width:
        raise ValueError("Callsign too long")
    if any(c not in "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 /"
           for c in value):
        raise ValueError("Invalid callsign character")
    return value.ljust(width).encode("ascii")


def crc16(data):
    crc = 0xFFFF
    for byte in data:
        crc ^= byte
        for _ in range(8):
            if crc & 1:
                crc = (crc >> 1) ^ 0x8408
            else:
                crc >>= 1
    return crc ^ 0xFFFF


def build_header(mycall, urcall, rpt1, rpt2, suffix):
    header = (
        bytes([0x40, 0x00, 0x00])
        + callsign(rpt2)
        + callsign(rpt1)
        + callsign(urcall)
        + callsign(mycall)
        + callsign(suffix, 4)
    )

    assert len(header) == 39
    return header + struct.pack("<H", crc16(header))


def convolutional_encode(header):
    if len(header) != 41:
        raise ValueError("Expected a 41-byte header")

    bits = [
        (byte >> i) & 1
        for byte in header
        for i in range(8)
    ]
    bits.extend([0, 0])

    encoded = []
    d1 = 0
    d2 = 0

    for bit in bits:
        g0 = bit ^ d2
        g1 = bit ^ d1 ^ d2
        encoded.extend([g1, g0])
        d2 = d1
        d1 = bit

    assert len(encoded) == 660
    return encoded


def interleave_header(encoded):
    if len(encoded) != 660:
        raise ValueError("Expected 660 encoded bits")

    positions = []

    for column in range(28):
        position = column + 4

        for row in range(24):
            if position < 664:
                positions.append(position)

            position += 28 if row < 12 else 27

    positions = positions[:660]

    assert len(positions) == 660
    assert len(set(positions)) == 660
    assert set(positions) == set(range(4, 664))

    result = [0] * 664

    for bit, position in zip(encoded, positions):
        result[position] = bit

    return result


def scramble_header(interleaved):
    if len(interleaved) != 664:
        raise ValueError("Expected 664 storage bits")

    sequence = [0] * 8
    sequence.extend([1, 1, 1, 0, 1, 1, 1])

    while len(sequence) < 664:
        sequence.append(sequence[-7] ^ sequence[-4])

    scrambled = [
        bit ^ mask
        for bit, mask in zip(interleaved, sequence)
    ]

    assert len(scrambled) == 664
    return scrambled


def pack_bytes(bits):
    if len(bits) % 8:
        raise ValueError("Expected byte-aligned bits")

    return bytes(
        sum(bits[i + j] << j for j in range(8))
        for i in range(0, len(bits), 8)
    )


def build_transmission(header, frames=21):
    if frames < 1:
        raise ValueError("Expected at least one voice frame")

    encoded = convolutional_encode(header)
    interleaved = interleave_header(encoded)
    scrambled = scramble_header(interleaved)

    packed_header = pack_bytes(scrambled)
    assert len(packed_header) == 83

    preamble = bytes([0xAA]) * 60
    sync = bytes([0xEA, 0xA6])

    silence = bytes.fromhex(
        "9E 8D 32 88 26 1A 3F 61 E8"
    )

    data_sync = bytes.fromhex("55 2D 16")
    idle_data = bytes.fromhex("16 29 F5")

    voice = bytearray()

    for i in range(frames):
        voice.extend(silence)
        voice.extend(
            data_sync if i % 21 == 0 else idle_data
        )

    end = bytes.fromhex("55 55 55 55 C8 7A") * 3

    return (
        preamble
        + sync
        + packed_header
        + bytes(voice)
        + end
    )


def pack_modem_symbols(data, invert=False):
    symbols = []

    for byte in data:
        for i in range(8):
            bit = ((byte >> i) & 1) ^ int(invert)
            symbols.append(3 if bit else 1)

    packed = bytearray()

    for i in range(0, len(symbols), 4):
        value = 0

        for j, symbol in enumerate(symbols[i:i + 4]):
            value |= symbol << (6 - 2 * j)

        packed.append(value)

    return bytes(packed), len(symbols)


def main():
    assert crc16(b"123456789") == 0x906E

    header = build_header(
        mycall="KQ4DX",
        urcall="CQCQCQ",
        rpt1="KQ4DX  C",
        rpt2="KQ4DX  G",
        suffix="DX25",
    )

    assert len(header) == 41
    encoded = convolutional_encode(header)
    interleaved = interleave_header(encoded)
    scrambled = scramble_header(interleaved)
    print('Scrambled header:', len(scrambled), 'storage bits')
    print('Interleaved header:', len(interleaved), 'bits')
    print('Encoded header:', len(encoded), 'bits')

    print("DX25 D-STAR Header Generator")
    print("----------------------------")
    print("MYCALL :", header[27:35].decode())
    print("SUFFIX :", header[35:39].decode())
    print("URCALL :", header[19:27].decode())
    print("RPT1   :", header[11:19].decode())
    print("RPT2   :", header[3:11].decode())
    print("CRC    :", header[39:41].hex(" ").upper())
    print("Length :", len(header), "bytes")
    print("Header :", header.hex(" ").upper())
    transmission = build_transmission(header)
    normal, nsyms = pack_modem_symbols(transmission)
    inverted, _ = pack_modem_symbols(transmission, invert=True)
    print('Modem symbols:', nsyms)
    print('Normal packed bytes:', len(normal))
    print('Inverted packed bytes:', len(inverted))
    print('Transmission bytes:', len(transmission))
    print('Transmission bits:', len(transmission) * 8)
    print('Duration (ms):', len(transmission) * 8 / 4.8)
    print("CRC self-test: PASS")
    print("Offline test only - no RF transmission")


if __name__ == "__main__":
    main()
