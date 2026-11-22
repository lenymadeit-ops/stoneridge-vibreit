#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <memory>
#include <vector>

#include <sonore/audio.h>
#include <sonore/denormals.h>
#include <sonore/dsp.h>
#include <sonore/transport.h>
#include "../stoneridge_dsp.h"
#include "ErRebuildDispatcher.h"
#include "FaustBridge.h"
#include "IReverbEngine.h"
#include "VibreitAcoustics.h"

namespace vibreit {

/**
 * Top-level real-time DSP router for Stoneridge Vibreit v2.0.0.
 *
 * Strictly zero heap allocations, locks, or string lookups inside process().
 * Optional features execute on 0%-CPU bypassed fast paths when disabled.
 */
class ReverbEngineRouter {
public:
    static constexpr float kPi = 3.14159265358979323846f;

    void prepare(double sampleRate, int maxBlockSize) {
        sampleRate_ = sampleRate > 8000.0 ? sampleRate : 48000.0;
        maxBlockSize_ = (std::max)(16, maxBlockSize);

        if (!engines_[0]) engines_[0] = createShoeboxHallEngine();
        if (!engines_[1]) engines_[1] = createStudioChamberEngine();
        if (!engines_[2]) engines_[2] = createSteelPlateEngine();
        if (!engines_[3]) engines_[3] = createSpringTankEngine();
        if (!engines_[4]) engines_[4] = createCathedralTankEngine();

        const int srInt = static_cast<int>(std::lround(sampleRate_));
        for (auto& e : engines_) e->init(srInt, maxBlockSize_);

        // Separate secondary engine pool for Dual-Space Coupled Aperture (zero collision with main crossfade)
        if (!coupledEngines_[0]) coupledEngines_[0] = createShoeboxHallEngine();
        if (!coupledEngines_[1]) coupledEngines_[1] = createStudioChamberEngine();
        if (!coupledEngines_[2]) coupledEngines_[2] = createSteelPlateEngine();
        if (!coupledEngines_[3]) coupledEngines_[3] = createSpringTankEngine();
        if (!coupledEngines_[4]) coupledEngines_[4] = createCathedralTankEngine();
        for (auto& e : coupledEngines_) e->init(srInt, maxBlockSize_);

        // Pre-delay circular buffer (300 ms max across high sample rates)
        const size_t minDelayLen = static_cast<size_t>(std::ceil(0.32 * sampleRate_)) + 16;
        size_t pow2Len = 1024;
        while (pow2Len < minDelayLen) pow2Len <<= 1;
        preDelayMask_ = pow2Len - 1;
        preDelayBufL_.assign(pow2Len, 0.0f);
        preDelayBufR_.assign(pow2Len, 0.0f);
        preDelayWritePos_ = 0;

        // Pre-allocate ALL scratch buffers strictly inside prepare()
        const size_t n = static_cast<size_t>(maxBlockSize_);
        dryL_.assign(n, 0.0f);         dryR_.assign(n, 0.0f);
        scL_.assign(n, 0.0f);          scR_.assign(n, 0.0f);
        condL_.assign(n, 0.0f);        condR_.assign(n, 0.0f);
        erInL_.assign(n, 0.0f);        erInR_.assign(n, 0.0f);
        lateInL_.assign(n, 0.0f);      lateInR_.assign(n, 0.0f);
        erOutL_.assign(n, 0.0f);       erOutR_.assign(n, 0.0f);
        lateOutL_.assign(n, 0.0f);     lateOutR_.assign(n, 0.0f);
        fadeOutL_.assign(n, 0.0f);     fadeOutR_.assign(n, 0.0f);
        coupledInL_.assign(n, 0.0f);   coupledInR_.assign(n, 0.0f);
        coupledOutL_.assign(n, 0.0f);  coupledOutR_.assign(n, 0.0f);
        wetBufL_.assign(n, 0.0f);      wetBufR_.assign(n, 0.0f);

        fadeTotalSamples_ = (std::max)(1, static_cast<int>(0.050 * sampleRate_));
        fadePos_ = fadeTotalSamples_;
        activeSpace_ = 0;
        outgoingSpace_ = -1;
        activeCoupledSpace_ = -1;

        const float fs = static_cast<float>(sampleRate_);
        smoothAlpha_ = 1.0f - std::exp(-1.0f / (0.020f * fs));
        inGainSm_ = 1.0f;
        outGainSm_ = 1.0f;
        preDelaySampsSm_ = 0.016f * fs;
        mixSm_ = 0.32f;
        cachedDryG_ = std::cos(0.5f * kPi * mixSm_);
        cachedWetG_ = std::sin(0.5f * kPi * mixSm_);
        erGainSm_ = 0.65f;
        distSm_ = 0.40f;
        widthSm_ = 1.0f;
        analogSm_ = 0.15f;
        freezeGateSm_ = 1.0f;

        lastHpfHz_ = -1.0f;
        lastLpfHz_ = -1.0f;
        updateInputHpf(75.0f);
        updateOutputLpf(15000.0f);
        dcCoeff_ = std::exp(-2.0f * kPi * 14.0f / fs);

        // Acoustic submodules
        atmos_.prepare(fs);
        cortical_.prepare(fs);
        envelopment_.prepare(fs);
        symp_.prepare(fs);
        shimmer_.prepare(fs);
        sendCond_.prepare(fs);
        tailSculpt_.prepare(fs);

        // Sub-anchor & Post 3-Band Solo
        for (int ch = 0; ch < 2; ++ch) {
            subDryLr_[ch].setSampleRate(fs);
            subWetLr_[ch].setSampleRate(fs);
            soloSplit_[ch].setSampleRate(fs);
            soloSplit_[ch].setCrossover(0, 250.0f);
            soloSplit_[ch].setCrossover(1, 2500.0f);
        }
        lastSubAnchorHz_ = -1.0f;
        updateSubAnchorHz(110.0f);

        autoGain_.prepare(fs, 0.30f, 0.15f);
        limiter_.prepare(fs, 0.080f);

        ErSpecKey initErKey;
        erDispatcher_.prepare(sampleRate_, maxBlockSize_, initErKey);
        reset();
    }

