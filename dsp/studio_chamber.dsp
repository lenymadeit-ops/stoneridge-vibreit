// Stoneridge Vibreit Engine 1: Asymmetric Studio Live Chamber
// Coupled Dual-Volume Colorless Paraunitary Scattering FDN + Overdub Freeze

import("bio_common.lib");

r_size      = hslider("size",      100.0,   25.0,  200.0, 0.1);
r_decay     = hslider("decay",       2.2,   0.15,   25.0, 0.01);
r_diffusion = hslider("diffusion",  80.0,    0.0,  100.0, 0.1);
r_dampSub   = hslider("damp_sub",   1.10,   0.30,    2.0, 0.01);
r_dampLmid  = hslider("damp_lmid",  1.05,   0.40,    1.8, 0.01);
r_dampHmid  = hslider("damp_hmid",  0.85,   0.30,    1.5, 0.01);
r_dampAir   = hslider("damp_air", 7500.0, 1200.0,18000.0, 1.0);
r_modDepth  = hslider("mod_depth",  18.0,    0.0,  100.0, 0.1);
r_modRate   = hslider("mod_rate",   0.40,   0.05,    4.0, 0.01);
r_character = hslider("character",  45.0,    0.0,  100.0, 0.1);
r_freeze    = hslider("freeze",      0.0,    0.0,    1.0, 1.0);
r_overdub   = hslider("overdub",     0.0,    0.0,    1.0, 0.01);

process(inL, inR) = (inject16 : (busSum16 ~ fbCoupled)) <: (extractL, extractR)
with {
    sizeNormRaw = clamp(0.25, 2.0, r_size * 0.01);
    sizeScale   = smoothP(sizeNormRaw);
    diffRaw     = clamp(0.0, 1.0, r_diffusion * 0.01);
    diffNorm    = smoothP(diffRaw);
    charNormRaw = clamp(0.0, 1.0, r_character * 0.01);
    charNorm    = smoothP(charNormRaw);
    modExcur    = clamp(0.0, 1.0, smoothP(r_modDepth) * 0.01) * ms2samps(0.45);
    freezeSm    = clamp(0.0, 1.0, smoothP(r_freeze));
    overdubSm   = clamp(0.0, 1.0, smoothP(r_overdub));
    inGate      = clamp(0.0, 1.0, (1.0 - freezeSm) + freezeSm * overdubSm * 0.35);
    loopFreeze  = freezeSm * (1.0 - 0.025 * overdubSm);

    apGain = 0.28 + 0.44 * diffNorm;
    diffL = inL * inGate
        : apMod(2048, ms2samps(2.11 * sizeScale), apGain)
        : apMod(2048, ms2samps(4.19 * sizeScale), apGain * 0.90);
    diffR = inR * inGate
        : apMod(2048, ms2samps(2.57 * sizeScale), apGain)
        : apMod(2048, ms2samps(4.79 * sizeScale), apGain * 0.90);

    alcoveFeed = 0.06 + 0.24 * charNorm;
    gL16 = (0.38, 0.10, -0.36, -0.09, 0.35, 0.11, -0.34, -0.08,
            alcoveFeed, 0.0, -alcoveFeed, 0.0, alcoveFeed, 0.0, -alcoveFeed, 0.0);
    gR16 = (0.10, 0.38, -0.09, -0.36, 0.11, 0.35, -0.08, -0.34,
            0.0, alcoveFeed, 0.0, -alcoveFeed, 0.0, alcoveFeed, 0.0, -alcoveFeed);

    inject16 = (diffL <: par(i, 16, *(ba.take(i + 1, gL16)))),
               (diffR <: par(i, 16, *(ba.take(i + 1, gR16))))
        : ro.interleave(16, 2) : par(i, 16, +);

    mainMs8   = (14.9, 17.3, 20.1, 23.3, 26.9, 30.7, 34.9, 39.7);
    alcoveMs8 = (31.3, 36.7, 42.1, 47.9, 54.1, 61.3, 68.3, 76.1);
    maxDA8    = (8192, 8192, 8192, 16384, 16384, 16384, 16384, 16384);
    maxDB8    = (16384, 16384, 32768, 32768, 32768, 32768, 32768, 32768);

    dSecNomA(i) = ba.take(i + 1, mainMs8)   * 0.001 * sizeNormRaw;
    dSecNomB(i) = ba.take(i + 1, alcoveMs8) * 0.001 * sizeNormRaw;

    dSampsA(i) = ba.take(i + 1, mainMs8) * 0.001 * sizeScale * ma.SR + modExcur * quadModLfo(r_modRate, i);
    dSampsB(i) = ba.take(i + 1, alcoveMs8) * 0.001 * sizeScale * ma.SR + modExcur * quadModLfo(r_modRate, i + 8);

    decayA = r_decay * (0.72 + 0.18 * charNormRaw);
    decayB = r_decay * (1.0 + 0.35 * (1.0 - 0.4 * charNormRaw));

    chainA = par(i, 8,
        fdelay1Fast(ba.take(i + 1, maxDA8), dSampsA(i))
        : fiveBandJotDamp(dSecNomA(i), decayA, r_dampSub, r_dampLmid, r_dampHmid, r_dampAir, loopFreeze)
    ) : paraunitaryScatter8(0.4 + 0.6 * diffRaw);

    chainB = par(i, 8,
        fdelay1Fast(ba.take(i + 1, maxDB8), dSampsB(i))
        : fiveBandJotDamp(dSecNomB(i), decayB, r_dampSub * 1.12, r_dampLmid * 1.08, r_dampHmid * 0.88, r_dampAir * 0.85, loopFreeze)
    ) : paraunitaryScatter8(0.4 + 0.6 * diffRaw);

    apertureTheta = 0.05 + 0.72 * charNormRaw;
    coupleAB = ro.interleave(8, 2) : par(i, 8, givens2(apertureTheta)) : ro.interleave(2, 8);

    busSum16 = ro.interleave(16, 2) : par(i, 16, +);
    fbCoupled = (chainA, chainB) : coupleAB;

    alcoveTap = 0.30 + 0.55 * charNorm;
    extractL = (
        *( 0.34), *(0.0), *(-0.34), *(0.0), *( 0.34), *(0.0), *(-0.34), *(0.0),
        *( alcoveTap * 0.30), *(0.0), *(-alcoveTap * 0.30), *(0.0), *( alcoveTap * 0.30), *(0.0), *(-alcoveTap * 0.30), *(0.0)
    ) :> *(0.72);
    extractR = (
        *(0.0), *( 0.34), *(0.0), *(-0.34), *(0.0), *( 0.34), *(0.0), *(-0.34),
        *(0.0), *( alcoveTap * 0.30), *(0.0), *(-alcoveTap * 0.30), *(0.0), *( alcoveTap * 0.30), *(0.0), *(-alcoveTap * 0.30)
    ) :> *(0.72);
};
