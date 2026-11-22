#pragma once

// =============================================================================
// Stoneridge Vibreit v2.0.0 - 64-Parameter Contract & SonoreDsp Entry
// =============================================================================
// Parameters 0..21 preserve exact v1.0 IDs, labels, units, and ranges.
// Parameters 22..63 expose Stoneridge family workstation controls and all
// 10 groundbreaking acoustic / spatial / clarity / harmonic / performance features.
// =============================================================================

#ifndef SONORE_NUM_PARAMS
#define SONORE_NUM_PARAMS 64
#endif

#include <sonore/plugin.h>
#include <sonore/presets.h>
#include <sonore/denormals.h>
#include <sonore/state_bag.h>
#include <sonore/transport.h>
#include "dsp/ReverbEngineRouter.h"

namespace vibreit {

enum VibreitParamIndex : int {
    kSpace = 0,
    kSize = 1,
    kDecay = 2,
    kPredelay = 3,
    kDistance = 4,
    kMicArray = 5,
    kErLevel = 6,
    kDiffusion = 7,
    kDampSub = 8,
    kDampLmid = 9,
    kDampHmid = 10,
    kDampAir = 11,
    kModDepth = 12,
    kModRate = 13,
    kCharacter = 14,
    kAnalog = 15,
    kHpf = 16,
    kLpf = 17,
    kWidth = 18,
    kDuck = 19,
    kFreeze = 20,
    kMix = 21,

    kInGain = 22,
    kOutGain = 23,
    kDeltaMode = 24,
    kAutoGain = 25,
    kSafetyLimiter = 26,
    kBandSolo = 27,
    kSubAnchor = 28,
    kSubAnchorHz = 29,
    kFreezeOverdub = 30,
    kEcoMode = 31,

    kCorticalMode = 32,
    kCorticalVocal = 33,
    kCorticalRelease = 34,
    kCorticalSc = 35,

    kStagePan = 36,
    kAirTempC = 37,
    kAirHumidity = 38,
    kDrrLink = 39,

    kAswWidth = 40,
    kLevEnvelop = 41,
    kPinnaElev = 42,

    kCoupledSpace = 43,
    kCoupledAperture = 44,
    kCoupledMode = 45,

    kSympAmount = 46,
    kSympMode = 47,
    kSympKey = 48,
    kSympScale = 49,
    kShimmerAmt = 50,

    kTransToEr = 51,
    kTransToLate = 52,
    kSendDeess = 53,

    kTempoSync = 54,
    kSyncPredelay = 55,
    kTailShape = 56,
    kTailRhythmAmt = 57,

    kMacroSpace = 58,
    kMacroClarity = 59,
    kMacroMotion = 60,
    kMacroColor = 61,
    kPerfPad = 62,
    kAbMorph = 63,