    void reset() {
        for (auto& e : engines_) if (e) e->clear();
        for (auto& e : coupledEngines_) if (e) e->clear();
        erDispatcher_.reset();
        std::fill(preDelayBufL_.begin(), preDelayBufL_.end(), 0.0f);
        std::fill(preDelayBufR_.begin(), preDelayBufR_.end(), 0.0f);
        preDelayWritePos_ = 0;
        for (int ch = 0; ch < 2; ++ch) {
            inHpf_[ch].reset();
            outLpf_[ch].reset();
            subDryLr_[ch].reset();
            subWetLr_[ch].reset();
            soloSplit_[ch].reset();
            dcPrevIn_[ch] = 0.0f;
            dcPrevOut_[ch] = 0.0f;
        }
        atmos_.reset();
        cortical_.reset();
        envelopment_.reset();
        symp_.reset();
        shimmer_.reset();
        sendCond_.reset();
        tailSculpt_.reset();
        autoGain_.reset();
        limiter_.reset();

        corrLR_ = 0.0f;
        corrLL_ = 1e-6f;
        corrRR_ = 1e-6f;
        outgoingSpace_ = -1;
        activeCoupledSpace_ = -1;
        fadePos_ = fadeTotalSamples_;
        snapSmoothers_ = true;
        silentSamples_ = 0;
        sleeping_ = false;
        lastTelemetryDecay_ = -1.0f;
    }

    void waitForErWorker() { erDispatcher_.waitForIdle(); }

    const Iso3382Telemetry& telemetry() const { return telemetry_; }
    float gainReductionDb() const { return telemetry_.grDb.load(std::memory_order_relaxed); }

