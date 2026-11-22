#include "vibreit_params.h"
#include "presets/VibreitPresets.h"

static const sonore::PluginDescriptor kDesc = {
    "com.stoneridge.vibreit",
    "Vibreit",
    "Stoneridge",
    "2.0.0",
    "5-archetype physical acoustic reverberation workstation with cortical unmasking, ISO 9613 atmosphere, binaural ASW/LEV, coupled aperture & pitch-locked shimmer.",
    "https://stoneridge.audio",
    false,
    vibreit::kParamTable,
    SONORE_NUM_PARAMS,
    vibreit::kPresets,
    vibreit::kNumPresets,
    "reverb",
    nullptr,
    "support@stoneridge.audio",
    1,
    2,
    nullptr,
    0,
    false,
    false,
    sonore::EditorKind::Auto,
    {960, 620, 1920, 1200, true},
    true,
    64,
};

#define SONORE_UI_WIDTH 1280
#define SONORE_UI_HEIGHT 800

#include <sonore/formats.h>  // NOLINT(build/include_order)
