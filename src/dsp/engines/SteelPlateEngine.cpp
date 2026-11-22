#include "../FaustBridge.h"
#include "../KirchhoffSteelModal.h"
#include <algorithm>
#include <cmath>
#include <mutex>
#include <vector>

#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4100 4189 4244 4305 4458)
#endif
#include "SteelPlateDsp.h"
#if defined(_MSC_VER)
#pragma warning(pop)
#endif

namespace vibreit {

namespace {

struct BiquadState {
    float b0 = 1.0f, b1 = 0.0f, b2 = 0.0f, a1 = 0.0f, a2 = 0.0f;
    float z1 = 0.0f, z2 = 0.0f;

    void reset() { z1 = 0.0f; z2 = 0.0f; }

    inline float tick(float x) {
        const float y = b0 * x + z1;
        z1 = b1 * x - a1 * y + z2;
        z2 = b2 * x - a2 * y;
        return y;
    }

    void setButterworthLp(float fc, float fs) {
        const float w0 = 2.0f * 3.14159265358979323846f * std::clamp(fc, 40.0f, 0.44f * fs) / fs;
        const float c = std::cos(w0);
        const float s = std::sin(w0);
        const float alpha = s * 0.7071067811865475f; // Q = 1/sqrt(2)
        const float invA0 = 1.0f / (1.0f + alpha);
        b0 = (1.0f - c) * 0.5f * invA0;
        b1 = (1.0f - c) * invA0;
        b2 = b0;
        a1 = (-2.0f * c) * invA0;
        a2 = (1.0f - alpha) * invA0;
    }

    void setButterworthHp(float fc, float fs) {
        const float w0 = 2.0f * 3.14159265358979323846f * std::clamp(fc, 40.0f, 0.44f * fs) / fs;
        const float c = std::cos(w0);
        const float s = std::sin(w0);
        const float alpha = s * 0.7071067811865475f;
        const float invA0 = 1.0f / (1.0f + alpha);
        b0 = (1.0f + c) * 0.5f * invA0;
        b1 = -(1.0f + c) * invA0;
        b2 = b0;
        a1 = (-2.0f * c) * invA0;
        a2 = (1.0f - alpha) * invA0;
    }
};

/**
 * Hybrid Flagship Steel Plate Engine:
 *  - Below ~820 Hz (LR4 crossover): 48-mode AVX2 Kirchhoff-Love rectangular steel eigenmodes
 *    plus low-end continuity into the dispersive scattering tank.
 *  - Above ~820 Hz: 16-stage Kirchhoff flexural dispersion cascade + Figure-8 allpass tank.
 */
class HybridSteelPlateEngine final : public IReverbEngine {
public:
    void init(int sampleRate, int maxBlockSize) override {
        sampleRate_ = (std::max)(8000, sampleRate);
        maxBlockSize_ = (std::max)(16, maxBlockSize);

        modalBank_.init(sampleRate_);
        hfTank_.init(sampleRate_, maxBlockSize_);

        const float fc = 820.0f;
        const float fs = static_cast<float>(sampleRate_);
        for (int ch = 0; ch < 2; ++ch) {
            lp1_[ch].setButterworthLp(fc, fs);
            lp2_[ch].setButterworthLp(fc, fs);
            hp1_[ch].setButterworthHp(fc, fs);
            hp2_[ch].setButterworthHp(fc, fs);
        }

        lfL_.assign(static_cast<size_t>(maxBlockSize_), 0.0f);
        lfR_.assign(static_cast<size_t>(maxBlockSize_), 0.0f);
        tankInL_.assign(static_cast<size_t>(maxBlockSize_), 0.0f);
        tankInR_.assign(static_cast<size_t>(maxBlockSize_), 0.0f);
        modOutL_.assign(static_cast<size_t>(maxBlockSize_), 0.0f);
        modOutR_.assign(static_cast<size_t>(maxBlockSize_), 0.0f);
        tankOutL_.assign(static_cast<size_t>(maxBlockSize_), 0.0f);
        tankOutR_.assign(static_cast<size_t>(maxBlockSize_), 0.0f);
        clear();
    }

    void clear() override {
        modalBank_.clear();
        hfTank_.clear();
        for (int ch = 0; ch < 2; ++ch) {
            lp1_[ch].reset();
            lp2_[ch].reset();
            hp1_[ch].reset();
            hp2_[ch].reset();
        }
    }

    void setParams(const EngineParams& params) override {
        modalBank_.setParams(params.size, params.decay, params.dampSub,
                             params.dampLmid, params.character, params.freeze,
                             params.overdub);
        hfTank_.setParams(params);
    }

    void process(int numSamples, const float* inL, const float* inR,
                 float* outL, float* outR) override {
        if (numSamples <= 0) return;

        int done = 0;
        while (done < numSamples) {
            const int n = (std::min)(numSamples - done, maxBlockSize_);

            for (int i = 0; i < n; ++i) {
                const float xL = inL[done + i];
                const float xR = inR[done + i];
                const float lowL = lp2_[0].tick(lp1_[0].tick(xL));
                const float lowR = lp2_[1].tick(lp1_[1].tick(xR));
                const float hiL = hp2_[0].tick(hp1_[0].tick(xL));
                const float hiR = hp2_[1].tick(hp1_[1].tick(xR));

                lfL_[i] = lowL;
                lfR_[i] = lowR;
                // Tank receives full HF plus 45% LF body so LF modal onset blends seamlessly into tail
                tankInL_[i] = hiL + 0.45f * lowL;
                tankInR_[i] = hiR + 0.45f * lowR;
            }

            modalBank_.process(n, lfL_.data(), lfR_.data(), modOutL_.data(), modOutR_.data());
            hfTank_.process(n, tankInL_.data(), tankInR_.data(), tankOutL_.data(), tankOutR_.data());

            for (int i = 0; i < n; ++i) {
                outL[done + i] = tankOutL_[i] + 0.85f * modOutL_[i];
                outR[done + i] = tankOutR_[i] + 0.85f * modOutR_[i];
            }

            done += n;
        }
    }

private:
    int sampleRate_ = 48000;
    int maxBlockSize_ = 512;

    KirchhoffSteelModal modalBank_;
    FaustEngineWrapper<SteelPlateDsp> hfTank_;

    BiquadState lp1_[2], lp2_[2], hp1_[2], hp2_[2];
    std::vector<float> lfL_, lfR_, tankInL_, tankInR_, modOutL_, modOutR_, tankOutL_, tankOutR_;
};

} // namespace

std::unique_ptr<IReverbEngine> createSteelPlateEngine() {
    return std::make_unique<HybridSteelPlateEngine>();
}

} // namespace vibreit
