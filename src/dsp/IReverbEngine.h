#pragma once

namespace vibreit {

enum class SpaceType : int {
    ShoeboxHall = 0,
    StudioChamber = 1,
    SteelPlate = 2,
    SpringTank = 3,
    CathedralTank = 4,
    Count = 5
};

enum class MicArrayType : int {
    DeccaTree = 0,
    ORTF = 1,
    Blumlein = 2,
    Count = 3
};

struct EngineParams {
    float size = 100.0f;       // 25 .. 200 %
    float decay = 2.2f;        // 0.15 .. 25.0 s
    float diffusion = 80.0f;   // 0 .. 100 %
    float dampSub = 1.10f;     // 0.3 .. 2.0 x
    float dampLmid = 1.05f;    // 0.4 .. 1.8 x
    float dampHmid = 0.85f;    // 0.3 .. 1.5 x
    float dampAir = 7500.0f;   // 1200 .. 18000 Hz
    float modDepth = 18.0f;    // 0 .. 100 %
    float modRate = 0.40f;     // 0.05 .. 4.0 Hz
    float character = 45.0f;   // 0 .. 100 %
    float freeze = 0.0f;       // 0 or 1
    float overdub = 0.0f;      // 0 .. 1 (freeze sound-on-sound layer)
};

class IReverbEngine {
public:
    virtual ~IReverbEngine() = default;

    virtual void init(int sampleRate, int maxBlockSize) = 0;
    virtual void clear() = 0;
    virtual void setParams(const EngineParams& params) = 0;
    virtual void process(int numSamples, const float* inL, const float* inR,
                         float* outL, float* outR) = 0;
};

} // namespace vibreit
