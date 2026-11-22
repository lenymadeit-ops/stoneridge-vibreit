#pragma once

#include <cstring>
#include <memory>
#include <mutex>
#include <string>

#include "IReverbEngine.h"

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif

#if defined(_WIN32) && !defined(RESTRICT)
#define VIBREIT_BRIDGE_RESTRICT __restrict
#elif defined(RESTRICT)
#define VIBREIT_BRIDGE_RESTRICT RESTRICT
#else
#define VIBREIT_BRIDGE_RESTRICT __restrict__
#endif

struct Soundfile;

struct Meta {
    virtual ~Meta() = default;
    virtual void declare(const char* key, const char* value) = 0;
};

struct UI {
    virtual ~UI() = default;
    virtual void openTabBox(const char* label) = 0;
    virtual void openHorizontalBox(const char* label) = 0;
    virtual void openVerticalBox(const char* label) = 0;
    virtual void closeBox() = 0;

    virtual void addButton(const char* label, FAUSTFLOAT* zone) = 0;
    virtual void addCheckButton(const char* label, FAUSTFLOAT* zone) = 0;
    virtual void addVerticalSlider(const char* label, FAUSTFLOAT* zone, FAUSTFLOAT init,
                                   FAUSTFLOAT min, FAUSTFLOAT max, FAUSTFLOAT step) = 0;
    virtual void addHorizontalSlider(const char* label, FAUSTFLOAT* zone, FAUSTFLOAT init,
                                     FAUSTFLOAT min, FAUSTFLOAT max, FAUSTFLOAT step) = 0;
    virtual void addNumEntry(const char* label, FAUSTFLOAT* zone, FAUSTFLOAT init,
                             FAUSTFLOAT min, FAUSTFLOAT max, FAUSTFLOAT step) = 0;

    virtual void addHorizontalBargraph(const char* label, FAUSTFLOAT* zone,
                                       FAUSTFLOAT min, FAUSTFLOAT max) = 0;
    virtual void addVerticalBargraph(const char* label, FAUSTFLOAT* zone,
                                     FAUSTFLOAT min, FAUSTFLOAT max) = 0;
    virtual void addSoundfile(const char* label, const char* filename, Soundfile** sf_zone) = 0;
    virtual void declare(FAUSTFLOAT* zone, const char* key, const char* val) = 0;
};

class dsp {
public:
    virtual ~dsp() = default;
    virtual int getNumInputs() = 0;
    virtual int getNumOutputs() = 0;
    virtual void buildUserInterface(UI* ui_interface) = 0;
    virtual int getSampleRate() = 0;
    virtual void init(int sample_rate) = 0;
    virtual void instanceInit(int sample_rate) = 0;
    virtual void instanceConstants(int sample_rate) = 0;
    virtual void instanceResetUserInterface() = 0;
    virtual void instanceClear() = 0;
    virtual dsp* clone() = 0;
    virtual void metadata(Meta* m) = 0;
    virtual void compute(int count, FAUSTFLOAT** VIBREIT_BRIDGE_RESTRICT inputs,
                         FAUSTFLOAT** VIBREIT_BRIDGE_RESTRICT outputs) = 0;
};

namespace vibreit {

/**
 * Captures raw FAUSTFLOAT* zone pointers once during init(), so audio-thread
 * parameter updates are direct float writes with zero string lookups or allocations.
 */
class ZoneBindingUI final : public UI {
public:
    FAUSTFLOAT* size = nullptr;
    FAUSTFLOAT* decay = nullptr;
    FAUSTFLOAT* diffusion = nullptr;
    FAUSTFLOAT* dampSub = nullptr;
    FAUSTFLOAT* dampLmid = nullptr;
    FAUSTFLOAT* dampHmid = nullptr;
    FAUSTFLOAT* dampAir = nullptr;
    FAUSTFLOAT* modDepth = nullptr;
    FAUSTFLOAT* modRate = nullptr;
    FAUSTFLOAT* character = nullptr;
    FAUSTFLOAT* freeze = nullptr;
    FAUSTFLOAT* overdub = nullptr;