    void process(sonore::AudioBlock<float>& io,
                 const sonore::AudioBlock<float>& sidechain,
                 const float* p,
                 const sonore::TransportInfo& transport) {
        sonore::ScopedNoDenormals noDenormals;
        const size_t numChannels = io.getNumChannels();
        const size_t totalSamples = io.getNumSamples();
        if (numChannels == 0 || totalSamples == 0 || !p) return;

        // ── Fast Silence / Idle Sleep Gate (Zero-allocation, wakes instantly on any sample > -120 dBFS) ──
        const int padQuick = std::clamp(static_cast<int>(std::lround(p[62])), 0, 4);
        const bool freezeQuick = (p[20] >= 0.5f || padQuick == 4);
        const int targetSpaceQuick = std::clamp(static_cast<int>(std::lround(p[0])), 0, 4);
        const bool corticalScQuick = (p[35] >= 0.5f) && sidechain.getNumChannels() > 0 && sidechain.getNumSamples() >= totalSamples;

        float inBlockPeak = 0.0f;
        for (size_t ch = 0; ch < (std::min)(numChannels, size_t(2)); ++ch) {
            const float* src = io.getChannelPointer(ch);
            for (size_t i = 0; i < totalSamples; ++i) {
                const float v = std::fabs(src[i]);
                if (v > inBlockPeak) inBlockPeak = v;
            }
        }
        if (corticalScQuick && inBlockPeak <= 1e-6f) {
            const float* s0 = sidechain.getChannelPointer(0);
            for (size_t i = 0; i < totalSamples; ++i) {
                const float v = std::fabs(s0[i]);
                if (v > inBlockPeak) inBlockPeak = v;
            }
        }

        if (sleeping_) {
            if (inBlockPeak > 1e-6f || freezeQuick || targetSpaceQuick != activeSpace_) {
                sleeping_ = false;
                silentSamples_ = 0;
            } else {
                for (size_t ch = 0; ch < numChannels; ++ch) {
                    std::fill(io.getChannelPointer(ch), io.getChannelPointer(ch) + totalSamples, 0.0f);
                }
                telemetry_.grDb.store(0.0f, std::memory_order_relaxed);
                return;
            }
        }

        // ── Macros (neutral at 50% -> zero offset so presets stay exact) ──
        const float mSpace = (std::clamp(p[58], 0.0f, 100.0f) - 50.0f) * 0.02f;
        const float mClarity = (std::clamp(p[59], 0.0f, 100.0f) - 50.0f) * 0.02f;
        const float mMotion = (std::clamp(p[60], 0.0f, 100.0f) - 50.0f) * 0.02f;
        const float mColor = (std::clamp(p[61], 0.0f, 100.0f) - 50.0f) * 0.02f;

        // ── Punch-In Performance Pads (p[62]: Off, Swell, Wash, Kill, Freeze) ──
        const int pad = std::clamp(static_cast<int>(std::lround(p[62])), 0, 4);
        const bool padSwell = (pad == 1);
        const bool padWash = (pad == 2);
        const bool padKill = (pad == 3);
        const bool padFreeze = (pad == 4);

        const int targetSpace = std::clamp(static_cast<int>(std::lround(p[0])), 0, 4);
        const float sizeVal = std::clamp(p[1] * (1.0f + 0.35f * mSpace), 25.0f, 200.0f);
        float decayVal = std::clamp(p[2] * (1.0f + 0.45f * mSpace) * (padWash ? 1.50f : 1.0f), 0.15f, 25.0f);

        // Tempo Sync Decay (p[54]: Free, Tight, Musical)
        const int tempoSyncMode = std::clamp(static_cast<int>(std::lround(p[54])), 0, 2);
        const double secPerBeat = transport.secondsPerBeat();
        if (tempoSyncMode > 0) {
            const float gridSec = static_cast<float>((tempoSyncMode == 1) ? (0.5 * secPerBeat) : secPerBeat);
            const float mult = (std::max)(1.0f, std::round(decayVal / gridSec));
            decayVal = std::clamp(mult * gridSec, 0.15f, 25.0f);
        }

        // Pre-delay (Free ms or Musical Sync division p[55])
        const int syncPreDiv = std::clamp(static_cast<int>(std::lround(p[55])), 0, 9);
        float preDelayMs = std::clamp(p[3], 0.0f, 250.0f);
        if (syncPreDiv > 0) {
            static constexpr float kPreBeats[10] = {0.0f, 0.0625f, 0.125f, 0.25f, 1.0f/3.0f, 0.375f, 0.5f, 2.0f/3.0f, 0.75f, 1.0f};
            preDelayMs = std::clamp(kPreBeats[syncPreDiv] * static_cast<float>(secPerBeat * 1000.0), 0.0f, 250.0f);
        }

        // Distance & Optional DRR Physical Coupling (p[4], p[39])
        const float distTarget = std::clamp(p[4] * 0.01f + 0.20f * mSpace, 0.0f, 1.0f);
        const bool drrLink = (p[39] >= 0.5f);
        if (drrLink && syncPreDiv == 0) {
            preDelayMs = std::clamp(preDelayMs + distTarget * 18.0f, 0.0f, 250.0f);
        }

        const float erTarget = std::clamp(p[6] * 0.01f, 0.0f, 1.0f);
        const float diffusionVal = std::clamp(p[7] + (padWash ? 15.0f : 0.0f), 0.0f, 100.0f);
        const float airHzVal = std::clamp(p[11] * stoneridge::fastPow2(0.45f * mColor), 1200.0f, 18000.0f);
        const float modDepthVal = std::clamp(p[12] + 25.0f * mMotion, 0.0f, 100.0f);
        const float charVal = std::clamp(p[14] + 25.0f * mColor, 0.0f, 100.0f);
        const float analogTarget = std::clamp((p[15] + 22.0f * mColor) * 0.01f, 0.0f, 1.0f);
        const float hpfHz = std::clamp(p[16] * stoneridge::fastPow2(0.70f * mClarity), 20.0f, 600.0f);
        const float lpfHz = std::clamp(p[17], 1800.0f, 20000.0f);
        const float widthTarget = std::clamp(p[18] * 0.01f, 0.0f, 2.0f);
        const float duckPct = std::clamp(p[19] + 25.0f * mClarity, 0.0f, 100.0f);
        const float freezeTarget = (p[20] >= 0.5f || padFreeze) ? 1.0f : 0.0f;
        const float overdubVal = std::clamp(p[30] * 0.01f, 0.0f, 1.0f);
        const float mixTarget = std::clamp(p[21] * 0.01f + (padSwell ? 0.14f : 0.0f) + (padWash ? 0.12f : 0.0f), 0.0f, 1.0f);

        const float inGainTarget = stoneridge::fastDbToGain(std::clamp(p[22], -24.0f, 24.0f)) *
                                   (padSwell ? 2.0f : 1.0f) * (padKill ? 0.0f : 1.0f);
        const float outGainTarget = stoneridge::fastDbToGain(std::clamp(p[23], -24.0f, 24.0f));
        const bool deltaOn = (p[24] >= 0.5f);
        const bool autoGainOn = (p[25] >= 0.5f);
        const int limMode = std::clamp(static_cast<int>(std::lround(p[26])), 0, 3);
        const float limCeiling = stoneridge::SoftKneeLimiter::ceilingForMode(limMode);
        const int bandSolo = std::clamp(static_cast<int>(std::lround(p[27])), 0, 3);
        const int subAnchorMode = std::clamp(static_cast<int>(std::lround(p[28])), 0, 3);
        const float subAnchorHz = std::clamp(p[29], 40.0f, 250.0f);
        const bool ecoMode = (p[31] >= 0.5f);

        const int corticalMode = std::clamp(static_cast<int>(std::lround(p[32])), 0, 1);
        const float corticalVocalPct = std::clamp(p[33] + 25.0f * mClarity, 0.0f, 100.0f);
        const float corticalRelMs = std::clamp(p[34], 30.0f, 450.0f);
        const bool corticalScExt = (p[35] >= 0.5f);

        const float tempC = std::clamp(p[37], -10.0f, 45.0f);
        const float humPct = std::clamp(p[38], 5.0f, 100.0f);
        const bool atmosActive = (std::fabs(tempC - 20.0f) > 0.5f || std::fabs(humPct - 50.0f) > 1.0f);

        const float aswWidthScale = std::clamp(p[40] * 0.01f, 0.0f, 2.0f);
        const float levNorm = std::clamp((p[41] + 25.0f * mMotion) * 0.01f, 0.0f, 1.0f);
        const float pinnaNorm = std::clamp(p[42] * 0.01f, 0.0f, 1.0f);

        const int coupledSpace = std::clamp(static_cast<int>(std::lround(p[43])), 0, 4);
        const float coupledAperture = ecoMode ? 0.0f : std::clamp(p[44] * 0.01f, 0.0f, 1.0f);
        const int coupledMode = std::clamp(static_cast<int>(std::lround(p[45])), 0, 1);

        const float sympAmount = std::clamp(p[46] * 0.01f, 0.0f, 1.0f);
        const int sympMode = std::clamp(static_cast<int>(std::lround(p[47])), 0, 1);
        const int sympKey = std::clamp(static_cast<int>(std::lround(p[48])), 0, 11);
        const int sympScale = std::clamp(static_cast<int>(std::lround(p[49])), 0, 4);
        const float shimmerNorm = std::clamp(p[50] * 0.01f, 0.0f, 1.0f);

        const float transErNorm = std::clamp(p[51] * 0.01f, -1.0f, 1.0f);
        const float transLateNorm = std::clamp(p[52] * 0.01f, -1.0f, 1.0f);
        const float deEssNorm = std::clamp(p[53] * 0.01f, 0.0f, 1.0f);

        const int tailShape = std::clamp(static_cast<int>(std::lround(p[56])), 0, 4);
        const float tailRhythmAmt = std::clamp((p[57] + (tailShape > 0 ? 30.0f * mMotion : 0.0f)) * 0.01f, 0.0f, 1.0f);

        updateInputHpf(hpfHz);
        updateOutputLpf(lpfHz);
        updateSubAnchorHz(subAnchorHz);
        atmos_.update(tempC, humPct, distTarget, airHzVal);

        // Background True-Stereo ER rebuild check
        ErSpecKey erKey = ErSpecKey::fromParams(p);
        erKey.sizeQ = std::clamp(static_cast<int>(std::lround(sizeVal)), 25, 200);
        erKey.distanceQ = std::clamp(static_cast<int>(std::lround(distTarget * 100.0f)), 0, 100);
        erKey.diffusionQ = std::clamp(static_cast<int>(std::lround(diffusionVal)), 0, 100);
        erKey.characterQ = std::clamp(static_cast<int>(std::lround(charVal)), 0, 100);
        erKey.dampAirQ = std::clamp(static_cast<int>(std::lround(airHzVal / 50.0f)) * 50, 1200, 18000);
        erDispatcher_.requestIfChanged(erKey);

        if (snapSmoothers_) {
            if (activeSpace_ != targetSpace) {
                activeSpace_ = targetSpace;
                engines_[activeSpace_]->clear();
            }
            outgoingSpace_ = -1;
            fadePos_ = fadeTotalSamples_;
        } else if (targetSpace != activeSpace_) {
            if (outgoingSpace_ >= 0 && outgoingSpace_ != targetSpace) {
                engines_[outgoingSpace_]->clear();
            }
            outgoingSpace_ = activeSpace_;
            activeSpace_ = targetSpace;
            engines_[activeSpace_]->clear();
            fadePos_ = 0;
        }

        EngineParams ep;
        ep.size = sizeVal;
        ep.decay = decayVal;
        ep.diffusion = diffusionVal;
        ep.dampSub = std::clamp(p[8], 0.3f, 2.0f);
        ep.dampLmid = std::clamp(p[9], 0.4f, 1.8f);
        ep.dampHmid = std::clamp(p[10], 0.3f, 1.5f);
        ep.dampAir = airHzVal * atmos_.airScale();
        ep.modDepth = modDepthVal;
        ep.modRate = std::clamp(p[13], 0.05f, 4.0f);
        ep.character = charVal;
        ep.freeze = freezeTarget;
        ep.overdub = overdubVal;

        engines_[activeSpace_]->setParams(ep);
        if (outgoingSpace_ >= 0) engines_[outgoingSpace_]->setParams(ep);

        // Coupled aperture engine state
        const bool useCoupled = (coupledAperture > 0.005f && coupledSpace != activeSpace_);
        if (useCoupled) {
            if (activeCoupledSpace_ != coupledSpace) {
                if (activeCoupledSpace_ >= 0) coupledEngines_[activeCoupledSpace_]->clear();
                activeCoupledSpace_ = coupledSpace;
                coupledEngines_[activeCoupledSpace_]->clear();
            }
            EngineParams cep = ep;
            cep.size = std::clamp(ep.size * 1.18f, 25.0f, 200.0f);
            cep.decay = std::clamp(ep.decay * 1.15f, 0.15f, 25.0f);
            coupledEngines_[activeCoupledSpace_]->setParams(cep);
        } else if (activeCoupledSpace_ >= 0) {
            coupledEngines_[activeCoupledSpace_]->clear();
            activeCoupledSpace_ = -1;
        }

        const float preDelayTargetSamps = preDelayMs * 0.001f * static_cast<float>(sampleRate_);
        const float freezeGateTarget = std::clamp((1.0f - freezeTarget) + freezeTarget * overdubVal * 0.35f, 0.0f, 1.0f);

        if (snapSmoothers_) {
            inGainSm_ = inGainTarget;
            outGainSm_ = outGainTarget;
            preDelaySampsSm_ = preDelayTargetSamps;
            distSm_ = distTarget;
            erGainSm_ = erTarget;
            analogSm_ = analogTarget;
            widthSm_ = widthTarget;
            freezeGateSm_ = freezeGateTarget;
            mixSm_ = mixTarget;
            cachedDryG_ = std::cos(0.5f * kPi * mixSm_);
            cachedWetG_ = std::sin(0.5f * kPi * mixSm_);
            snapSmoothers_ = false;
        }

        const bool hasExternalSc = corticalScExt &&
                                   sidechain.getNumChannels() > 0 &&
                                   sidechain.getNumSamples() >= totalSamples;

        float maxGrThisCall = 0.0f;
        float limMinLinear = 1.0f;
        float wetBlockPeak = 0.0f;
        size_t done = 0;

        if (pinnaNorm > 0.005f) {
            envelopment_.updatePinna(pinnaNorm);
        }

        const float invBlockTau = 1.0f / (0.020f * static_cast<float>(sampleRate_));

        while (done < totalSamples) {
            const int n = static_cast<int>((std::min)(totalSamples - done, static_cast<size_t>(maxBlockSize_)));

            // 1. Copy input & sidechain
            if (numChannels == 1) {
                const float* ch0 = io.getChannelPointer(0) + done;
                std::copy(ch0, ch0 + n, dryL_.data());
                std::copy(ch0, ch0 + n, dryR_.data());
            } else {
                const float* ch0 = io.getChannelPointer(0) + done;
                const float* ch1 = io.getChannelPointer(1) + done;
                std::copy(ch0, ch0 + n, dryL_.data());
                std::copy(ch1, ch1 + n, dryR_.data());
            }

            if (hasExternalSc) {
                const float* s0 = sidechain.getChannelPointer(0) + done;
                const float* s1 = sidechain.getNumChannels() > 1 ? (sidechain.getChannelPointer(1) + done) : s0;
                std::copy(s0, s0 + n, scL_.data());
                std::copy(s1, s1 + n, scR_.data());
            }

            // Optional Dry Sub-Bass Mono Anchor (Mode 1)
            if (subAnchorMode == 1) {
                for (int i = 0; i < n; ++i) {
                    float lL = 0.0f, hL = 0.0f, lR = 0.0f, hR = 0.0f;
                    subDryLr_[0].process(dryL_[i], lL, hL);
                    subDryLr_[1].process(dryR_[i], lR, hR);
                    const float monoLow = 0.5f * (lL + lR);
                    dryL_[i] = monoLow + hL;
                    dryR_[i] = monoLow + hR;
                }
            }

            // 2. Input Send Gain + HPF + Smooth Fractional Pre-Delay -> condL_, condR_
            const bool preSettled = (std::fabs(inGainTarget - inGainSm_) < 1e-6f &&
                                     std::fabs(preDelayTargetSamps - preDelaySampsSm_) < 1e-4f);
            if (sympAmount > 0.005f) {
                symp_.pushDetectorBlock(n, dryL_.data(), dryR_.data(), sympMode, sympKey, sympScale);
            }
            if (preSettled) {
                inGainSm_ = inGainTarget;
                preDelaySampsSm_ = preDelayTargetSamps;
                const float readOffset = std::clamp(preDelaySampsSm_, 0.0f, static_cast<float>(preDelayMask_ - 4));
                const int dInt = static_cast<int>(readOffset);
                const float frac = readOffset - static_cast<float>(dInt);
                const float oneMinusFrac = 1.0f - frac;
                const float gIn = inGainSm_;
                const size_t mask = preDelayMask_;
                size_t wp = preDelayWritePos_;
                float* pdL = preDelayBufL_.data();
                float* pdR = preDelayBufR_.data();

                for (int i = 0; i < n; ++i) {
                    const float fL = inHpf_[0].tick(dryL_[i] * gIn);
                    const float fR = inHpf_[1].tick(dryR_[i] * gIn);
                    pdL[wp] = fL;
                    pdR[wp] = fR;
                    const size_t idx0 = (wp - static_cast<size_t>(dInt)) & mask;
                    const size_t idx1 = (idx0 - 1) & mask;
                    condL_[i] = pdL[idx0] * oneMinusFrac + pdL[idx1] * frac;
                    condR_[i] = pdR[idx0] * oneMinusFrac + pdR[idx1] * frac;
                    wp = (wp + 1) & mask;
                }
                preDelayWritePos_ = wp;
            } else {
                for (int i = 0; i < n; ++i) {
                    inGainSm_ += smoothAlpha_ * (inGainTarget - inGainSm_);
                    preDelaySampsSm_ += smoothAlpha_ * (preDelayTargetSamps - preDelaySampsSm_);

                    const float fL = inHpf_[0].tick(dryL_[i] * inGainSm_);
                    const float fR = inHpf_[1].tick(dryR_[i] * inGainSm_);

                    preDelayBufL_[preDelayWritePos_] = fL;
                    preDelayBufR_[preDelayWritePos_] = fR;

                    const float readOffset = std::clamp(preDelaySampsSm_, 0.0f, static_cast<float>(preDelayMask_ - 4));
                    const int dInt = static_cast<int>(readOffset);
                    const float frac = readOffset - static_cast<float>(dInt);
                    const size_t idx0 = (preDelayWritePos_ - static_cast<size_t>(dInt)) & preDelayMask_;
                    const size_t idx1 = (idx0 - 1) & preDelayMask_;

                    condL_[i] = preDelayBufL_[idx0] * (1.0f - frac) + preDelayBufL_[idx1] * frac;
                    condR_[i] = preDelayBufR_[idx0] * (1.0f - frac) + preDelayBufR_[idx1] * frac;
                    preDelayWritePos_ = (preDelayWritePos_ + 1) & preDelayMask_;
                }
            }

            // 3. Send De-Esser + Transient/Sustain Split (F#6)
            sendCond_.processBlock(n, condL_.data(), condR_.data(),
                                   erInL_.data(), erInR_.data(),
                                   lateInL_.data(), lateInR_.data(),
                                   deEssNorm, transErNorm, transLateNorm);

            // 4. True-Stereo 3D ER
            const float ux = static_cast<float>(n) * invBlockTau;
            const float blockAlpha = (ux < 0.25f) ? (ux / (1.0f + 0.5f * ux)) : (1.0f - std::exp(-ux));
            erGainSm_ += blockAlpha * (erTarget - erGainSm_);
            freezeGateSm_ += blockAlpha * (freezeGateTarget - freezeGateSm_);
            const float effErGain = erGainSm_ * freezeGateSm_;
            erDispatcher_.process(n, erInL_.data(), erInR_.data(), erOutL_.data(), erOutR_.data(), effErGain);

            // 5. Primary Late Tank + 50 ms Raised-Cosine Space Crossfade
            engines_[activeSpace_]->process(n, lateInL_.data(), lateInR_.data(),
                                            lateOutL_.data(), lateOutR_.data());
            if (outgoingSpace_ >= 0 && fadePos_ < fadeTotalSamples_) {
                engines_[outgoingSpace_]->process(n, lateInL_.data(), lateInR_.data(),
                                                  fadeOutL_.data(), fadeOutR_.data());
                for (int i = 0; i < n; ++i) {
                    const float t = (fadePos_ < fadeTotalSamples_)
                        ? static_cast<float>(fadePos_) / static_cast<float>(fadeTotalSamples_) : 1.0f;
                    const float gIn = std::sin(0.5f * kPi * t);
                    const float gOut = std::cos(0.5f * kPi * t);
                    lateOutL_[i] = gIn * lateOutL_[i] + gOut * fadeOutL_[i];
                    lateOutR_[i] = gIn * lateOutR_[i] + gOut * fadeOutR_[i];
                    if (fadePos_ < fadeTotalSamples_) ++fadePos_;
                }
                if (fadePos_ >= fadeTotalSamples_) {
                    engines_[outgoingSpace_]->clear();
                    outgoingSpace_ = -1;
                }
            }

            // 6. Dual-Space Coupled Aperture (F#4)
            if (useCoupled) {
                if (coupledMode == 0) { // Parallel blend
                    coupledEngines_[activeCoupledSpace_]->process(
                        n, lateInL_.data(), lateInR_.data(), coupledOutL_.data(), coupledOutR_.data());
                    const float mainG = 1.0f - 0.35f * coupledAperture;
                    const float cplG = 0.65f * coupledAperture;
                    for (int i = 0; i < n; ++i) {
                        lateOutL_[i] = mainG * lateOutL_[i] + cplG * coupledOutL_[i];
                        lateOutR_[i] = mainG * lateOutR_[i] + cplG * coupledOutR_[i];
                    }
                } else { // Cascade: Main feeds secondary space through doorway aperture
                    const float feedG = 0.55f * coupledAperture;
                    for (int i = 0; i < n; ++i) {
                        coupledInL_[i] = stoneridge::fastTanh(lateOutL_[i] * feedG);
                        coupledInR_[i] = stoneridge::fastTanh(lateOutR_[i] * feedG);
                    }
                    coupledEngines_[activeCoupledSpace_]->process(
                        n, coupledInL_.data(), coupledInR_.data(), coupledOutL_.data(), coupledOutR_.data());
                    const float mixCpl = 0.60f * coupledAperture;
                    for (int i = 0; i < n; ++i) {
                        lateOutL_[i] += mixCpl * coupledOutL_[i];
                        lateOutR_[i] += mixCpl * coupledOutR_[i];
                    }
                }
            }

            // 7. Combine ER (ASW Width) + Late (LEV + Pinna + ISO 9613 + Sympathetic + Shimmer + Tone/Analog)
            const bool postSettled = (std::fabs(distTarget - distSm_) < 1e-5f &&
                                      std::fabs(analogTarget - analogSm_) < 1e-5f &&
                                      std::fabs(widthTarget - widthSm_) < 1e-5f);
            const bool needAsw = (std::fabs(aswWidthScale - 1.0f) > 0.002f);
            const bool needLevOrPinna = (levNorm > 0.005f || pinnaNorm > 0.005f);
            const bool needSymp = (sympAmount > 0.005f);
            const bool needShimmer = (!ecoMode && shimmerNorm > 0.005f);
            const bool needSubWet = (subAnchorMode == 2 || subAnchorMode == 3);
            const bool needSolo = (bandSolo > 0);

            if (postSettled) {
                distSm_ = distTarget;
                analogSm_ = analogTarget;
                widthSm_ = widthTarget;
            }
            const bool needAnalog = (analogSm_ > 0.001f || analogTarget > 0.001f);
            const bool needWidth = (std::fabs(widthSm_ - 1.0f) > 0.002f || std::fabs(widthTarget - 1.0f) > 0.002f);

            if (needAsw) {
                for (int i = 0; i < n; ++i) {
                    envelopment_.processEarlySample(erOutL_[i], erOutR_[i], aswWidthScale);
                }
            }
            if (needLevOrPinna) {
                envelopment_.processLateBlock(n, lateOutL_.data(), lateOutR_.data(), levNorm, pinnaNorm);
            }
            if (needSymp) {
                symp_.processBlock(n, lateOutL_.data(), lateOutR_.data(), sympAmount);
            }
            if (needShimmer) {
                shimmer_.processBlock(n, lateOutL_.data(), lateOutR_.data(), shimmerNorm);
            }

            if (postSettled && !atmosActive && !needAnalog && !needWidth && !needSubWet && !needSolo) {
                // Fast combined ER + Late + OutLPF pass
                const float erDistGain = 1.15f - 0.40f * distSm_;
                const float lateDistGain = 0.80f + 0.42f * distSm_;
                const float* eL = erOutL_.data();
                const float* eR = erOutR_.data();
                const float* lL = lateOutL_.data();
                const float* lR = lateOutR_.data();
                float* wL = wetBufL_.data();
                float* wR = wetBufR_.data();
                for (int i = 0; i < n; ++i) {
                    const float yL = outLpf_[0].tick(eL[i] * erDistGain + lL[i] * lateDistGain);
                    const float yR = outLpf_[1].tick(eR[i] * erDistGain + lR[i] * lateDistGain);
                    wL[i] = yL;
                    wR[i] = yR;
                    const float mag = (std::max)(std::fabs(yL), std::fabs(yR));
                    if (mag > wetBlockPeak) wetBlockPeak = mag;
                }
            } else {
                for (int i = 0; i < n; ++i) {
                    if (!postSettled) {
                        distSm_ += smoothAlpha_ * (distTarget - distSm_);
                        analogSm_ += smoothAlpha_ * (analogTarget - analogSm_);
                        widthSm_ += smoothAlpha_ * (widthTarget - widthSm_);
                    }

                    const float erDistGain = 1.15f - 0.40f * distSm_;
                    const float lateDistGain = 0.80f + 0.42f * distSm_;
                    float wL = erOutL_[i] * erDistGain + lateOutL_[i] * lateDistGain;
                    float wR = erOutR_[i] * erDistGain + lateOutR_[i] * lateDistGain;

                    if (atmosActive) {
                        atmos_.processStereo(wL, wR);
                    }

                    if (needAnalog && analogSm_ > 0.001f) {
                        const float drv = 1.0f + 1.8f * analogSm_;
                        const float invDrv = 1.0f / drv;
                        auto satWarm = [&](float x, int ch) -> float {
                            const float t = std::clamp((x + 0.03f * analogSm_ * x * x) * drv, -3.0f, 3.0f);
                            const float t2 = t * t;
                            const float th = t * (27.0f + t2) / (27.0f + 9.0f * t2);
                            const float y = th * invDrv;
                            const float dc = y - dcPrevIn_[ch] + dcCoeff_ * dcPrevOut_[ch];
                            dcPrevIn_[ch] = y;
                            dcPrevOut_[ch] = dc;
                            return x + analogSm_ * (dc - x);
                        };
                        wL = satWarm(wL, 0);
                        wR = satWarm(wR, 1);
                    }

                    wL = outLpf_[0].tick(wL);
                    wR = outLpf_[1].tick(wR);

                    if (needWidth) {
                        const float mid = 0.5f * (wL + wR);
                        const float side = 0.5f * (wL - wR);
                        wL = mid + widthSm_ * side;
                        wR = mid - widthSm_ * side;
                    }

                    if (needSubWet) {
                        float lL2 = 0.0f, hL2 = 0.0f, lR2 = 0.0f, hR2 = 0.0f;
                        subWetLr_[0].process(wL, lL2, hL2);
                        subWetLr_[1].process(wR, lR2, hR2);
                        if (subAnchorMode == 2) {
                            const float monoSub = 0.5f * (lL2 + lR2);
                            wL = monoSub + hL2;
                            wR = monoSub + hR2;
                        } else {
                            wL = hL2;
                            wR = hR2;
                        }
                    }

                    if (needSolo) {
                        float bL[3]{}, bR[3]{};
                        soloSplit_[0].process(wL, bL);
                        soloSplit_[1].process(wR, bR);
                        const int idx = std::clamp(bandSolo - 1, 0, 2);
                        wL = bL[idx];
                        wR = bR[idx];
                    }

                    const float mag = (std::max)(std::fabs(wL), std::fabs(wR));
                    if (mag > wetBlockPeak) wetBlockPeak = mag;

                    wetBufL_[i] = wL;
                    wetBufR_[i] = wR;
                }
            }

            // 8. Tail Envelope Sculptor (Gated / Reverse / Rhythm Pump / Euclidean) (F#8)
            if (tailShape > 0 && tailRhythmAmt > 0.005f) {
                tailSculpt_.processBlock(n, dryL_.data(), dryR_.data(),
                                         wetBufL_.data(), wetBufR_.data(),
                                         tailShape, tailRhythmAmt, transport);
            }

            // 9. Cortical 4-Band ERB Unmasker (dry or external SC) (F#1)
            if (duckPct > 0.2f) {
                const float* keyPtrL = hasExternalSc ? scL_.data() : dryL_.data();
                const float* keyPtrR = hasExternalSc ? scR_.data() : dryR_.data();
                const float blkGrDb = cortical_.processBlock(
                    n, keyPtrL, keyPtrR, wetBufL_.data(), wetBufR_.data(),
                    duckPct, corticalMode, corticalVocalPct, corticalRelMs);
                if (blkGrDb > maxGrThisCall) maxGrThisCall = blkGrDb;
            }

            // 10. DRR Physical Dry Atten + Mix + Delta + Auto-Gain + Output Gain + Limiter + IACC
            const float dryDistGain = drrLink ? std::clamp(1.06f - 0.36f * distTarget, 0.55f, 1.06f) : 1.0f;
            const bool mixSettled = (std::fabs(mixTarget - mixSm_) < 1e-5f &&
                                     std::fabs(outGainTarget - outGainSm_) < 1e-5f);
            float* ioCh0 = io.getChannelPointer(0) + done;
            float* ioCh1 = (numChannels > 1) ? (io.getChannelPointer(1) + done) : nullptr;

            if (mixSettled) {
                mixSm_ = mixTarget;
                outGainSm_ = outGainTarget;
                if (std::fabs(mixSm_ - lastMixCos_) > 1e-5f) {
                    lastMixCos_ = mixSm_;
                    cachedDryG_ = std::cos(0.5f * kPi * mixSm_);
                    cachedWetG_ = std::sin(0.5f * kPi * mixSm_);
                }
            }

            if (mixSettled && !autoGainOn && !deltaOn && ioCh1 != nullptr) {
                const float dryMul = cachedDryG_ * dryDistGain * outGainSm_;
                const float wetMul = cachedWetG_ * outGainSm_;
                const float* dLPtr = dryL_.data();
                const float* dRPtr = dryR_.data();
                const float* wLPtr = wetBufL_.data();
                const float* wRPtr = wetBufR_.data();

                float dotLR = 0.0f, dotLL = 0.0f, dotRR = 0.0f, outPeak = 0.0f;
                for (int i = 0; i < n; ++i) {
                    const float wL = wLPtr[i], wR = wRPtr[i];
                    dotLR += wL * wR;
                    dotLL += wL * wL;
                    dotRR += wR * wR;
                    const float oL = dryMul * dLPtr[i] + wetMul * wL;
                    const float oR = dryMul * dRPtr[i] + wetMul * wR;
                    ioCh0[i] = oL;
                    ioCh1[i] = oR;
                    const float pL = std::fabs(oL), pR = std::fabs(oR);
                    if (pL > outPeak) outPeak = pL;
                    if (pR > outPeak) outPeak = pR;
                }
                const float decayN = std::exp(-0.0008f * static_cast<float>(n));
                const float normW = 0.0008f;
                corrLR_ = decayN * corrLR_ + normW * dotLR;
                corrLL_ = decayN * corrLL_ + normW * dotLL;
                corrRR_ = decayN * corrRR_ + normW * dotRR;

                if (limMode > 0 && (outPeak > limCeiling * 0.88f || limiter_.gain < 0.99999f)) {
                    for (int i = 0; i < n; ++i) {
                        const float lg = limiter_.processStereo(ioCh0[i], ioCh1[i], limCeiling);
                        if (lg < limMinLinear) limMinLinear = lg;
                    }
                }
            } else {
                for (int i = 0; i < n; ++i) {
                    if (!mixSettled) {
                        mixSm_ += smoothAlpha_ * (mixTarget - mixSm_);
                        outGainSm_ += smoothAlpha_ * (outGainTarget - outGainSm_);
                        if (std::abs(mixTarget - mixSm_) > 1e-5f) {
                            cachedDryG_ = std::cos(0.5f * kPi * mixSm_);
                            cachedWetG_ = std::sin(0.5f * kPi * mixSm_);
                            lastMixCos_ = mixSm_;
                        }
                    }

                    const float dL = dryL_[i] * dryDistGain;
                    const float dR = dryR_[i] * dryDistGain;
                    const float wL = wetBufL_[i];
                    const float wR = wetBufR_[i];

                    corrLR_ = 0.9992f * corrLR_ + 0.0008f * (wL * wR);
                    corrLL_ = 0.9992f * corrLL_ + 0.0008f * (wL * wL);
                    corrRR_ = 0.9992f * corrRR_ + 0.0008f * (wR * wR);

                    float outL = deltaOn ? wL : (cachedDryG_ * dL + cachedWetG_ * wL);
                    float outR = deltaOn ? wR : (cachedDryG_ * dR + cachedWetG_ * wR);

                    if (autoGainOn && !deltaOn) {
                        autoGain_.processStereo(dL, dR, outL, outR);
                    }

                    outL *= outGainSm_;
                    outR *= outGainSm_;

                    if (limMode > 0) {
                        const float lg = limiter_.processStereo(outL, outR, limCeiling);
                        if (lg < limMinLinear) limMinLinear = lg;
                    }

                    if (!ioCh1) {
                        ioCh0[i] = 0.5f * (outL + outR);
                    } else {
                        ioCh0[i] = outL;
                        ioCh1[i] = outR;
                    }
                }
            }

            done += static_cast<size_t>(n);
        }

        // Track sustained silence (input + wet tail < -120 dBFS for >= 0.35s) -> enter 0% sleep
        if (inBlockPeak <= 1e-6f && wetBlockPeak <= 1e-6f && freezeTarget < 0.5f && outgoingSpace_ < 0) {
            silentSamples_ += static_cast<int>(totalSamples);
            if (silentSamples_ >= static_cast<int>(0.35 * sampleRate_)) {
                sleeping_ = true;
            }
        } else {
            silentSamples_ = 0;
        }

        // Update lock-free ISO 3382 telemetry snapshot (cached decay/clarity math)
        const float denom = std::sqrt((std::max)(1e-12f, corrLL_ * corrRR_));
        const float rawCorr = denom > 1e-6f ? std::clamp(corrLR_ / denom, -1.0f, 1.0f) : 1.0f;
        const float iacc = std::clamp(std::fabs(rawCorr), 0.0f, 1.0f);
        const float limGrDb = limMinLinear < 0.999f ? std::clamp(-sonore::gainToDb(limMinLinear), 0.0f, 48.0f) : 0.0f;
        const float totalGrDb = (std::max)(maxGrThisCall, limGrDb);

        const float avgMidRatio = 0.5f * (ep.dampLmid + ep.dampHmid);
        if (std::fabs(ep.decay - lastTelemetryDecay_) > 1e-3f ||
            std::fabs(avgMidRatio - lastTelemetryMidR_) > 1e-3f ||
            std::fabs(erTarget - lastTelemetryEr_) > 1e-3f) {
            lastTelemetryDecay_ = ep.decay;
            lastTelemetryMidR_ = avgMidRatio;
            lastTelemetryEr_ = erTarget;
            cachedRt60_ = std::clamp(ep.decay * avgMidRatio, 0.12f, 28.0f);
            cachedEdt_ = std::clamp(cachedRt60_ * (0.78f + 0.18f * (1.0f - erTarget)), 0.08f, 25.0f);
            cachedC80_ = std::clamp(8.5f - 6.2f * std::log10((std::max)(0.15f, cachedRt60_)) + 3.2f * (erTarget - 0.5f), -12.0f, 18.0f);
            cachedD50_ = std::clamp(100.0f / (1.0f + std::exp(-0.42f * cachedC80_)), 5.0f, 98.0f);
        }

        telemetry_.rt60.store(cachedRt60_, std::memory_order_relaxed);
        telemetry_.edt.store(cachedEdt_, std::memory_order_relaxed);
        telemetry_.c80.store(cachedC80_, std::memory_order_relaxed);
        telemetry_.d50.store(cachedD50_, std::memory_order_relaxed);
        telemetry_.iacc.store(iacc, std::memory_order_relaxed);
        telemetry_.stereoCorr.store(rawCorr, std::memory_order_relaxed);
        telemetry_.grDb.store(totalGrDb, std::memory_order_relaxed);
        telemetry_.detectedHz.store(symp_.detectedHz(), std::memory_order_relaxed);
        telemetry_.detectedConf.store(symp_.detectedConfidence(), std::memory_order_relaxed);
        telemetry_.detectedNote.store(symp_.detectedNote(), std::memory_order_relaxed);
    }

private:
    struct Biquad {
        float b0 = 1.0f, b1 = 0.0f, b2 = 0.0f, a1 = 0.0f, a2 = 0.0f;
        float z1 = 0.0f, z2 = 0.0f;
        void reset() { z1 = 0.0f; z2 = 0.0f; }
        inline float tick(float x) {
            const float y = b0 * x + z1;
            z1 = b1 * x - a1 * y + z2;
            z2 = b2 * x - a2 * y;
            return y;
        }
        void setButterworthHp(float fc, float fs) {
            const float w0 = 2.0f * kPi * std::clamp(fc, 15.0f, 0.44f * fs) / fs;
            const float c = std::cos(w0), s = std::sin(w0);
            const float alpha = s * 0.7071067811865475f;
            const float invA0 = 1.0f / (1.0f + alpha);
            b0 = (1.0f + c) * 0.5f * invA0; b1 = -(1.0f + c) * invA0; b2 = b0;
            a1 = (-2.0f * c) * invA0; a2 = (1.0f - alpha) * invA0;
        }
        void setButterworthLp(float fc, float fs) {
            const float w0 = 2.0f * kPi * std::clamp(fc, 100.0f, 0.45f * fs) / fs;
            const float c = std::cos(w0), s = std::sin(w0);
            const float alpha = s * 0.7071067811865475f;
            const float invA0 = 1.0f / (1.0f + alpha);
            b0 = (1.0f - c) * 0.5f * invA0; b1 = (1.0f - c) * invA0; b2 = b0;
            a1 = (-2.0f * c) * invA0; a2 = (1.0f - alpha) * invA0;
        }
    };

