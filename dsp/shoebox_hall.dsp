// Stoneridge Vibreit Engine 0: Concert Shoebox Hall
// True-Stereo 16-Channel Colorless Paraunitary Scattering FDN + Asymmetric Input Diffusion
// + Balcony Scatter Cross-Coupling + Overdub Freeze (Clean-Room Public Domain Acoustics)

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

process(inL, inR) = (inject : (busSum16 ~ fbChain)) <: (extractL, extractR)
with {
    sizeNormRaw = clamp(0.25, 2.0, r_size * 0.01);
    sizeScale   = smoothP(sizeNormRaw);
    diffRaw     = clamp(0.0, 1.0, r_diffusion * 0.01);
    diffNorm    = smoothP(diffRaw);
    charNorm    = clamp(0.0, 1.0, smoothP(r_character) * 0.01);
    modExcur    = clamp(0.0, 1.0, smoothP(r_modDepth) * 0.01) * ms2samps(0.75);
    freezeSm    = clamp(0.0, 1.0, smoothP(r_freeze));
    overdubSm   = clamp(0.0, 1.0, smoothP(r_overdub));
    inGate      = clamp(0.0, 1.0, (1.0 - freezeSm) + freezeSm * overdubSm * 0.35);
    loopFreeze  = freezeSm * (1.0 - 0.025 * overdubSm);

    apGain = 0.25 + 0.42 * diffNorm;
    diffL = inL * inGate
        : apMod(2048, ms2samps(3.13 * sizeScale), apGain)
        : apMod(4096, ms2samps(5.71 * sizeScale), apGain * 0.92)
        : apMod(4096, ms2samps(9.29 * sizeScale), apGain * 0.85);
    diffR = inR * inGate
        : apMod(2048, ms2samps(3.67 * sizeScale), apGain)
        : apMod(4096, ms2samps(6.43 * sizeScale), apGain * 0.92)
        : apMod(4096, ms2samps(10.13 * sizeScale), apGain * 0.85);

    balcL = diffL + charNorm * 0.28 * (diffR : fdelay1Fast(8192, ms2samps(17.3 * sizeScale)) : onePoleLp(2600.0));
    balcR = diffR + charNorm * 0.28 * (diffL : fdelay1Fast(8192, ms2samps(20.9 * sizeScale)) : onePoleLp(2600.0));

    gEven = (0.36, 0.09, -0.35, -0.10, 0.34, 0.11, -0.33, -0.08, 0.35, 0.10, -0.34, -0.09, 0.33, 0.08, -0.32, -0.11);
    gOdd  = (0.09, 0.36, -0.10, -0.35, 0.11, 0.34, -0.08, -0.33, 0.10, 0.35, -0.09, -0.34, 0.08, 0.33, -0.11, -0.32);

    inject = (balcL <: par(i, 16, *(ba.take(i + 1, gEven)))),
             (balcR <: par(i, 16, *(ba.take(i + 1, gOdd))))
        : ro.interleave(16, 2) : par(i, 16, +);

    baseMs16 = (31.1, 35.3, 39.7, 44.3, 49.1, 54.7, 60.1, 65.9,
                71.9, 78.7, 85.3, 91.9, 98.3, 105.1, 112.3, 119.3);
    maxD16   = (16384, 16384, 16384, 32768, 32768, 32768, 32768, 32768,
                32768, 32768, 65536, 65536, 65536, 65536, 65536, 65536);
    dSecNom(i) = ba.take(i + 1, baseMs16) * 0.001 * sizeNormRaw;
    dSamps(i)  = ba.take(i + 1, baseMs16) * 0.001 * sizeScale * ma.SR + modExcur * quadModLfo(r_modRate, i);

    busSum16 = ro.interleave(16, 2) : par(i, 16, +);

    fbChain = par(i, 16,
        fdelay1Fast(ba.take(i + 1, maxD16), dSamps(i))
        : fiveBandJotDamp(dSecNom(i), r_decay, r_dampSub, r_dampLmid, r_dampHmid, r_dampAir, loopFreeze)
    ) : paraunitaryScatter16(0.45 + 0.55 * diffRaw);

    extractL = (
        *( 0.35), *(0.0), *(-0.35), *(0.0), *( 0.35), *(0.0), *(-0.35), *(0.0),
        *( 0.35), *(0.0), *(-0.35), *(0.0), *( 0.35), *(0.0), *(-0.35), *(0.0)
    ) :> *(0.72);
    extractR = (
        *(0.0), *( 0.35), *(0.0), *(-0.35), *(0.0), *( 0.35), *(0.0), *(-0.35),
        *(0.0), *( 0.35), *(0.0), *(-0.35), *(0.0), *( 0.35), *(0.0), *(-0.35)
    ) :> *(0.72);
};