    kNumParams = 64
};

static const char* const kSpaceNames[5] = {
    "Shoebox Hall",
    "Studio Chamber",
    "Steel Plate",
    "Spring Tank",
    "Cathedral Tank"
};

static const char* const kMicArrayNames[3] = {
    "Decca Tree",
    "ORTF",
    "Blumlein"
};

static const char* const kFreezeNames[2] = {"Off", "Freeze"};
static const char* const kOffOnNames[2] = {"Off", "On"};
static const char* const kAutoGainNames[2] = {"Off", "Auto"};
static const char* const kSafetyLimNames[4] = {"Off", "0.0 dB", "-0.3 dB", "-1.0 dB"};
static const char* const kBandSoloNames[4] = {"All", "Low", "Mid", "High"};
static const char* const kSubAnchorNames[4] = {"Off", "Dry Mono", "Mono Wet", "Wet HPF"};
static const char* const kEcoNames[2] = {"Full", "Eco"};
static const char* const kCorticalModeNames[2] = {"Classic", "4-Band ERB"};
static const char* const kCorticalScNames[2] = {"Internal Dry", "External SC"};
static const char* const kDrrLinkNames[2] = {"Off", "Linked"};
static const char* const kCoupledModeNames[2] = {"Parallel", "Cascade"};
static const char* const kSympModeNames[2] = {"Auto YIN", "Manual Key"};
static const char* const kKeyNames[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
static const char* const kScaleNames[5] = {"Major", "Minor", "Penta", "Fifths", "Chromatic"};
static const char* const kTempoSyncNames[3] = {"Free", "Tight", "Musical"};
static const char* const kSyncDivNames[10] = {
    "Off", "1/64", "1/32", "1/16", "1/8T", "1/16D", "1/8", "1/4T", "1/8D", "1/4"
};
static const char* const kTailShapeNames[5] = {
    "Natural", "80s Gated", "Reverse Bloom", "Rhythm Pump", "Euclidean Chop"
};
static const char* const kPerfPadNames[5] = {"Off", "Swell", "Wash", "Kill", "Freeze"};

// ParamInfo order:
// id, label, unit, minValue, maxValue, defaultValue, stepCount, group,
// valueNames, numValueNames, automatable, hidden, readOnly, skew, modulatable, modulatablePerNote
static const sonore::ParamInfo kParamTable[SONORE_NUM_PARAMS] = {
    {"space",            "Space",              "",    0.0f,     4.0f,     0.0f, 5, "Space",      kSpaceNames,        5,  true, false, false, 1.00f, false, false},
    {"size",             "Room Size",          "%",  25.0f,   200.0f,   100.0f, 0, "Space",      nullptr,            0,  true, false, false, 0.80f, false, false},
    {"decay",            "Decay",              "s",   0.15f,   25.0f,     2.2f, 0, "Time",       nullptr,            0,  true, false, false, 0.35f, false, false},
    {"predelay",         "Pre-Delay",          "ms",  0.0f,   250.0f,    16.0f, 0, "Time",       nullptr,            0,  true, false, false, 0.50f, false, false},
    {"distance",         "Distance",           "%",   0.0f,   100.0f,    40.0f, 0, "Space",      nullptr,            0,  true, false, false, 1.00f, false, false},
    {"mic_array",        "Mic Array",          "",    0.0f,     2.0f,     0.0f, 3, "Space",      kMicArrayNames,     3,  true, false, false, 1.00f, false, false},
    {"er_level",         "Early Refl",         "%",   0.0f,   100.0f,    65.0f, 0, "Balance",    nullptr,            0,  true, false, false, 1.00f, false, false},
    {"diffusion",        "Diffusion",          "%",   0.0f,   100.0f,    80.0f, 0, "Texture",    nullptr,            0,  true, false, false, 1.00f, false, false},
    {"damp_sub",         "Sub Decay",          "x",   0.3f,     2.0f,     1.1f, 0, "Damping",    nullptr,            0,  true, false, false, 1.00f, false, false},
    {"damp_lmid",        "Low-Mid Decay",      "x",   0.4f,     1.8f,    1.05f, 0, "Damping",    nullptr,            0,  true, false, false, 1.00f, false, false},
    {"damp_hmid",        "High-Mid Decay",     "x",   0.3f,     1.5f,    0.85f, 0, "Damping",    nullptr,            0,  true, false, false, 1.00f, false, false},
    {"damp_air",         "Air Damp",           "Hz", 1200.0f, 18000.0f, 7500.0f, 0, "Damping",    nullptr,            0,  true, false, false, 0.35f, false, false},
    {"mod_depth",        "Mod Depth",          "%",   0.0f,   100.0f,    18.0f, 0, "Modulation", nullptr,            0,  true, false, false, 1.00f, false, false},
    {"mod_rate",         "Mod Rate",           "Hz",  0.05f,    4.0f,     0.4f, 0, "Modulation", nullptr,            0,  true, false, false, 0.40f, false, false},
    {"character",        "Character",          "%",   0.0f,   100.0f,    45.0f, 0, "Texture",    nullptr,            0,  true, false, false, 1.00f, false, false},
    {"analog",           "Output Stage",       "%",   0.0f,   100.0f,    15.0f, 0, "Texture",    nullptr,            0,  true, false, false, 1.00f, false, false},
    {"hpf",              "Input HPF",          "Hz", 20.0f,   600.0f,    75.0f, 0, "Tone",       nullptr,            0,  true, false, false, 0.35f, false, false},
    {"lpf",              "Output LPF",         "Hz", 1800.0f, 20000.0f, 15000.0f, 0, "Tone",     nullptr,            0,  true, false, false, 0.35f, false, false},
    {"width",            "Stereo Width",       "%",   0.0f,   200.0f,   100.0f, 0, "Balance",    nullptr,            0,  true, false, false, 1.00f, false, false},
    {"duck",             "Clarity Unmask",     "%",   0.0f,   100.0f,     0.0f, 0, "Clarity",    nullptr,            0,  true, false, false, 1.00f, false, false},
    {"freeze",           "Freeze",             "",    0.0f,     1.0f,     0.0f, 2, "Time",       kFreezeNames,       2,  true, false, false, 1.00f, false, false},
    {"mix",              "Mix",                "%",   0.0f,   100.0f,    32.0f, 0, "Balance",    nullptr,            0,  true, false, false, 1.00f, false, false},

    {"in_gain",          "Input Gain",         "dB", -24.0f,   24.0f,     0.0f, 0, "Output",     nullptr,            0,  true, false, false, 1.00f, false, false},
    {"out_gain",         "Output Gain",        "dB", -24.0f,   24.0f,     0.0f, 0, "Output",     nullptr,            0,  true, false, false, 1.00f, false, false},
    {"delta_mode",       "Delta Monitor",      "",    0.0f,     1.0f,     0.0f, 2, "Output",     kOffOnNames,        2,  true, false, false, 1.00f, false, false},
    {"auto_gain",        "Auto-Gain",          "",    0.0f,     1.0f,     0.0f, 2, "Output",     kAutoGainNames,     2,  true, false, false, 1.00f, false, false},
    {"safety_limiter",   "Safety Ceiling",     "",    0.0f,     3.0f,     2.0f, 4, "Output",     kSafetyLimNames,    4,  true, false, false, 1.00f, false, false},
    {"band_solo",        "Post Band Solo",     "",    0.0f,     3.0f,     0.0f, 4, "Output",     kBandSoloNames,     4,  true, false, false, 1.00f, false, false},
    {"sub_anchor",       "Sub-Bass Anchor",    "",    0.0f,     3.0f,     0.0f, 4, "Spatial",    kSubAnchorNames,    4,  true, false, false, 1.00f, false, false},
    {"sub_anchor_hz",    "Anchor Crossover",   "Hz", 40.0f,   250.0f,   110.0f, 0, "Spatial",    nullptr,            0,  true, false, false, 0.50f, false, false},
    {"freeze_overdub",   "Freeze Overdub",     "%",   0.0f,   100.0f,     0.0f, 0, "Time",       nullptr,            0,  true, false, false, 1.00f, false, false},
    {"eco_mode",         "Eco Mode",           "",    0.0f,     1.0f,     0.0f, 2, "Output",     kEcoNames,          2,  true, false, false, 1.00f, false, false},

    {"cortical_mode",    "Cortical Mode",      "",    0.0f,     1.0f,     1.0f, 2, "Clarity",    kCorticalModeNames, 2,  true, false, false, 1.00f, false, false},
    {"cortical_vocal",   "Vocal Protect",      "%",   0.0f,   100.0f,    35.0f, 0, "Clarity",    nullptr,            0,  true, false, false, 1.00f, false, false},
    {"cortical_release", "Clarity Release",    "ms", 30.0f,   450.0f,   140.0f, 0, "Clarity",    nullptr,            0,  true, false, false, 0.50f, false, false},
    {"cortical_sc",      "Unmask Key",         "",    0.0f,     1.0f,     0.0f, 2, "Clarity",    kCorticalScNames,   2,  true, false, false, 1.00f, false, false},

    {"stage_pan",        "Stage Pan",          "%", -100.0f,  100.0f,     0.0f, 0, "Atmosphere", nullptr,            0,  true, false, false, 1.00f, false, false},
    {"air_temp_c",       "Air Temperature",    "C",  -10.0f,   45.0f,    20.0f, 0, "Atmosphere", nullptr,            0,  true, false, false, 1.00f, false, false},
    {"air_humidity",     "Air Humidity",       "%",   5.0f,   100.0f,    50.0f, 0, "Atmosphere", nullptr,            0,  true, false, false, 1.00f, false, false},
    {"drr_link",         "DRR Distance Link",  "",    0.0f,     1.0f,     0.0f, 2, "Atmosphere", kDrrLinkNames,      2,  true, false, false, 1.00f, false, false},

    {"asw_width",        "Early ASW Width",    "%",   0.0f,   200.0f,   100.0f, 0, "Spatial",    nullptr,            0,  true, false, false, 1.00f, false, false},
    {"lev_envelop",      "Late LEV Envelop",   "%",   0.0f,   100.0f,     0.0f, 0, "Spatial",    nullptr,            0,  true, false, false, 1.00f, false, false},
    {"pinna_elev",       "Pinna Elevation",    "%",   0.0f,   100.0f,     0.0f, 0, "Spatial",    nullptr,            0,  true, false, false, 1.00f, false, false},

    {"coupled_space",    "Coupled Room",       "",    0.0f,     4.0f,     1.0f, 5, "Coupled",    kSpaceNames,        5,  true, false, false, 1.00f, false, false},
    {"coupled_aperture", "Door Aperture",      "%",   0.0f,   100.0f,     0.0f, 0, "Coupled",    nullptr,            0,  true, false, false, 1.00f, false, false},
    {"coupled_mode",     "Aperture Routing",   "",    0.0f,     1.0f,     0.0f, 2, "Coupled",    kCoupledModeNames,  2,  true, false, false, 1.00f, false, false},

    {"symp_amount",      "Sympathetic Bloom",  "%",   0.0f,   100.0f,     0.0f, 0, "Harmonic",   nullptr,            0,  true, false, false, 1.00f, false, false},
    {"symp_mode",        "Resonator Tune",     "",    0.0f,     1.0f,     0.0f, 2, "Harmonic",   kSympModeNames,     2,  true, false, false, 1.00f, false, false},
    {"symp_key",         "Key Root",           "",    0.0f,    11.0f,     0.0f,12, "Harmonic",   kKeyNames,         12,  true, false, false, 1.00f, false, false},
    {"symp_scale",       "Harmonic Scale",     "",    0.0f,     4.0f,     0.0f, 5, "Harmonic",   kScaleNames,        5,  true, false, false, 1.00f, false, false},
    {"shimmer_amt",      "Octave Shimmer",     "%",   0.0f,   100.0f,     0.0f, 0, "Harmonic",   nullptr,            0,  true, false, false, 1.00f, false, false},

    {"trans_to_er",      "Transient -> ER",    "%", -100.0f,  100.0f,     0.0f, 0, "Clarity",    nullptr,            0,  true, false, false, 1.00f, false, false},
    {"trans_to_late",    "Transient -> Late",  "%", -100.0f,  100.0f,     0.0f, 0, "Clarity",    nullptr,            0,  true, false, false, 1.00f, false, false},
    {"send_deess",       "Send De-Esser",      "%",   0.0f,   100.0f,     0.0f, 0, "Clarity",    nullptr,            0,  true, false, false, 1.00f, false, false},

    {"tempo_sync",       "Tempo Decay Sync",   "",    0.0f,     2.0f,     0.0f, 3, "Rhythm",     kTempoSyncNames,    3,  true, false, false, 1.00f, false, false},
    {"sync_predelay",    "Pre-Delay Sync",     "",    0.0f,     9.0f,     0.0f,10, "Rhythm",     kSyncDivNames,     10,  true, false, false, 1.00f, false, false},
    {"tail_shape",       "Tail Groove Shape",  "",    0.0f,     4.0f,     0.0f, 5, "Rhythm",     kTailShapeNames,    5,  true, false, false, 1.00f, false, false},
    {"tail_rhythm_amt",  "Tail Groove Depth",  "%",   0.0f,   100.0f,     0.0f, 0, "Rhythm",     nullptr,            0,  true, false, false, 1.00f, false, false},

    {"macro_space",      "Macro Space",        "%",   0.0f,   100.0f,    50.0f, 0, "Perform",    nullptr,            0,  true, false, false, 1.00f, false, false},
    {"macro_clarity",    "Macro Clarity",      "%",   0.0f,   100.0f,    50.0f, 0, "Perform",    nullptr,            0,  true, false, false, 1.00f, false, false},
    {"macro_motion",     "Macro Motion",       "%",   0.0f,   100.0f,    50.0f, 0, "Perform",    nullptr,            0,  true, false, false, 1.00f, false, false},
    {"macro_color",      "Macro Color",        "%",   0.0f,   100.0f,    50.0f, 0, "Perform",    nullptr,            0,  true, false, false, 1.00f, false, false},
    {"perf_pad",         "Punch Pad",          "",    0.0f,     4.0f,     0.0f, 5, "Perform",    kPerfPadNames,      5,  true, false, false, 1.00f, false, false},
    {"ab_morph",         "A/B Morph",          "%",   0.0f,   100.0f,     0.0f, 0, "Perform",    nullptr,            0,  true, false, false, 1.00f, false, false}
};

} // namespace vibreit

struct SonoreDsp {
    vibreit::ReverbEngineRouter router;
    sonore::TransportInfo transport{};
    double sr = 48000.0;
    float lastDecay = 2.2f;