    void updateInputHpf(float fc) {
        if (std::abs(fc - lastHpfHz_) > 0.25f) {
            lastHpfHz_ = fc;
            const float fs = static_cast<float>(sampleRate_);
            inHpf_[0].setButterworthHp(fc, fs);
            inHpf_[1].setButterworthHp(fc, fs);
        }
    }

    void updateOutputLpf(float fc) {
        if (std::abs(fc - lastLpfHz_) > 1.0f) {
            lastLpfHz_ = fc;
            const float fs = static_cast<float>(sampleRate_);
            outLpf_[0].setButterworthLp(fc, fs);
            outLpf_[1].setButterworthLp(fc, fs);
        }
    }

    void updateSubAnchorHz(float fc) {
        if (std::abs(fc - lastSubAnchorHz_) > 0.5f) {
            lastSubAnchorHz_ = fc;
            subDryLr_[0].setCrossover(fc);
            subDryLr_[1].setCrossover(fc);
            subWetLr_[0].setCrossover(fc);
            subWetLr_[1].setCrossover(fc);
        }
    }

    double sampleRate_ = 48000.0;
    int maxBlockSize_ = 512;

    std::array<std::unique_ptr<IReverbEngine>, 5> engines_;
    std::array<std::unique_ptr<IReverbEngine>, 5> coupledEngines_;
    ErRebuildDispatcher erDispatcher_;

