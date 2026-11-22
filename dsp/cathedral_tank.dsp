// Stoneridge Vibreit Engine 4: Cathedral / Vintage Modulated Tank + Overdub Freeze
// Features:
//  - 4-stage nested True-Stereo Gardner input diffuser
//  - Grand 16-ch Colorless Paraunitary Scattering FDN (47..156 ms)
//  - Deep multi-rate quadrature chorus modulation
//  - Vintage Air / Harmonic Shimmer feedback layer controlled smoothly by "character"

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

octaveAir(x) = tapA * winA + tapB * winB
with {
    grainMs = 44.0;
    grainS  = ms2samps(grainMs);
    phasor  = ((+ (1000.0 / grainMs / ma.SR) : wrap01) ~ _);
    phasorB = wrap01(phasor + 0.5);
    dA = (1.0 - phasor)  * grainS + 2.0;
    dB = (1.0 - phasorB) * grainS + 2.0;
    sinPi01(p) = t * (0.775 + 0.225 * t) with { t = 4.0 * p * (1.0 - p); };
    winA = sinPi01(phasor);
    winB = sinPi01(phasorB);
    tapA = x : fdelay1Fast(16384, dA);
    tapB = x : fdelay1Fast(16384, dB);
};

process(inL, inR) = (inject16 : (busSum16 ~ fbCathedral)) <: (extractL, extractR)
with {
    sizeNormRaw = clamp(0.25, 2.0, r_size * 0.01);
    sizeScale   = smoothP(sizeNormRaw);
    diffRaw     = clamp(0.0, 1.0, r_diffusion * 0.01);
    diffNorm    = smoothP(diffRaw);
    airNorm     = clamp(0.0, 1.0, smoothP(r_character) * 0.01);
    modExcur    = clamp(0.0, 1.0, smoothP(r_modDepth) * 0.01) * (1.0 + 0.75 * airNorm) * ms2samps(1.35);
    freezeSm    = clamp(0.0, 1.0, smoothP(r_freeze));
    overdubSm   = clamp(0.0, 1.0, smoothP(r_overdub));
    inGate      = clamp(0.0, 1.0, (1.0 - freezeSm) + freezeSm * overdubSm * 0.35);
    loopFreeze  = freezeSm * (1.0 - 0.025 * overdubSm);

    apG = 0.30 + 0.44 * diffNorm;
    diffL = inL * inGate
        : apMod(2048,  ms2samps(4.33 * sizeScale), apG)
        : apMod(4096,  ms2samps(7.87 * sizeScale), apG * 0.94)
        : apMod(8192,  ms2samps(13.61 * sizeScale), apG * 0.88)
        : apMod(16384, ms2samps(21.11 * sizeScale), apG * 0.82);
    diffR = inR * inGate
        : apMod(2048,  ms2samps(4.91 * sizeScale), apG)
        : apMod(4096,  ms2samps(8.63 * sizeScale), apG * 0.94)
        : apMod(8192,  ms2samps(14.87 * sizeScale), apG * 0.88)
        : apMod(16384, ms2samps(22.69 * sizeScale), apG * 0.82);

    shimAmt = max(0.0, (airNorm - 0.30) / 0.70) * 0.16;
    airL = diffL + shimAmt * (diffL : onePoleLp(5500.0) : octaveAir : onePoleLp(7800.0));
    airR = diffR + shimAmt * (diffR : onePoleLp(5500.0) : octaveAir : onePoleLp(7800.0));

    gEven = (0.35, 0.11, -0.34, -0.10, 0.33, 0.12, -0.32, -0.09, 0.34, 0.10, -0.33, -0.11, 0.32, 0.09, -0.31, -0.12);
    gOdd  = (0.11, 0.35, -0.10, -0.34, 0.12, 0.33, -0.09, -0.32, 0.10, 0.34, -0.11, -0.33, 0.09, 0.32, -0.12, -0.31);

    inject16 = (airL <: par(i, 16, *(ba.take(i + 1, gEven)))),
               (airR <: par(i, 16, *(ba.take(i + 1, gOdd))))
        : ro.interleave(16, 2) : par(i, 16, +);

    cathMs16 = (47.1, 52.3, 58.7, 64.1, 70.9, 77.3, 83.9, 90.7,
                97.7, 104.9, 112.9, 121.3, 129.7, 138.1, 147.1, 156.7);
    maxDC16  = (32768, 32768, 32768, 32768, 32768, 32768, 65536, 65536,
                65536, 65536, 65536, 65536, 65536, 65536, 65536, 65536);
    dSecNom(i) = ba.take(i + 1, cathMs16) * 0.001 * sizeNormRaw;
    dSamps(i)  = ba.take(i + 1, cathMs16) * 0.001 * sizeScale * ma.SR
                 + modExcur * quadModLfo(r_modRate * (0.85 + 0.3 * clamp(0.0, 1.0, r_character * 0.01)), i);

    busSum16 = ro.interleave(16, 2) : par(i, 16, +);

    fbCathedral = par(i, 16,
        fdelay1Fast(ba.take(i + 1, maxDC16), dSamps(i))
        : fiveBandJotDamp(dSecNom(i), r_decay, r_dampSub, r_dampLmid, r_dampHmid, r_dampAir, loopFreeze)
    ) : paraunitaryScatter16(0.55 + 0.45 * diffRaw);

    extractL = (
        *( 0.35), *(0.0), *(-0.35), *(0.0), *( 0.35), *(0.0), *(-0.35), *(0.0),
        *( 0.35), *(0.0), *(-0.35), *(0.0), *( 0.35), *(0.0), *(-0.35), *(0.0)
    ) :> *(0.74);
    extractR = (
        *(0.0), *( 0.35), *(0.0), *(-0.35), *(0.0), *( 0.35), *(0.0), *(-0.35),
        *(0.0), *( 0.35), *(0.0), *(-0.35), *(0.0), *( 0.35), *(0.0), *(-0.35)
    ) :> *(0.74);
};
