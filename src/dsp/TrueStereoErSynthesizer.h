#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

#include "IReverbEngine.h"
#include "VibreitAcoustics.h"

namespace vibreit {

struct ErSpecKey {
    int space = 0;
    int micArray = 0;
    int sizeQ = 100;       // 25..200 (%)
    int distanceQ = 40;    // 0..100 (%)
    int diffusionQ = 80;   // 0..100 (%)
    int characterQ = 45;   // 0..100 (%)
    int dampAirQ = 7500;   // steps of 50 Hz (1200..18000)
    int stagePanQ = 0;     // -100..100 in steps of 4
    int tempQ = 20;        // -10..45 C in steps of 5
    int humQ = 50;         // 5..100 % in steps of 5

    static ErSpecKey fromParams(const float* p) {
        ErSpecKey k;
        k.space = std::clamp(static_cast<int>(std::lround(p[0])), 0, 4);
        k.sizeQ = std::clamp(static_cast<int>(std::lround(p[1])), 25, 200);
        k.distanceQ = std::clamp(static_cast<int>(std::lround(p[4])), 0, 100);
        k.micArray = std::clamp(static_cast<int>(std::lround(p[5])), 0, 2);
        k.diffusionQ = std::clamp(static_cast<int>(std::lround(p[7])), 0, 100);
        k.dampAirQ = std::clamp(static_cast<int>(std::lround(p[11] / 50.0f)) * 50, 1200, 18000);
        k.characterQ = std::clamp(static_cast<int>(std::lround(p[14])), 0, 100);
        k.stagePanQ = std::clamp(static_cast<int>(std::lround(p[36] / 4.0f)) * 4, -100, 100);
        k.tempQ = std::clamp(static_cast<int>(std::lround(p[37] / 5.0f)) * 5, -10, 45);
        k.humQ = std::clamp(static_cast<int>(std::lround(p[38] / 5.0f)) * 5, 5, 100);
        return k;
    }

    bool operator==(const ErSpecKey& o) const {
        return space == o.space && micArray == o.micArray && sizeQ == o.sizeQ &&
               distanceQ == o.distanceQ && diffusionQ == o.diffusionQ &&
               characterQ == o.characterQ && dampAirQ == o.dampAirQ &&
               stagePanQ == o.stagePanQ && tempQ == o.tempQ && humQ == o.humQ;
    }
    bool operator!=(const ErSpecKey& o) const { return !(*this == o); }
};

struct ErTapPoint {
    float timeMs = 0.0f;
    float amp = 0.0f;
    float pan = 0.0f;
};

/**
 * Fixed-capacity, zero-allocation True-Stereo (LL, LR, RL, RR) 3D Image-Source
 * Early Reflection Tap Table. Computed entirely in stack/fixed arrays with zero
 * heap allocations so parameter sweeps during real-time processing are 100% RT-safe.
 */
struct TrueStereoTapTable {
    static constexpr int kNumTaps = 28;
    int countFromL = 0;
    int countFromR = 0;
    std::array<int, kNumTaps> delayL_LL{};
    std::array<int, kNumTaps> delayL_LR{};
    std::array<float, kNumTaps> gainLL{};
    std::array<float, kNumTaps> gainLR{};

    std::array<int, kNumTaps> delayR_RL{};
    std::array<int, kNumTaps> delayR_RR{};
    std::array<float, kNumTaps> gainRL{};
    std::array<float, kNumTaps> gainRR{};

    float airLpAlpha = 0.65f;
};

class TrueStereoErSynthesizer {
public:
    static constexpr float kPi = 3.14159265358979323846f;