    Iso9613Atmosphere atmos_;
    CorticalClarityUnmasker cortical_;
    BinauralEnvelopmentSculptor envelopment_;
    SympatheticTailResonator symp_;
    HarmonicShimmerStage shimmer_;
    SendConditioningStage sendCond_;
    TailEnvelopeSculptor tailSculpt_;
    stoneridge::RmsAutoGain autoGain_;
    stoneridge::SoftKneeLimiter limiter_;
    Iso3382Telemetry telemetry_;

    sonore::LinkwitzRiley subDryLr_[2], subWetLr_[2];
    sonore::MultibandSplitter<3> soloSplit_[2];

    std::vector<float> preDelayBufL_, preDelayBufR_;
    size_t preDelayMask_ = 0;
    size_t preDelayWritePos_ = 0;

    std::vector<float> dryL_, dryR_, scL_, scR_, condL_, condR_;
    std::vector<float> erInL_, erInR_, lateInL_, lateInR_;
    std::vector<float> erOutL_, erOutR_, lateOutL_, lateOutR_, fadeOutL_, fadeOutR_;
    std::vector<float> coupledInL_, coupledInR_, coupledOutL_, coupledOutR_;
    std::vector<float> wetBufL_, wetBufR_;

    int activeSpace_ = 0;
    int outgoingSpace_ = -1;
    int activeCoupledSpace_ = -1;
    int fadePos_ = 0;
    int fadeTotalSamples_ = 2400;

