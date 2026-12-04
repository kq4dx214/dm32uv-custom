<!-- SPDX-License-Identifier: MIT -->

# DX25 - Supported Radio

DX25 is a dedicated firmware project for the Baofeng DM-32UV,
derived from RadioFoundry.

Other radio models are outside the scope of this project.

## Summary table

The Port column is generated from the board registry.

| Radio (and rebadges) | MCU | DMR chip | RF | Display | Ext. memory | GPS | Update path | Port |
|---|---|---|---|---|---|---|---|---|
| Baofeng DM-32UV | HR_C7000 SoC, C-SKY CK803S core (unverified) | HR_C7000 (unverified) | FD6818 (unverified) | 240x320 color, ST7789 class | 16 MB data flash (unverified); program flash size ? | yes, ATGM336H | Baofeng bootloader over UART cable (unverified) | Supported ([dm32-bringup.md](../testing/dm32-bringup.md)) |

## Per-radio notes

### Baofeng DM-32UV

- TX 136–174 / 400–470 MHz. RX adds 400–480, AM air band 108–136 and FM broadcast 65–108 MHz. 10/4/1 W, 2.0" color
  screen, built-in GPS, USB-C charging (the socket is on the battery pack, no data). FCC ID 2AJGM-DM32UV
  ([baofengradio.com](https://www.baofengradio.com/products/dm-32uv)).
- The radio receives air band AM. Which chip demodulates it (the FD6818's AF output is the
  working guess) and the broadcast chip (an RDA5807M on the pin map) are open: [airband-and-broadcast.md](airband-and-broadcast.md).
- K1-style programming cable, with FTDI preferred (unverified).
- The HR_C7000 integrates a CK803S MCU, according to a vendor quote about a different radio (unverified).
- PCB revisions DM32_UV_V1.2 (2024-08) and V1.4 (2024-12). Factory firmware 048/049 (unverified)
  ([M7OCM/DM-32UV](https://github.com/M7OCM/DM-32UV)). Update mode is PTT + SK1 at power-on (unverified).
- Flash: [hardware-dm32.md](hardware-dm32.md) has a 1 MB XIP program flash and a 16 MB data flash. A forum snippet
  names a 25Q16 (2 MB) and a 25Q128 (16 MB) as the chips reported for it (unverified). **The program
  flash part and size are unconfirmed**.
- FD6818 RF, ST7789-class 240x320 panel and ATGM336H GPS are in [hardware-dm32.md](hardware-dm32.md). No public teardown ties them to the radio.
