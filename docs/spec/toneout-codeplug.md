# DX25 Tone-Out channel configuration

Tone-Out is an analog FM two-tone sequential paging feature.

Channel kind: 6 (TONE_OUT).
System: none (0xFF).
Base record: DMR receive-only compatibility placeholder.
Tag flags: zero. BASE_OWN and transmit permission are not used.

The channel's receive frequency, name and bandwidth
are stored in its normal channel record.

## Parameter block, version 1

| Offset | Bytes | Field |
|---|---|---|
| 0 | 1 | Version, 1 |
| 1 | 2 | Tone A, tenths of Hz, little endian |
| 3 | 2 | Tone B, tenths of Hz, little endian |
| 5 | 1 | Automatic rearm seconds |

Tone range: 250.0 to 3000.0 Hz.
Automatic rearm: 1 to 120 seconds.
Default rearm: 10 seconds.

## Parameter block, version 2

Version 2 retains the same six-byte parameter block.

Offsets 1 through 4 retain the original tone frequencies.
Byte 5 uses bits 0 through 6 for automatic rearm seconds.
Bit 7 selects Monitor mode when set.

Version 1 records always select Standby mode.
Standby configurations continue to be written as version 1.
Monitor configurations are written as version 2.

## Tone-Out operating modes

- Standby: ordinary receive audio remains muted until
  the programmed sequential tone pair is detected.
- Monitor: ordinary FM reception remains audible while
  the decoder listens for the programmed tone pair.

Both modes use the existing pager alert and automatic rearm.
Both modes remain receive-only.

Older firmware may reject version 2 configurations.

Invalid or unsupported configurations must remain muted.
Paging channels must not transmit.

Older firmware that does not understand the tag may
treat the base record as an ordinary receive-only DMR
channel. Paging behavior is not guaranteed after downgrade.

This experimental feature is not a replacement for
approved emergency paging equipment.


## Runtime behavior

DX25 interprets a valid Tone-Out channel as analog FM.
The DMR placeholder is a storage compatibility measure,
not the actual paging receive mode.

Transmit permission must never be granted to a Tone-Out
channel, including when a malformed tag requests it.

Interrupted writes may leave a receive-only placeholder
or an incomplete configuration. Paging availability is
not guaranteed until the configuration is verified.