    float smoothAlpha_ = 0.001f;
    float inGainSm_ = 1.0f, outGainSm_ = 1.0f;
    float preDelaySampsSm_ = 0.0f;
    float mixSm_ = 0.32f, cachedDryG_ = 0.8763f, cachedWetG_ = 0.4817f;
    float erGainSm_ = 0.65f, distSm_ = 0.40f, widthSm_ = 1.0f, analogSm_ = 0.15f;
    float freezeGateSm_ = 1.0f;
    bool snapSmoothers_ = true;

    Biquad inHpf_[2], outLpf_[2];
    float lastHpfHz_ = -1.0f, lastLpfHz_ = -1.0f, lastSubAnchorHz_ = -1.0f;
    float dcCoeff_ = 0.998f;
    float dcPrevIn_[2]{0.0f, 0.0f};
    float dcPrevOut_[2]{0.0f, 0.0f};

    float corrLR_ = 0.0f, corrLL_ = 1e-6f, corrRR_ = 1e-6f;
    int silentSamples_ = 0;
    bool sleeping_ = false;
    float lastTelemetryDecay_ = -1.0f, lastTelemetryMidR_ = -1.0f, lastTelemetryEr_ = -1.0f;
    float cachedRt60_ = 2.2f, cachedEdt_ = 1.9f, cachedC80_ = 2.4f, cachedD50_ = 58.0f;
    float lastMixCos_ = -1.0f;
};

} // namespace vibreit
