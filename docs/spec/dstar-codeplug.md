<!-- SPDX-License-Identifier: MIT -->

# DX25 D-STAR Codeplug

Experimental native D-STAR conventional digital voice.

## Registry

- Channel kind: 6
- Radio mode: 4
- Feature: CONFIG_DSTAR
- System type: none required

## Channel parameter block

| Offset | Size | Field |
|---|---|---|
| 0 | 8 | URCALL |
| 8 | 8 | RPT1 |
| 16 | 8 | RPT2 |

## Radio-wide record

Key: 0x0A06

| Offset | Size | Field |
|---|---|---|
| 0 | 8 | MYCALL |
| 8 | 4 | Callsign suffix |

## Encoding

Callsign fields use uppercase ASCII and space padding.
Zeroed or missing identity fields inhibit transmission.
New channels default to receive only.

## Compatibility

Existing channel kind IDs remain unchanged.
The base record is a receive-only DMR stand-in.
Unsupported D-STAR channels remain parked.

## Experimental scope

Initial implementation supports conventional DV
header and silent voice frame transmission.

Live microphone encoding, reception, reflector
routing and slow data support follow hardware testing.
