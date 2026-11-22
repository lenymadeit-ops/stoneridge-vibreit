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
    sonore::ScopedNoDenormals noDenormals;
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

    auto runPresetBench = [&](const char* label, int presetIdx, bool variableFlBlocks, bool silenceInput) {
        std::array<float, kNumParams> p{};
        for (int k = 0; k < kNumParams; ++k) p[k] = kPresetValues[presetIdx][k];

        router.reset();
        for (int b = 0; b < 120; ++b) {
            if (silenceInput) {
                std::fill(bufL.begin(), bufL.end(), 0.0f);
                std::fill(bufR.begin(), bufR.end(), 0.0f);
            } else {
                std::copy(srcL.begin(), srcL.end(), bufL.begin());
                std::copy(srcR.begin(), srcR.end(), bufR.begin());
            }
            float* ptrs[2] = {bufL.data(), bufR.data()};
            sonore::AudioBlock<float> blk(ptrs, 2, kBlock);
            router.process(blk, emptySc, p.data(), tr);
        }
        router.waitForErWorker();

        static constexpr int kFlSlices[4] = {23, 37, 19, 49}; // sum = 128 samples
        const auto t0 = std::chrono::steady_clock::now();
        double sink = 0.0;
        for (int b = 0; b < kBlocks; ++b) {
            if (silenceInput) {
                std::fill(bufL.begin(), bufL.end(), 0.0f);
                std::fill(bufR.begin(), bufR.end(), 0.0f);
            } else {
                std::copy(srcL.begin(), srcL.end(), bufL.begin());
                std::copy(srcR.begin(), srcR.end(), bufR.begin());
            }
            if (variableFlBlocks) {
                int off = 0;
                for (int s = 0; s < 4; ++s) {
                    const int m = kFlSlices[s];
                    float* ptrs[2] = {bufL.data() + off, bufR.data() + off};
                    sonore::AudioBlock<float> blk(ptrs, 2, m);
                    router.process(blk, emptySc, p.data(), tr);
                    off += m;
                }
            } else {
                float* ptrs[2] = {bufL.data(), bufR.data()};
                sonore::AudioBlock<float> blk(ptrs, 2, kBlock);
                router.process(blk, emptySc, p.data(), tr);
            }
            sink += bufL[0] + bufR[kBlock - 1];
        }
        const auto t1 = std::chrono::steady_clock::now();
        const double usPerBlock = std::chrono::duration<double, std::micro>(t1 - t0).count() / kBlocks;
        const double cpuPct = (usPerBlock / kBudgetUsPerBlock) * 100.0;
        std::printf("%-34s | %6.2f us/blk | %5.2f%% single-core (sink=%.3f)\n",
                    label, usPerBlock, cpuPct, sink * 1e-9);
    };

    std::printf("-------------------------------------------------------------------------\n");
    runPresetBench("PRESET 0 Golden Ratio (128 smp)",  0,   false, false);
    runPresetBench("PRESET 0 FL-Var (23/37/19/49)",    0,   true,  false);
    runPresetBench("PRESET 162 Cathedral+Shim+Cort",  162,  false, false);
    runPresetBench("SILENCE / IDLE Sleep Path",        0,   false, true);

    // Component-level micro-profiler
    {
        ErRebuildDispatcher er;
        ErSpecKey ek{};
        er.prepare(kSr, kBlock, ek);
        for (int b = 0; b < 50; ++b) er.process(kBlock, srcL.data(), srcR.data(), bufL.data(), bufR.data(), 0.72f);
        auto t0 = std::chrono::steady_clock::now();
        double s = 0;
        for (int b = 0; b < kBlocks; ++b) { er.process(kBlock, srcL.data(), srcR.data(), bufL.data(), bufR.data(), 0.72f); s += bufL[0]; }
        auto t1 = std::chrono::steady_clock::now();
        std::printf("MICRO ER Only (28 taps)            | %6.2f us/blk (s=%.3f)\n",
                    std::chrono::duration<double, std::micro>(t1 - t0).count() / kBlocks, s * 1e-9);

        CorticalClarityUnmasker cort;
        cort.prepare(static_cast<float>(kSr));
        t0 = std::chrono::steady_clock::now();
        for (int b = 0; b < kBlocks; ++b) { cort.processBlock(kBlock, srcL.data(), srcR.data(), bufL.data(), bufR.data(), 35.0f, 1, 50.0f, 140.0f); s += bufL[0]; }
        t1 = std::chrono::steady_clock::now();
        std::printf("MICRO Cortical Mode 1 (4-Band ERB) | %6.2f us/blk (s=%.3f)\n",
                    std::chrono::duration<double, std::micro>(t1 - t0).count() / kBlocks, s * 1e-9);

        SympatheticTailResonator symp;
        symp.prepare(static_cast<float>(kSr));
        t0 = std::chrono::steady_clock::now();
        for (int b = 0; b < kBlocks; ++b) {
            for (int i = 0; i < kBlock; ++i) {
                symp.pushDetectorSample(srcL[i], 0, 0, 0);
                symp.processSample(bufL[i], bufR[i], 0.24f);
            }
            s += bufL[0];
        }
        t1 = std::chrono::steady_clock::now();
        std::printf("MICRO Sympathetic (YIN + 4 Res)    | %6.2f us/blk (s=%.3f)\n",
                    std::chrono::duration<double, std::micro>(t1 - t0).count() / kBlocks, s * 1e-9);

        // Micro test Preset 0 stages cleanly
        HarmonicShimmerStage shim;
        shim.prepare(static_cast<float>(kSr));
        t0 = std::chrono::steady_clock::now();
        for (int b = 0; b < kBlocks; ++b) {
            std::copy(srcL.begin(), srcL.end(), bufL.begin());
            std::copy(srcR.begin(), srcR.end(), bufR.begin());
            for (int i = 0; i < kBlock; ++i) shim.processSample(bufL[i], bufR[i], 0.52f);
            s += bufL[0];
        }
        t1 = std::chrono::steady_clock::now();
        std::printf("MICRO Shimmer Stage                | %6.2f us/blk (s=%.3f)\n",
                    std::chrono::duration<double, std::micro>(t1 - t0).count() / kBlocks, s * 1e-9);

        BinauralEnvelopmentSculptor env;
        env.prepare(static_cast<float>(kSr));
        env.updatePinna(0.28f);
        t0 = std::chrono::steady_clock::now();
        for (int b = 0; b < kBlocks; ++b) {
            std::copy(srcL.begin(), srcL.end(), bufL.begin());
            std::copy(srcR.begin(), srcR.end(), bufR.begin());
            for (int i = 0; i < kBlock; ++i) env.processLateSample(bufL[i], bufR[i], 0.42f, 0.28f);
            s += bufL[0];
        }
        t1 = std::chrono::steady_clock::now();
        std::printf("MICRO Envelopment Late (LEV+Pinna) | %6.2f us/blk (s=%.3f)\n",
                    std::chrono::duration<double, std::micro>(t1 - t0).count() / kBlocks, s * 1e-9);
    }

    return 0;
}
