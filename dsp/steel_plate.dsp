// Stoneridge Vibreit Engine 2: Cold-Rolled Steel Plate (HF Dispersive Flexural Tank)
// Paired in SteelPlateEngine.cpp with AVX2 48-mode KirchhoffSteelModal (LF <820 Hz) + Overdub Freeze.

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

process(inL, inR) = (inject8 : (busSum8 ~ fbTank)) <: (extractL, extractR)
with {
    sizeNormRaw   = clamp(0.25, 2.0, r_size * 0.01);
    sizeScale     = smoothP(sizeNormRaw);
    diffRaw       = clamp(0.0, 1.0, r_diffusion * 0.01);
    diffNorm      = smoothP(diffRaw);
    damperNormRaw = clamp(0.0, 1.0, r_character * 0.01);
    modExcur      = clamp(0.0, 1.0, smoothP(r_modDepth) * 0.01) * ms2samps(0.55);
    freezeSm      = clamp(0.0, 1.0, smoothP(r_freeze));
    overdubSm     = clamp(0.0, 1.0, smoothP(r_overdub));
    inGate        = clamp(0.0, 1.0, (1.0 - freezeSm) + freezeSm * overdubSm * 0.35);
    loopFreeze    = freezeSm * (1.0 - 0.025 * overdubSm);

    flexFreqsL = (142.0, 185.0, 240.0, 310.0, 405.0, 525.0, 680.0, 880.0,
                  1140.0, 1480.0, 1920.0, 2490.0, 3230.0, 4190.0, 5020.0, 5760.0);
    flexFreqsR = (155.0, 202.0, 262.0, 338.0, 440.0, 570.0, 740.0, 955.0,
                  1235.0, 1600.0, 2080.0, 2690.0, 3490.0, 4510.0, 5240.0, 5940.0);
    flexRadius = 0.52 + 0.24 * diffRaw;

    dispL = inL * inGate : seq(k, 16, ap2Flexural(ba.take(k + 1, flexFreqsL), flexRadius));
    dispR = inR * inGate : seq(k, 16, ap2Flexural(ba.take(k + 1, flexFreqsR), flexRadius));

    apGain = 0.35 + 0.38 * diffNorm;
    preL = dispL
        : apMod(2048, ms2samps(1.83 * sizeScale), apGain)
        : apMod(2048, ms2samps(4.11 * sizeScale), apGain * 0.88);
    preR = dispR
        : apMod(2048, ms2samps(2.19 * sizeScale), apGain)
        : apMod(2048, ms2samps(4.63 * sizeScale), apGain * 0.88);

    gL8 = (0.45, 0.14, -0.43, -0.12, 0.42, 0.15, -0.40, -0.13);
    gR8 = (0.14, 0.45, -0.12, -0.43, 0.15, 0.42, -0.13, -0.40);
    inject8 = (preL <: par(i, 8, *(ba.take(i + 1, gL8)))),
              (preR <: par(i, 8, *(ba.take(i + 1, gR8))))
        : ro.interleave(8, 2) : par(i, 8, +);

    plateMs8   = (19.3, 22.7, 26.3, 29.9, 34.7, 38.9, 43.1, 47.9);
    innerApMs8 = (4.7, 5.9, 7.1, 8.3, 9.7, 11.3, 12.7, 14.3);
    maxDP8     = (8192, 16384, 16384, 16384, 16384, 16384, 32768, 32768);
    maxInAp8   = (2048, 4096, 4096, 4096, 4096, 8192, 8192, 8192);
    innerApG   = 0.38 + 0.28 * diffNorm;

    dSecNom(i) = ba.take(i + 1, plateMs8) * 0.001 * sizeNormRaw;
    dSamps(i)  = ba.take(i + 1, plateMs8) * 0.001 * sizeScale * ma.SR + modExcur * quadModLfo(r_modRate, i);

    effDecay  = r_decay * (1.16 - 0.36 * damperNormRaw);
    effAirHz  = r_dampAir * (1.15 - 0.40 * damperNormRaw);
    effHmidR  = r_dampHmid * (1.08 - 0.24 * damperNormRaw);

    busSum8 = ro.interleave(8, 2) : par(i, 8, +);

    fbTank = par(i, 8,
        apMod(ba.take(i + 1, maxInAp8), ms2samps(ba.take(i + 1, innerApMs8) * sizeScale), innerApG)
        : fdelay1Fast(ba.take(i + 1, maxDP8), dSamps(i))
        : fiveBandJotDamp(dSecNom(i), effDecay, r_dampSub, r_dampLmid, effHmidR, effAirHz, loopFreeze)
    ) : paraunitaryScatter8(0.55 + 0.45 * diffRaw);

    extractL = (*( 0.44), *(0.0), *(-0.42), *(0.0), *( 0.40), *(0.0), *(-0.38), *(0.0)) :> *(0.78);
    extractR = (*(0.0), *( 0.44), *(0.0), *(-0.42), *(0.0), *( 0.40), *(0.0), *(-0.38)) :> *(0.78);
};
