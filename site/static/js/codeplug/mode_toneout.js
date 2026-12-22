// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The DX25 Project

import { u16, put16 } from "./modebytes.js";

export const TONE_OUT_KIND = 6;

export function validToneout(p) {
    return !!p &&
        Number.isInteger(p.toneA) &&
        Number.isInteger(p.toneB) &&
        Number.isInteger(p.rearm) &&
        (p.monitor === undefined || typeof p.monitor === "boolean") &&
        p.toneA >= 2500 && p.toneA <= 30000 &&
        p.toneB >= 2500 && p.toneB <= 30000 &&
        p.toneA !== p.toneB &&
        p.rearm >= 1 && p.rearm <= 120;
}

export const toneoutKind = {
    id: TONE_OUT_KIND,
    feature: "TONE_OUT",
    contacts: false,
    ownFreqs: true,
    defaultTx: false,
    recordFields: [],
    flags: {},

    newParams: () => ({
        toneA: 6000,
        toneB: 9000,
        rearm: 10,
        monitor: false
    }),

    decode(v) {
        if (!v || v.length !== 6 || (v[0] !== 1 && v[0] !== 2))
            return null;

        const p = {
            toneA: u16(v, 1),
            toneB: u16(v, 3),
            rearm: v[0] === 2 ? v[5] & 0x7f : v[5],
            monitor: v[0] === 2 && (v[5] & 0x80) !== 0
        };

        return validToneout(p) ? p : null;
    },

    encode(p) {
        if (!validToneout(p))
            throw new Error("Invalid Tone-Out configuration");

        const v = new Uint8Array(6);
        v[0] = p.monitor ? 2 : 1;
        put16(v, 1, p.toneA);
        put16(v, 3, p.toneB);
        v[5] = p.rearm | (p.monitor ? 0x80 : 0);
        return v;
    },

    fields: () => [],
};