    static void computeEchogramSummary(const ErSpecKey& key, ErTapPoint* outTaps, int maxTaps) {
        if (!outTaps || maxTaps <= 0) return;
        const float sizeScale = std::clamp(static_cast<float>(key.sizeQ) * 0.01f, 0.25f, 2.0f);
        const float distNorm = std::clamp(static_cast<float>(key.distanceQ) * 0.01f, 0.0f, 1.0f);
        const float panNorm = std::clamp(static_cast<float>(key.stagePanQ) * 0.01f, -1.0f, 1.0f);
        const float c = Iso9613Atmosphere::speedOfSound(static_cast<float>(key.tempQ));

        const float baseTimes[8] = {4.8f, 9.2f, 14.5f, 21.0f, 29.4f, 38.2f, 48.0f, 61.5f};
        const float baseAmps[8] = {0.92f, 0.78f, 0.66f, 0.54f, 0.44f, 0.35f, 0.27f, 0.20f};
        const float basePans[8] = {-0.75f, 0.70f, -0.35f, 0.48f, -0.82f, 0.85f, -0.40f, 0.38f};
        const float speedRatio = 343.2f / c;
        const int count = (std::min)(8, maxTaps);
        for (int i = 0; i < count; ++i) {
            outTaps[i].timeMs = baseTimes[i] * sizeScale * speedRatio * (0.75f + 0.45f * distNorm);
            outTaps[i].amp = baseAmps[i] * (0.85f + 0.15f * (1.0f - distNorm));
            outTaps[i].pan = std::clamp(basePans[i] * 0.75f + panNorm * 0.55f, -1.0f, 1.0f);
        }
    }

