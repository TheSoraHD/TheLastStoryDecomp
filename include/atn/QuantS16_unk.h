#ifndef ATN_QUANTS16_UNK_H
#define ATN_QUANTS16_UNK_H

// inferred: s16 loads through the quantization registers, as the SDK fast casts (OSs16tof32 of
// revolution/os/OSFastCast.h): GQR5 = s16 without scale (set by OSInitFastCast), GQR6 = s16 with a
// number of fraction bits set by the caller. asm approved 2026-12-11 for atn/LH_Binary and
// atn/LayerOcclusionCPU (examples 0x8047206C, 0x80472078, 0x800B4948). On the PC port these are
// plain conversions (see the port's copy).

// inferred: GQR6 = s16 load/store with `frac` fraction bits
static inline void SetGQR6S16_unk(unsigned int frac) {
    register unsigned int gqr = (frac << 8) | 7;
    gqr = gqr | (gqr << 16);
    asm { mtspr 0x396, gqr }
}

// inferred: *p as a float through GQR5 (s16, no scale)
static inline float LoadS16Q5_unk(register const short* p) {
    register float f;
    asm { psq_l f, 0(p), 1, 5 }
    return f;
}

// inferred: *p as a float through GQR6 (s16 with the fraction bits of SetGQR6S16_unk)
static inline float LoadS16Q6_unk(register const short* p) {
    register float f;
    asm { psq_l f, 0(p), 1, 6 }
    return f;
}

#endif