    void prepare(const sonore::ProcessSpec& spec) {
        sr = spec.sampleRate > 8000.0 ? spec.sampleRate : 48000.0;
        router.prepare(sr, static_cast<int>(spec.maximumBlockSize));
    }

    void reset() {
        router.reset();
    }

    void setTransport(const sonore::TransportInfo& info) {
        transport = info;
    }

    int latencySamples() const { return 0; }

    int tailSamples() const {
        const float rt = router.telemetry().rt60.load(std::memory_order_relaxed);
        const float sec = std::clamp(rt > 0.1f ? rt : lastDecay, 0.25f, 25.0f);
        return static_cast<int>(sec * static_cast<float>(sr));
    }

    float gainReduction() const { return router.gainReductionDb(); }

    void saveState(sonore::StateBag& /*bag*/) const {}
    void loadState(const sonore::StateBag& /*bag*/) {}
    bool consumeStateDirty() { return false; }

    float detectedHz() const { return router.telemetry().detectedHz.load(std::memory_order_relaxed); }
    float detectedConfidence() const { return router.telemetry().detectedConf.load(std::memory_order_relaxed); }
    int detectedNote() const {
        const float n = router.telemetry().detectedNote.load(std::memory_order_relaxed);
        return n >= 0.0f ? static_cast<int>(std::lround(n)) : -1;
    }
    float stereoCorrelation() const { return router.telemetry().stereoCorr.load(std::memory_order_relaxed); }
    float rt60Estimate() const { return router.telemetry().rt60.load(std::memory_order_relaxed); }
    float edtEstimate() const { return router.telemetry().edt.load(std::memory_order_relaxed); }
    float c80Estimate() const { return router.telemetry().c80.load(std::memory_order_relaxed); }
    float d50Estimate() const { return router.telemetry().d50.load(std::memory_order_relaxed); }
    float iaccEstimate() const { return router.telemetry().iacc.load(std::memory_order_relaxed); }

    void waitForErWorker() { router.waitForErWorker(); }

    void process(sonore::AudioBlock<float>& io,
                 sonore::AudioBlock<float>& sidechain,
                 const float* p) {
        sonore::ScopedNoDenormals noDenormals;
        if (p) lastDecay = p[vibreit::kDecay];
        router.process(io, sidechain, p, transport);
    }

    void process(sonore::ProcessContext& ctx, const float* p) {
        sonore::ScopedNoDenormals noDenormals;
        if (p) lastDecay = p[vibreit::kDecay];
        router.process(ctx.main, ctx.sidechain, p, transport);
    }
};