    void apply(const EngineParams& p) const {
        if (size)      *size      = p.size;
        if (decay)     *decay     = p.decay;
        if (diffusion) *diffusion = p.diffusion;
        if (dampSub)   *dampSub   = p.dampSub;
        if (dampLmid)  *dampLmid  = p.dampLmid;
        if (dampHmid)  *dampHmid  = p.dampHmid;
        if (dampAir)   *dampAir   = p.dampAir;
        if (modDepth)  *modDepth  = p.modDepth;
        if (modRate)   *modRate   = p.modRate;
        if (character) *character = p.character;
        if (freeze)    *freeze    = p.freeze;
        if (overdub)   *overdub   = p.overdub;
    }

    void openTabBox(const char*) override {}
    void openHorizontalBox(const char*) override {}
    void openVerticalBox(const char*) override {}
    void closeBox() override {}
    void addButton(const char* l, FAUSTFLOAT* z) override { bind(l, z); }
    void addCheckButton(const char* l, FAUSTFLOAT* z) override { bind(l, z); }
    void addVerticalSlider(const char* l, FAUSTFLOAT* z, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) override { bind(l, z); }
    void addHorizontalSlider(const char* l, FAUSTFLOAT* z, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) override { bind(l, z); }
    void addNumEntry(const char* l, FAUSTFLOAT* z, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) override { bind(l, z); }
    void addHorizontalBargraph(const char*, FAUSTFLOAT*, FAUSTFLOAT, FAUSTFLOAT) override {}
    void addVerticalBargraph(const char*, FAUSTFLOAT*, FAUSTFLOAT, FAUSTFLOAT) override {}
    void addSoundfile(const char*, const char*, Soundfile**) override {}
    void declare(FAUSTFLOAT*, const char*, const char*) override {}

private:
    void bind(const char* label, FAUSTFLOAT* zone) {
        if (!label || !zone) return;
        if      (std::strcmp(label, "size") == 0)       size = zone;
        else if (std::strcmp(label, "decay") == 0)      decay = zone;
        else if (std::strcmp(label, "diffusion") == 0)  diffusion = zone;
        else if (std::strcmp(label, "damp_sub") == 0)   dampSub = zone;
        else if (std::strcmp(label, "damp_lmid") == 0)  dampLmid = zone;
        else if (std::strcmp(label, "damp_hmid") == 0)  dampHmid = zone;
        else if (std::strcmp(label, "damp_air") == 0)   dampAir = zone;
        else if (std::strcmp(label, "mod_depth") == 0)  modDepth = zone;
        else if (std::strcmp(label, "mod_rate") == 0)   modRate = zone;
        else if (std::strcmp(label, "character") == 0)  character = zone;
        else if (std::strcmp(label, "freeze") == 0)     freeze = zone;
        else if (std::strcmp(label, "overdub") == 0)    overdub = zone;
    }
};

/** Helper template wrapping a heap-allocated Faust DSP class into IReverbEngine. */
template <typename FaustDspT>
class FaustEngineWrapper final : public IReverbEngine {
public:
    void init(int sampleRate, int /*maxBlockSize*/) override {
        if (!dsp_) {
            dsp_ = std::make_unique<FaustDspT>();
            dsp_->buildUserInterface(&zones_);
        }
        static std::once_flag classInitFlag;
        std::call_once(classInitFlag, [sampleRate]() {
            FaustDspT::classInit(sampleRate);
        });
        dsp_->instanceInit(sampleRate);
        zones_.apply(lastParams_);
    }

    void clear() override {
        if (dsp_) dsp_->instanceClear();
    }

    void setParams(const EngineParams& params) override {
        lastParams_ = params;
        zones_.apply(params);
    }

    void process(int numSamples, const float* inL, const float* inR,
                 float* outL, float* outR) override {
        if (!dsp_ || numSamples <= 0) return;
        FAUSTFLOAT* inputs[2] = { const_cast<float*>(inL), const_cast<float*>(inR) };
        FAUSTFLOAT* outputs[2] = { outL, outR };
        dsp_->compute(numSamples, inputs, outputs);
    }

private:
    std::unique_ptr<FaustDspT> dsp_;
    ZoneBindingUI zones_;
    EngineParams lastParams_;
};

std::unique_ptr<IReverbEngine> createShoeboxHallEngine();
std::unique_ptr<IReverbEngine> createStudioChamberEngine();
std::unique_ptr<IReverbEngine> createSteelPlateEngine();
std::unique_ptr<IReverbEngine> createSpringTankEngine();
std::unique_ptr<IReverbEngine> createCathedralTankEngine();

} // namespace vibreit