    /** [RT-safe] Builds a 4-channel True-Stereo 3D Image-Source tap table with zero heap allocations. */
    static void buildTapTable(const ErSpecKey& key, double sampleRate, int maxDelaySamples,
                              TrueStereoTapTable& out) noexcept {
        const float sr = static_cast<float>(sampleRate > 8000.0 ? sampleRate : 48000.0);
        const SpaceType space = static_cast<SpaceType>(key.space);
        const MicArrayType mic = static_cast<MicArrayType>(key.micArray);
        const float sizeScale = std::clamp(static_cast<float>(key.sizeQ) * 0.01f, 0.25f, 2.0f);
        const float distNorm = std::clamp(static_cast<float>(key.distanceQ) * 0.01f, 0.0f, 1.0f);
        const float diffNorm = std::clamp(static_cast<float>(key.diffusionQ) * 0.01f, 0.0f, 1.0f);
        const float charNorm = std::clamp(static_cast<float>(key.characterQ) * 0.01f, 0.0f, 1.0f);
        const float panNorm = std::clamp(static_cast<float>(key.stagePanQ) * 0.01f, -1.0f, 1.0f);
        const float airScale = Iso9613Atmosphere::airCutoffScale(static_cast<float>(key.tempQ),
                                                                 static_cast<float>(key.humQ));
        const float airHz = static_cast<float>(key.dampAirQ) * airScale;
        const float fc = std::clamp(airHz * (1.15f - 0.35f * distNorm), 900.0f, 0.45f * sr);
        out.airLpAlpha = 1.0f - std::exp(-2.0f * kPi * fc / sr);

        struct Vec3 { float x, y, z; };
        Vec3 dims{22.0f, 14.2f, 11.6f};
        float wallRefl = 0.85f, floorRefl = 0.62f, ceilRefl = 0.82f;

        switch (space) {
            case SpaceType::ShoeboxHall:
                dims = {22.4f * sizeScale, 14.3f * sizeScale, 11.7f * sizeScale};
                wallRefl = 0.85f; floorRefl = 0.60f; ceilRefl = 0.82f;
                break;
            case SpaceType::StudioChamber:
                dims = {7.6f * sizeScale, 5.3f * sizeScale, 4.1f * sizeScale};
                wallRefl = 0.90f; floorRefl = 0.88f; ceilRefl = 0.86f;
                break;
            case SpaceType::SteelPlate:
                dims = {4.2f * sizeScale, 2.3f * sizeScale, 1.4f * sizeScale};
                wallRefl = 0.88f - 0.30f * charNorm;
                floorRefl = 0.84f - 0.28f * charNorm;
                ceilRefl = 0.86f - 0.28f * charNorm;
                break;
            case SpaceType::SpringTank:
                dims = {3.2f * sizeScale, 1.9f * sizeScale, 1.5f * sizeScale};
                wallRefl = 0.66f + 0.14f * charNorm;
                floorRefl = 0.60f; ceilRefl = 0.64f;
                break;
            case SpaceType::CathedralTank:
            default:
                dims = {44.0f * sizeScale, 21.5f * sizeScale, 26.8f * sizeScale};
                wallRefl = 0.91f; floorRefl = 0.78f; ceilRefl = 0.89f;
                break;
        }

        const Vec3 listener{dims.x * 0.485f, dims.y * (0.34f + 0.36f * distNorm), dims.z * 0.31f};
        const float srcSpan = dims.x * (0.12f + 0.08f * (1.0f - distNorm));
        const float srcCenter = dims.x * (0.5f + 0.24f * panNorm);
        const Vec3 srcL{std::clamp(srcCenter - srcSpan, 0.1f * dims.x, 0.9f * dims.x), dims.y * 0.17f, dims.z * 0.29f};
        const Vec3 srcR{std::clamp(srcCenter + srcSpan, 0.1f * dims.x, 0.9f * dims.x), dims.y * 0.17f, dims.z * 0.29f};

        float micSpacing = 0.17f, capsuleAngleRad = 55.0f * (kPi / 180.0f), cardioidOrder = 0.5f;
        if (mic == MicArrayType::DeccaTree) {
            micSpacing = 1.65f; capsuleAngleRad = 22.0f * (kPi / 180.0f); cardioidOrder = 0.10f;
        } else if (mic == MicArrayType::ORTF) {
            micSpacing = 0.17f; capsuleAngleRad = 55.0f * (kPi / 180.0f); cardioidOrder = 0.50f;
        } else {
            micSpacing = 0.02f; capsuleAngleRad = 45.0f * (kPi / 180.0f); cardioidOrder = 1.0f;
        }

        const Vec3 micPosL{listener.x - 0.5f * micSpacing, listener.y, listener.z};
        const Vec3 micPosR{listener.x + 0.5f * micSpacing, listener.y, listener.z};
        const Vec3 dirMicL{-std::sin(capsuleAngleRad), -std::cos(capsuleAngleRad), 0.0f};
        const Vec3 dirMicR{std::sin(capsuleAngleRad), -std::cos(capsuleAngleRad), 0.0f};

        const float airSpeed = Iso9613Atmosphere::speedOfSound(static_cast<float>(key.tempQ));
        const float effectiveSpeed =
            (space == SpaceType::SteelPlate || space == SpaceType::SpringTank) ? 460.0f : airSpeed;

        // 28 curated 1st, 2nd, and 3rd order 3D image-source lattice indices (nx, ny, nz)
        static constexpr int kLattice[TrueStereoTapTable::kNumTaps][3] = {
            {-1, 0, 0}, {1, 0, 0}, {0, -1, 0}, {0, 1, 0}, {0, 0, -1}, {0, 0, 1},
            {-1, -1, 0}, {1, -1, 0}, {-1, 1, 0}, {1, 1, 0}, {-1, 0, 1}, {1, 0, 1},
            {0, -1, 1}, {0, 1, 1}, {-2, 0, 0}, {2, 0, 0}, {0, -2, 0}, {0, 2, 0},
            {-1, -1, 1}, {1, -1, 1}, {-1, 1, 1}, {1, 1, 1}, {-2, -1, 0}, {2, -1, 0},
            {-1, -2, 0}, {1, -2, 0}, {-2, 1, 1}, {2, -1, 1}
        };

        const int safeMax = (std::max)(64, maxDelaySamples - 4);

        auto solveSource = [&](const Vec3& src, uint32_t seed,
                               std::array<int, TrueStereoTapTable::kNumTaps>& dOutL,
                               std::array<int, TrueStereoTapTable::kNumTaps>& dOutR,
                               std::array<float, TrueStereoTapTable::kNumTaps>& gOutL,
                               std::array<float, TrueStereoTapTable::kNumTaps>& gOutR) {
            const float dDirect = std::sqrt(
                (src.x - listener.x) * (src.x - listener.x) +
                (src.y - listener.y) * (src.y - listener.y) +
                (src.z - listener.z) * (src.z - listener.z));
            const float tDirect = dDirect / effectiveSpeed;

            uint32_t rng = seed;
            auto nextRand = [&rng]() noexcept -> float {
                rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
                return static_cast<float>(rng & 0x00FFFFFFu) / static_cast<float>(0x01000000u);
            };

            auto imgCoord = [](float s, float L, int n) noexcept -> float {
                const float base = (n & 1) ? (L - s) : s;
                return base + static_cast<float>(n) * L;
            };

            const float skewAmt = (space == SpaceType::StudioChamber) ? 0.14f :
                                  (space == SpaceType::ShoeboxHall) ? (0.04f + 0.08f * charNorm) : 0.06f;

            double sumEnergy = 0.0;
            for (int k = 0; k < TrueStereoTapTable::kNumTaps; ++k) {
                const int nx = kLattice[k][0];
                const int ny = kLattice[k][1];
                const int nz = kLattice[k][2];
                const int bounceOrder = std::abs(nx) + std::abs(ny) + std::abs(nz);

                float ix = imgCoord(src.x, dims.x, nx) + (nextRand() - 0.5f) * skewAmt * dims.x * 0.25f;
                float iy = imgCoord(src.y, dims.y, ny) + (nextRand() - 0.5f) * skewAmt * dims.y * 0.25f;
                float iz = imgCoord(src.z, dims.z, nz) + (nextRand() - 0.5f) * skewAmt * dims.z * 0.25f;

                const int absX = std::abs(nx), absY = std::abs(ny), absZ = std::abs(nz);
                const int floorHits = (nz < 0) ? ((-nz + 1) / 2) : (nz / 2);
                const int ceilHits = absZ - floorHits;

                float reflGain = std::pow(wallRefl, static_cast<float>(absX + absY)) *
                                 std::pow(floorRefl, static_cast<float>(floorHits)) *
                                 std::pow(ceilRefl, static_cast<float>(ceilHits));
                if (bounceOrder == 1) reflGain *= (1.15f - 0.35f * distNorm);
                else reflGain *= (0.75f + 0.45f * distNorm) * (0.65f + 0.35f * diffNorm);

                auto computeMicTap = [&](const Vec3& micPos, const Vec3& micDir, int& dSmp, float& gTap) {
                    const float dx = ix - micPos.x;
                    const float dy = iy - micPos.y;
                    const float dz = iz - micPos.z;
                    const float dist = (std::max)(0.1f, std::sqrt(dx * dx + dy * dy + dz * dz));
                    const float dt = (std::max)(0.0015f, (dist / effectiveSpeed) - tDirect);
                    dSmp = std::clamp(static_cast<int>(std::lround(dt * sr)), 4, safeMax);

                    const float cosTheta = (dx * micDir.x + dy * micDir.y + dz * micDir.z) / dist;
                    float polar = (1.0f - cardioidOrder) + cardioidOrder * cosTheta;
                    if (mic != MicArrayType::Blumlein) polar = std::clamp(polar, 0.15f, 1.0f);

                    const float spread = (std::min)(2.0f, (dDirect + 1.5f) / (dist + 1.5f));
                    const float sign = (bounceOrder & 1) ? -1.0f : 1.0f;
                    gTap = reflGain * polar * spread * sign;
                    sumEnergy += static_cast<double>(gTap) * gTap;
                };

                computeMicTap(micPosL, dirMicL, dOutL[k], gOutL[k]);
                computeMicTap(micPosR, dirMicR, dOutR[k], gOutR[k]);
            }

            const float normGain = sumEnergy > 1e-9 ? static_cast<float>(0.62 / std::sqrt(sumEnergy * 0.5)) : 1.0f;
            for (int k = 0; k < TrueStereoTapTable::kNumTaps; ++k) {
                gOutL[k] *= normGain;
                gOutR[k] *= normGain;
            }
        };

        solveSource(srcL, 0x9E3779B9u + static_cast<uint32_t>(key.space * 101),
                    out.delayL_LL, out.delayL_LR, out.gainLL, out.gainLR);
        solveSource(srcR, 0x7F4A7C15u + static_cast<uint32_t>(key.space * 137),
                    out.delayR_RL, out.delayR_RR, out.gainRL, out.gainRR);
        out.countFromL = TrueStereoTapTable::kNumTaps;
        out.countFromR = TrueStereoTapTable::kNumTaps;
    }
};

} // namespace vibreit
