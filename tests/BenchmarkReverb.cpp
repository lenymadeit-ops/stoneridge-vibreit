#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <vector>

#include "dsp/FaustBridge.h"
#include "dsp/ReverbEngineRouter.h"
#include "presets/VibreitPresets.h"
#include "vibreit_params.h"

using namespace vibreit;

int main() {
    constexpr double kSr = 48000.0;
    constexpr int kBlock = 128;
    constexpr int kBlocks = 4000;
    constexpr double kBudgetUsPerBlock = (static_cast<double>(kBlock) / kSr) * 1e6; // 2666.67 us

    ReverbEngineRouter router;
    router.prepare(kSr, kBlock);

    std::vector<float> srcL(kBlock), srcR(kBlock), bufL(kBlock), bufR(kBlock);
    for (int i = 0; i < kBlock; ++i) {
        srcL[i] = 0.05f * std::sin(0.03f * i);
        srcR[i] = 0.05f * std::cos(0.03f * i);
    }

    const char* spaceNames[5] = {
        "Shoebox Hall", "Studio Chamber", "Steel Plate", "Spring Tank", "Cathedral Tank"
    };

    std::printf("Stoneridge Vibreit v2.0 CPU Benchmark @ %.0f Hz / %d samples (Budget: %.2f us/block)\n",
                kSr, kBlock, kBudgetUsPerBlock);
    std::printf("-------------------------------------------------------------------------\n");

    auto benchRawEngine = [&](const char* label, std::unique_ptr<IReverbEngine> eng) {
        eng->init(static_cast<int>(kSr), kBlock);
        EngineParams ep;
        eng->setParams(ep);
        for (int b = 0; b < 100; ++b) {
            eng->process(kBlock, srcL.data(), srcR.data(), bufL.data(), bufR.data());
        }
        const auto t0 = std::chrono::steady_clock::now();
        double sink = 0.0;
        for (int b = 0; b < kBlocks; ++b) {
            eng->process(kBlock, srcL.data(), srcR.data(), bufL.data(), bufR.data());
            sink += bufL[0] + bufR[kBlock - 1];
        }
        const auto t1 = std::chrono::steady_clock::now();
        const double usPerBlock = std::chrono::duration<double, std::micro>(t1 - t0).count() / kBlocks;
        std::printf("%-34s | %6.2f us/blk | %5.2f%% single-core (sink=%.3f)\n",
                    label, usPerBlock, (usPerBlock / kBudgetUsPerBlock) * 100.0, sink * 1e-9);
    };

    benchRawEngine("RAW ShoeboxHallEngine",    createShoeboxHallEngine());
    benchRawEngine("RAW StudioChamberEngine",  createStudioChamberEngine());
    benchRawEngine("RAW SteelPlateEngine",     createSteelPlateEngine());
    benchRawEngine("RAW SpringTankEngine",     createSpringTankEngine());
    benchRawEngine("RAW CathedralTankEngine",  createCathedralTankEngine());
    std::printf("-------------------------------------------------------------------------\n");

    sonore::AudioBlock<float> emptySc;
    sonore::TransportInfo tr{};
    tr.tempo = 120.0;
    tr.hasTempo = true;

    auto runBench = [&](const char* label, int space, float erLevel, float corticalDuck) {
        std::array<float, kNumParams> p{};
        for (int k = 0; k < kNumParams; ++k) p[k] = kParamTable[k].defaultValue;
        p[kSpace] = static_cast<float>(space);
        p[kErLevel] = erLevel;
        p[kDuck] = corticalDuck;

        router.reset();
        for (int b = 0; b < 120; ++b) {
            std::copy(srcL.begin(), srcL.end(), bufL.begin());
            std::copy(srcR.begin(), srcR.end(), bufR.begin());
            float* ptrs[2] = {bufL.data(), bufR.data()};
            sonore::AudioBlock<float> blk(ptrs, 2, kBlock);
            router.process(blk, emptySc, p.data(), tr);
        }
        router.waitForErWorker();

        const auto t0 = std::chrono::steady_clock::now();
        double sink = 0.0;
        for (int b = 0; b < kBlocks; ++b) {
            std::copy(srcL.begin(), srcL.end(), bufL.begin());
            std::copy(srcR.begin(), srcR.end(), bufR.begin());
            float* ptrs[2] = {bufL.data(), bufR.data()};
            sonore::AudioBlock<float> blk(ptrs, 2, kBlock);
            router.process(blk, emptySc, p.data(), tr);
            sink += bufL[0] + bufR[kBlock - 1];
        }
        const auto t1 = std::chrono::steady_clock::now();

        const double totalUs = std::chrono::duration<double, std::micro>(t1 - t0).count();
        const double usPerBlock = totalUs / static_cast<double>(kBlocks);
        const double cpuPct = (usPerBlock / kBudgetUsPerBlock) * 100.0;
        std::printf("%-34s | %6.2f us/blk | %5.2f%% single-core (sink=%.3f)\n",
                    label, usPerBlock, cpuPct, sink * 1e-9);
    };

    for (int sp = 0; sp < 5; ++sp) {
        char buf[64];
        std::snprintf(buf, sizeof(buf), "ROUTER %s (ER ON 65%%)", spaceNames[sp]);
        runBench(buf, sp, 65.0f, 0.0f);
        std::snprintf(buf, sizeof(buf), "ROUTER %s (CORTICAL 4-BAND)", spaceNames[sp]);
        runBench(buf, sp, 65.0f, 35.0f);
    }

    return 0;
}
