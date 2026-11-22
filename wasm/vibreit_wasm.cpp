#include "../src/vibreit_params.h"
#include <sonore/wasm_abi.h>

extern "C" {

float sonore_detected_hz() {
  return sonore_dsp_instance.detectedHz();
}

float sonore_detected_conf() {
  return sonore_dsp_instance.detectedConfidence();
}

int sonore_detected_note() {
  return sonore_dsp_instance.detectedNote();
}

float sonore_stereo_corr() {
  return sonore_dsp_instance.stereoCorrelation();
}

float sonore_rt60() {
  return sonore_dsp_instance.rt60Estimate();
}

float sonore_edt() {
  return sonore_dsp_instance.edtEstimate();
}

float sonore_c80() {
  return sonore_dsp_instance.c80Estimate();
}

float sonore_d50() {
  return sonore_dsp_instance.d50Estimate();
}

float sonore_iacc() {
  return sonore_dsp_instance.iaccEstimate();
}

}  // extern "C"
