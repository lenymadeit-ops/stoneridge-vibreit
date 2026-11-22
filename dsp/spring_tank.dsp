// Stoneridge Vibreit Engine 3: 3-Coil Mechanical Spring Tank + Overdub Freeze
// Dual-Wave Helical Spring Physics (Parker / Bilbao / Valimaki 2009-2010)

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

process(inL, inR) = (inject3 : ((busSum3 : fbSprings) ~ si.bus(3))) <: (extractL, extractR)
with {
    sizeNormRaw = clamp(0.25, 2.0, r_size * 0.01);
    sizeScale   = smoothP(sizeNormRaw);
    diffNorm    = clamp(0.0, 1.0, smoothP(r_diffusion) * 0.01);
    tensRaw     = clamp(0.0, 1.0, r_character * 0.01);
    modExcur    = clamp(0.0, 1.0, smoothP(r_modDepth) * 0.01) * ms2samps(0.25);
    freezeSm    = clamp(0.0, 1.0, smoothP(r_freeze));
    overdubSm   = clamp(0.0, 1.0, smoothP(r_overdub));
    inGate      = clamp(0.0, 1.0, (1.0 - freezeSm) + freezeSm * overdubSm * 0.35);
    loopFreeze  = freezeSm * (1.0 - 0.025 * overdubSm);

    drive = 1.0 + 1.45 * tensRaw;
    drvL = softSat(drive, inL * inGate + 0.05 * inL * inL * inGate) : fi.dcblocker;
    drvR = softSat(drive, inR * inGate + 0.05 * inR * inR * inGate) : fi.dcblocker;

    gL3 = (0.68, 0.36, 0.16);
    gR3 = (0.16, 0.36, 0.68);
    inject3 = (drvL <: par(i, 3, *(ba.take(i + 1, gL3)))),
              (drvR <: par(i, 3, *(ba.take(i + 1, gR3))))
        : ro.interleave(3, 2) : par(i, 3, +);

    springMs = (23.7, 32.9, 42.1);
    chirpFc  = (1850.0, 2580.0, 3360.0);
    maxDSlow = (16384, 16384, 32768);
    maxDFast = (4096, 8192, 8192);

    dSecNom(i) = ba.take(i + 1, springMs) * 0.001 * sizeNormRaw;
    dSamps(i)  = ba.take(i + 1, springMs) * 0.001 * sizeScale * ma.SR + modExcur * quadModLfo(r_modRate, i);
    dFast(i)   = dSamps(i) * 0.34;

    apPole(i) = clamp(0.35, 0.80, (0.48 + 0.28 * tensRaw) - 0.03 * float(i));
    fc(i)     = clamp(600.0, 0.42 * ma.SR, ba.take(i + 1, chirpFc) * (0.70 + 0.72 * tensRaw));

    coilPath(i, x) = (slowBand + fastBand)
        : fiveBandJotDamp(dSecNom(i), r_decay, r_dampSub, r_dampLmid, r_dampHmid, r_dampAir, loopFreeze)
    with {
        a = apPole(i);
        lowPart  = x : onePoleLp(fc(i));
        highComp = x - lowPart;
        fastFc   = min(0.47 * ma.SR, fc(i) * 2.2);
        highFast = x : onePoleHp(fastFc) : onePoleHp(fastFc);

        slowInput = lowPart + freezeSm * highComp;
        slowBand  = slowInput
            : seq(k, 64, fi.tf1(-a, 1.0, -a))
            : fdelay1Fast(ba.take(i + 1, maxDSlow), dSamps(i));
        fastGain = (0.52 + 0.20 * tensRaw) * (1.0 - freezeSm);
        fastBand = highFast
            : fdelay1Fast(ba.take(i + 1, maxDFast), dFast(i))
            : *(fastGain);
    };

    busSum3 = ro.interleave(3, 2) : par(i, 3, +);
    fbSprings = par(i, 3, coilPath(i)) : householder3;

    postDiff = 0.25 + 0.42 * diffNorm;
    extractL = (*( 0.56), *( 0.34), *(-0.22)) :> apMod(2048, ms2samps(3.7 * sizeScale), postDiff) : *(0.85);
    extractR = (*(-0.22), *( 0.34), *( 0.56)) :> apMod(2048, ms2samps(4.3 * sizeScale), postDiff) : *(0.85);
};
