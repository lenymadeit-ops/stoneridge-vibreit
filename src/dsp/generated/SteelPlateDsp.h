/* ------------------------------------------------------------
name: "steel_plate"
Code generated with Faust 2.88.0 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 1 -cn SteelPlateDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __SteelPlateDsp_H__
#define  __SteelPlateDsp_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>
#ifndef FAUST_INT_WRAP
#define FAUST_INT_WRAP
inline int faust_wrap_add(int a, int b) { return int((unsigned int)a + (unsigned int)b); }
inline int faust_wrap_sub(int a, int b) { return int((unsigned int)a - (unsigned int)b); }
inline int faust_wrap_mul(int a, int b) { return int((unsigned int)a * (unsigned int)b); }
#endif


#ifndef FAUSTCLASS 
#define FAUSTCLASS SteelPlateDsp
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

#if defined(_WIN32)
#define RESTRICT __restrict
#else
#define RESTRICT __restrict__
#endif

static float SteelPlateDsp_faustpower2_f(float value) {
	return value * value;
}

class SteelPlateDsp : public dsp {
	
 private:
	
	int iVec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider0;
	float fConst2;
	float fRec48[2];
	int IOTA0;
	float fVec1[4096];
	FAUSTFLOAT fHslider1;
	float fRec49[2];
	float fConst3;
	float fRec0[2];
	float fVec2[8192];
	float fConst4;
	float fRec1[2];
	float fVec3[2048];
	float fConst5;
	float fRec2[2];
	float fVec4[4096];
	float fVec5[8192];
	float fConst6;
	float fRec5[2];
	float fConst7;
	float fRec6[2];
	float fVec6[16384];
	FAUSTFLOAT fHslider2;
	float fConst8;
	float fRec50[2];
	FAUSTFLOAT fHslider3;
	float fRec51[2];
	float fConst9;
	float fConst10;
	float fConst11;
	float fRec7[2];
	float fVec7[16384];
	float fConst12;
	float fRec52[2];
	float fRec9[2];
	float fVec8[4096];
	float fConst13;
	float fRec10[2];
	float fConst14;
	float fConst15;
	float fRec11[2];
	float fVec9[4096];
	float fConst16;
	FAUSTFLOAT fHslider4;
	FAUSTFLOAT fHslider5;
	float fConst17;
	float fRec14[2];
	float fConst18;
	float fRec16[2];
	float fRec17[2];
	float fRec18[2];
	float fVec10[8192];
	float fConst19;
	float fRec19[2];
	float fVec11[32768];
	float fConst20;
	float fRec53[2];
	float fRec22[2];
	float fVec12[16384];
	float fConst21;
	float fRec54[2];
	float fRec23[2];
	float fRec24[2];
	float fVec13[8192];
	float fConst22;
	float fRec55[2];
	float fRec25[2];
	float fRec26[2];
	float fRec27[2];
	float fVec14[32768];
	float fConst23;
	float fRec56[2];
	float fRec28[2];
	float fRec29[2];
	float fVec15[16384];
	float fConst24;
	float fRec57[2];
	float fRec30[2];
	float fRec31[2];
	float fRec32[2];
	float fVec16[16384];
	float fConst25;
	float fRec58[2];
	float fRec33[2];
	float fRec34[2];
	float fRec35[2];
	float fRec36[2];
	float fRec37[2];
	float fRec38[2];
	float fRec39[2];
	float fConst26;
	float fConst27;
	float fConst28;
	float fConst29;
	float fConst30;
	float fConst31;
	float fConst32;
	float fConst33;
	float fConst34;
	float fConst35;
	float fConst36;
	float fConst37;
	float fConst38;
	float fConst39;
	float fConst40;
	float fConst41;
	float fConst42;
	FAUSTFLOAT fHslider6;
	float fRec75[2];
	FAUSTFLOAT fHslider7;
	float fRec76[2];
	float fRec74[3];
	float fRec73[3];
	float fRec72[3];
	float fRec71[3];
	float fRec70[3];
	float fRec69[3];
	float fRec68[3];
	float fRec67[3];
	float fRec66[3];
	float fRec65[3];
	float fRec64[3];
	float fRec63[3];
	float fRec62[3];
	float fRec61[3];
	float fRec60[3];
	float fRec59[3];
	float fVec17[2048];
	float fConst43;
	float fRec77[2];
	float fVec18[2048];
	float fConst44;
	float fRec78[2];
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT fHslider9;
	FAUSTFLOAT fHslider10;
	FAUSTFLOAT fHslider11;
	float fVec19[512];
	int iConst45;
	float fVec20[512];
	int iConst46;
	float fVec21[128];
	int iConst47;
	float fVec22[64];
	int iConst48;
	float fConst49;
	float fConst50;
	float fConst51;
	float fConst52;
	float fConst53;
	float fConst54;
	float fConst55;
	float fConst56;
	float fConst57;
	float fConst58;
	float fConst59;
	float fConst60;
	float fConst61;
	float fConst62;
	float fConst63;
	float fConst64;
	float fRec94[3];
	float fRec93[3];
	float fRec92[3];
	float fRec91[3];
	float fRec90[3];
	float fRec89[3];
	float fRec88[3];
	float fRec87[3];
	float fRec86[3];
	float fRec85[3];
	float fRec84[3];
	float fRec83[3];
	float fRec82[3];
	float fRec81[3];
	float fRec80[3];
	float fRec79[3];
	float fVec23[2048];
	float fConst65;
	float fRec95[2];
	float fVec24[2048];
	float fConst66;
	float fRec96[2];
	float fRec40[2];
	float fVec25[1024];
	int iConst67;
	float fVec26[512];
	int iConst68;
	float fVec27[256];
	int iConst69;
	float fVec28[256];
	int iConst70;
	float fRec41[2];
	float fRec42[2];
	float fRec43[2];
	float fRec44[2];
	float fRec45[2];
	float fRec46[2];
	float fRec47[2];
	
 public:
	SteelPlateDsp() {
	}
	
	SteelPlateDsp(const SteelPlateDsp&) = default;
	
	virtual ~SteelPlateDsp() = default;
	
	SteelPlateDsp& operator=(const SteelPlateDsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.23.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 1 -cn SteelPlateDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("delays.lib/name", "Faust Delay Library");
		m->declare("delays.lib/version", "1.2.0");
		m->declare("filename", "steel_plate.dsp");
		m->declare("filters.lib/fir:author", "Julius O. Smith III");
		m->declare("filters.lib/fir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/fir:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/iir:author", "Julius O. Smith III");
		m->declare("filters.lib/iir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/iir:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/name", "Faust Filters Library");
		m->declare("filters.lib/tf2:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/version", "1.9.0");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("name", "steel_plate");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.0");
		m->declare("routes.lib/hadamard:author", "Remy Muller, revised by Romain Michon");
		m->declare("routes.lib/name", "Faust Signal Routing Library");
		m->declare("routes.lib/version", "1.4.0");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/version", "1.7.0");
	}

	virtual int getNumInputs() {
		return 2;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	
	static void classInit(int sample_rate) {
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)));
		fConst1 = std::exp(-(5e+01f / fConst0));
		fConst2 = 1.0f - fConst1;
		fConst3 = 0.0059f * fConst0;
		fConst4 = 0.0113f * fConst0;
		fConst5 = 0.0047f * fConst0;
		fConst6 = 0.0127f * fConst0;
		fConst7 = 0.0097f * fConst0;
		fConst8 = 0.89f / fConst0;
		fConst9 = 0.47f * fConst0;
		fConst10 = std::exp(-(6.2831855f * (std::max<float>(2e+01f, std::min<float>(fConst9, 165.0f)) / fConst0)));
		fConst11 = 1.0f - fConst10;
		fConst12 = 1.19f / fConst0;
		fConst13 = 0.0071f * fConst0;
		fConst14 = std::exp(-(6.2831855f * (std::max<float>(2e+01f, std::min<float>(fConst9, 7.2e+02f)) / fConst0)));
		fConst15 = 1.0f - fConst14;
		fConst16 = 0.48f * fConst0;
		fConst17 = 6.2831855f / fConst0;
		fConst18 = 0.0083f * fConst0;
		fConst19 = 0.0143f * fConst0;
		fConst20 = 1.23f / fConst0;
		fConst21 = 0.93f / fConst0;
		fConst22 = 1.0f / fConst0;
		fConst23 = 0.97f / fConst0;
		fConst24 = 1.13f / fConst0;
		fConst25 = 1.07f / fConst0;
		fConst26 = 0.44f * fConst0;
		fConst27 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 5.76e+03f)) / fConst0));
		fConst28 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 5.02e+03f)) / fConst0));
		fConst29 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 4.19e+03f)) / fConst0));
		fConst30 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 3.23e+03f)) / fConst0));
		fConst31 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 2.49e+03f)) / fConst0));
		fConst32 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 1.92e+03f)) / fConst0));
		fConst33 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 1.48e+03f)) / fConst0));
		fConst34 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 1.14e+03f)) / fConst0));
		fConst35 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 8.8e+02f)) / fConst0));
		fConst36 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 6.8e+02f)) / fConst0));
		fConst37 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 525.0f)) / fConst0));
		fConst38 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 405.0f)) / fConst0));
		fConst39 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 3.1e+02f)) / fConst0));
		fConst40 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 2.4e+02f)) / fConst0));
		fConst41 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 185.0f)) / fConst0));
		fConst42 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 142.0f)) / fConst0));
		fConst43 = 0.00183f * fConst0;
		fConst44 = 0.00411f * fConst0;
		iConst45 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0020208333f * fConst0 + 0.5f)))));
		iConst46 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0014791667f * fConst0 + 0.5f)))));
		iConst47 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.00047916666f * fConst0 + 0.5f)))));
		iConst48 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.00027083332f * fConst0 + 0.5f)))));
		fConst49 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 5.94e+03f)) / fConst0));
		fConst50 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 5.24e+03f)) / fConst0));
		fConst51 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 4.51e+03f)) / fConst0));
		fConst52 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 3.49e+03f)) / fConst0));
		fConst53 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 2.69e+03f)) / fConst0));
		fConst54 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 2.08e+03f)) / fConst0));
		fConst55 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 1.6e+03f)) / fConst0));
		fConst56 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 1235.0f)) / fConst0));
		fConst57 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 955.0f)) / fConst0));
		fConst58 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 7.4e+02f)) / fConst0));
		fConst59 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 5.7e+02f)) / fConst0));
		fConst60 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 4.4e+02f)) / fConst0));
		fConst61 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 338.0f)) / fConst0));
		fConst62 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 262.0f)) / fConst0));
		fConst63 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 202.0f)) / fConst0));
		fConst64 = 2.0f * std::cos(6.2831855f * (std::max<float>(4e+01f, std::min<float>(fConst26, 155.0f)) / fConst0));
		fConst65 = 0.00219f * fConst0;
		fConst66 = 0.00463f * fConst0;
		iConst67 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0033958333f * fConst0 + 0.5f)))));
		iConst68 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0026458334f * fConst0 + 0.5f)))));
		iConst69 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0011041666f * fConst0 + 0.5f)))));
		iConst70 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.00077083334f * fConst0 + 0.5f)))));
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(8e+01f);
		fHslider1 = static_cast<FAUSTFLOAT>(1e+02f);
		fHslider2 = static_cast<FAUSTFLOAT>(0.4f);
		fHslider3 = static_cast<FAUSTFLOAT>(18.0f);
		fHslider4 = static_cast<FAUSTFLOAT>(45.0f);
		fHslider5 = static_cast<FAUSTFLOAT>(7.5e+03f);
		fHslider6 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider7 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider8 = static_cast<FAUSTFLOAT>(0.85f);
		fHslider9 = static_cast<FAUSTFLOAT>(2.2f);
		fHslider10 = static_cast<FAUSTFLOAT>(1.05f);
		fHslider11 = static_cast<FAUSTFLOAT>(1.1f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			fRec48[l1] = 0.0f;
		}
		IOTA0 = 0;
		for (int l2 = 0; l2 < 4096; l2 = faust_wrap_add(l2, 1)) {
			fVec1[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fRec49[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fRec0[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 8192; l5 = faust_wrap_add(l5, 1)) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fRec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2048; l7 = faust_wrap_add(l7, 1)) {
			fVec3[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fRec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 4096; l9 = faust_wrap_add(l9, 1)) {
			fVec4[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 8192; l10 = faust_wrap_add(l10, 1)) {
			fVec5[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fRec5[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fRec6[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 16384; l13 = faust_wrap_add(l13, 1)) {
			fVec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fRec50[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec51[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec7[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 16384; l17 = faust_wrap_add(l17, 1)) {
			fVec7[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fRec52[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			fRec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 4096; l20 = faust_wrap_add(l20, 1)) {
			fVec8[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fRec10[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			fRec11[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 4096; l23 = faust_wrap_add(l23, 1)) {
			fVec9[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fRec14[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = faust_wrap_add(l25, 1)) {
			fRec16[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			fRec17[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = faust_wrap_add(l27, 1)) {
			fRec18[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 8192; l28 = faust_wrap_add(l28, 1)) {
			fVec10[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = faust_wrap_add(l29, 1)) {
			fRec19[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 32768; l30 = faust_wrap_add(l30, 1)) {
			fVec11[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			fRec53[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = faust_wrap_add(l32, 1)) {
			fRec22[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 16384; l33 = faust_wrap_add(l33, 1)) {
			fVec12[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = faust_wrap_add(l34, 1)) {
			fRec54[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = faust_wrap_add(l35, 1)) {
			fRec23[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = faust_wrap_add(l36, 1)) {
			fRec24[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 8192; l37 = faust_wrap_add(l37, 1)) {
			fVec13[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = faust_wrap_add(l38, 1)) {
			fRec55[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = faust_wrap_add(l39, 1)) {
			fRec25[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = faust_wrap_add(l40, 1)) {
			fRec26[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = faust_wrap_add(l41, 1)) {
			fRec27[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 32768; l42 = faust_wrap_add(l42, 1)) {
			fVec14[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = faust_wrap_add(l43, 1)) {
			fRec56[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = faust_wrap_add(l44, 1)) {
			fRec28[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = faust_wrap_add(l45, 1)) {
			fRec29[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 16384; l46 = faust_wrap_add(l46, 1)) {
			fVec15[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = faust_wrap_add(l47, 1)) {
			fRec57[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = faust_wrap_add(l48, 1)) {
			fRec30[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = faust_wrap_add(l49, 1)) {
			fRec31[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = faust_wrap_add(l50, 1)) {
			fRec32[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 16384; l51 = faust_wrap_add(l51, 1)) {
			fVec16[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = faust_wrap_add(l52, 1)) {
			fRec58[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = faust_wrap_add(l53, 1)) {
			fRec33[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = faust_wrap_add(l54, 1)) {
			fRec34[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = faust_wrap_add(l55, 1)) {
			fRec35[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = faust_wrap_add(l56, 1)) {
			fRec36[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = faust_wrap_add(l57, 1)) {
			fRec37[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = faust_wrap_add(l58, 1)) {
			fRec38[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = faust_wrap_add(l59, 1)) {
			fRec39[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = faust_wrap_add(l60, 1)) {
			fRec75[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = faust_wrap_add(l61, 1)) {
			fRec76[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 3; l62 = faust_wrap_add(l62, 1)) {
			fRec74[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 3; l63 = faust_wrap_add(l63, 1)) {
			fRec73[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 3; l64 = faust_wrap_add(l64, 1)) {
			fRec72[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 3; l65 = faust_wrap_add(l65, 1)) {
			fRec71[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 3; l66 = faust_wrap_add(l66, 1)) {
			fRec70[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 3; l67 = faust_wrap_add(l67, 1)) {
			fRec69[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 3; l68 = faust_wrap_add(l68, 1)) {
			fRec68[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 3; l69 = faust_wrap_add(l69, 1)) {
			fRec67[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 3; l70 = faust_wrap_add(l70, 1)) {
			fRec66[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 3; l71 = faust_wrap_add(l71, 1)) {
			fRec65[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 3; l72 = faust_wrap_add(l72, 1)) {
			fRec64[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 3; l73 = faust_wrap_add(l73, 1)) {
			fRec63[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 3; l74 = faust_wrap_add(l74, 1)) {
			fRec62[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 3; l75 = faust_wrap_add(l75, 1)) {
			fRec61[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 3; l76 = faust_wrap_add(l76, 1)) {
			fRec60[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 3; l77 = faust_wrap_add(l77, 1)) {
			fRec59[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2048; l78 = faust_wrap_add(l78, 1)) {
			fVec17[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = faust_wrap_add(l79, 1)) {
			fRec77[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2048; l80 = faust_wrap_add(l80, 1)) {
			fVec18[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = faust_wrap_add(l81, 1)) {
			fRec78[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 512; l82 = faust_wrap_add(l82, 1)) {
			fVec19[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 512; l83 = faust_wrap_add(l83, 1)) {
			fVec20[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 128; l84 = faust_wrap_add(l84, 1)) {
			fVec21[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 64; l85 = faust_wrap_add(l85, 1)) {
			fVec22[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 3; l86 = faust_wrap_add(l86, 1)) {
			fRec94[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 3; l87 = faust_wrap_add(l87, 1)) {
			fRec93[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 3; l88 = faust_wrap_add(l88, 1)) {
			fRec92[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 3; l89 = faust_wrap_add(l89, 1)) {
			fRec91[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 3; l90 = faust_wrap_add(l90, 1)) {
			fRec90[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 3; l91 = faust_wrap_add(l91, 1)) {
			fRec89[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 3; l92 = faust_wrap_add(l92, 1)) {
			fRec88[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 3; l93 = faust_wrap_add(l93, 1)) {
			fRec87[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 3; l94 = faust_wrap_add(l94, 1)) {
			fRec86[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 3; l95 = faust_wrap_add(l95, 1)) {
			fRec85[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 3; l96 = faust_wrap_add(l96, 1)) {
			fRec84[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 3; l97 = faust_wrap_add(l97, 1)) {
			fRec83[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 3; l98 = faust_wrap_add(l98, 1)) {
			fRec82[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 3; l99 = faust_wrap_add(l99, 1)) {
			fRec81[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 3; l100 = faust_wrap_add(l100, 1)) {
			fRec80[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 3; l101 = faust_wrap_add(l101, 1)) {
			fRec79[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2048; l102 = faust_wrap_add(l102, 1)) {
			fVec23[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 2; l103 = faust_wrap_add(l103, 1)) {
			fRec95[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 2048; l104 = faust_wrap_add(l104, 1)) {
			fVec24[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 2; l105 = faust_wrap_add(l105, 1)) {
			fRec96[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = faust_wrap_add(l106, 1)) {
			fRec40[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 1024; l107 = faust_wrap_add(l107, 1)) {
			fVec25[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 512; l108 = faust_wrap_add(l108, 1)) {
			fVec26[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 256; l109 = faust_wrap_add(l109, 1)) {
			fVec27[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 256; l110 = faust_wrap_add(l110, 1)) {
			fVec28[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 2; l111 = faust_wrap_add(l111, 1)) {
			fRec41[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = faust_wrap_add(l112, 1)) {
			fRec42[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = faust_wrap_add(l113, 1)) {
			fRec43[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 2; l114 = faust_wrap_add(l114, 1)) {
			fRec44[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 2; l115 = faust_wrap_add(l115, 1)) {
			fRec45[l115] = 0.0f;
		}
		for (int l116 = 0; l116 < 2; l116 = faust_wrap_add(l116, 1)) {
			fRec46[l116] = 0.0f;
		}
		for (int l117 = 0; l117 < 2; l117 = faust_wrap_add(l117, 1)) {
			fRec47[l117] = 0.0f;
		}
	}
	
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	
	virtual SteelPlateDsp* clone() {
		return new SteelPlateDsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("steel_plate");
		ui_interface->addHorizontalSlider("character", &fHslider4, FAUSTFLOAT(45.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("damp_air", &fHslider5, FAUSTFLOAT(7.5e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.8e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("damp_hmid", &fHslider8, FAUSTFLOAT(0.85f), FAUSTFLOAT(0.3f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("damp_lmid", &fHslider10, FAUSTFLOAT(1.05f), FAUSTFLOAT(0.4f), FAUSTFLOAT(1.8f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("damp_sub", &fHslider11, FAUSTFLOAT(1.1f), FAUSTFLOAT(0.3f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("decay", &fHslider9, FAUSTFLOAT(2.2f), FAUSTFLOAT(0.15f), FAUSTFLOAT(25.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("diffusion", &fHslider0, FAUSTFLOAT(8e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("freeze", &fHslider7, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("mod_depth", &fHslider3, FAUSTFLOAT(18.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("mod_rate", &fHslider2, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("overdub", &fHslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("size", &fHslider1, FAUSTFLOAT(1e+02f), FAUSTFLOAT(25.0f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(0.1f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = std::max<float>(0.0f, std::min<float>(1.0f, 0.01f * static_cast<float>(fHslider0)));
		float fSlow1 = fConst2 * fSlow0;
		float fSlow2 = std::max<float>(0.25f, std::min<float>(2.0f, 0.01f * static_cast<float>(fHslider1)));
		float fSlow3 = fConst2 * fSlow2;
		float fSlow4 = static_cast<float>(fHslider2);
		float fSlow5 = std::max<float>(0.0f, std::min<float>(0.25f, fConst8 * fSlow4));
		float fSlow6 = static_cast<float>(fHslider3);
		float fSlow7 = fConst2 * fSlow6;
		float fSlow8 = std::max<float>(0.0f, std::min<float>(0.25f, fConst12 * fSlow4));
		float fSlow9 = std::max<float>(0.0f, std::min<float>(1.0f, 0.01f * static_cast<float>(fHslider4)));
		float fSlow10 = static_cast<float>(fHslider5) * (1.15f - 0.4f * fSlow9);
		float fSlow11 = std::exp(-(fConst17 * std::max<float>(2e+01f, std::min<float>(fConst9, std::max<float>(9e+02f, std::min<float>(fConst16, 1.25f * fSlow10))))));
		float fSlow12 = 1.0f - fSlow11;
		float fSlow13 = std::max<float>(0.0f, std::min<float>(0.25f, fConst20 * fSlow4));
		float fSlow14 = std::max<float>(0.0f, std::min<float>(0.25f, fConst21 * fSlow4));
		float fSlow15 = std::max<float>(0.0f, std::min<float>(0.25f, fConst22 * fSlow4));
		float fSlow16 = std::max<float>(0.0f, std::min<float>(0.25f, fConst23 * fSlow4));
		float fSlow17 = std::max<float>(0.0f, std::min<float>(0.25f, fConst24 * fSlow4));
		float fSlow18 = std::max<float>(0.0f, std::min<float>(0.25f, fConst25 * fSlow4));
		float fSlow19 = std::max<float>(0.05f, std::min<float>(0.92f, 0.24f * fSlow0 + 0.52f));
		float fSlow20 = static_cast<float>(fHslider6);
		float fSlow21 = fConst2 * fSlow20;
		float fSlow22 = static_cast<float>(fHslider7);
		float fSlow23 = fConst2 * fSlow22;
		float fSlow24 = static_cast<float>(fHslider9) * (1.16f - 0.36f * fSlow9);
		float fSlow25 = std::max<float>(0.04f, fSlow24 * static_cast<float>(fHslider8) * (1.08f - 0.24f * fSlow9));
		float fSlow26 = fSlow2 * (2.5f * std::max<float>(0.0f, std::min<float>(1.0f, 5.952381e-05f * (1.8e+04f - fSlow10))) + 1.0f) / fSlow25;
		float fSlow27 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.33088148f * fSlow26))));
		float fSlow28 = fSlow2 / fSlow25;
		float fSlow29 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.33088148f * fSlow28))));
		float fSlow30 = fSlow2 / std::max<float>(0.04f, fSlow24 * static_cast<float>(fHslider10));
		float fSlow31 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.33088148f * fSlow30))));
		float fSlow32 = fSlow2 / std::max<float>(0.04f, fSlow24 * static_cast<float>(fHslider11));
		float fSlow33 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.33088148f * fSlow32))));
		float fSlow34 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.20654188f * fSlow26))));
		float fSlow35 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.20654188f * fSlow28))));
		float fSlow36 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.20654188f * fSlow30))));
		float fSlow37 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.20654188f * fSlow32))));
		float fSlow38 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.2687117f * fSlow26))));
		float fSlow39 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.2687117f * fSlow28))));
		float fSlow40 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.2687117f * fSlow30))));
		float fSlow41 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.2687117f * fSlow32))));
		float fSlow42 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.15680605f * fSlow26))));
		float fSlow43 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.15680605f * fSlow28))));
		float fSlow44 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.15680605f * fSlow30))));
		float fSlow45 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.15680605f * fSlow32))));
		float fSlow46 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.29772425f * fSlow26))));
		float fSlow47 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.29772425f * fSlow28))));
		float fSlow48 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.29772425f * fSlow30))));
		float fSlow49 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.29772425f * fSlow32))));
		float fSlow50 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.18167396f * fSlow26))));
		float fSlow51 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.18167396f * fSlow28))));
		float fSlow52 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.18167396f * fSlow30))));
		float fSlow53 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.18167396f * fSlow32))));
		float fSlow54 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.23969911f * fSlow26))));
		float fSlow55 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.23969911f * fSlow28))));
		float fSlow56 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.23969911f * fSlow30))));
		float fSlow57 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.23969911f * fSlow32))));
		float fSlow58 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.13331968f * fSlow26))));
		float fSlow59 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.13331968f * fSlow28))));
		float fSlow60 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.13331968f * fSlow30))));
		float fSlow61 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.13331968f * fSlow32))));
		float fSlow62 = std::max<float>(0.0f, std::min<float>(1.0f, 0.45f * fSlow0 + 0.55f));
		float fSlow63 = 0.69900435f * fSlow62;
		float fSlow64 = std::sin(fSlow63);
		float fSlow65 = std::cos(fSlow63);
		float fSlow66 = 0.9738937f * fSlow62;
		float fSlow67 = std::sin(fSlow66);
		float fSlow68 = 0.57334065f * fSlow62;
		float fSlow69 = std::sin(fSlow68);
		float fSlow70 = std::cos(fSlow68);
		float fSlow71 = std::cos(fSlow66);
		float fSlow72 = 1.0288715f * fSlow62;
		float fSlow73 = std::sin(fSlow72);
		float fSlow74 = std::cos(fSlow72);
		float fSlow75 = 0.87179196f * fSlow62;
		float fSlow76 = std::cos(fSlow75);
		float fSlow77 = 0.92676985f * fSlow62;
		float fSlow78 = std::sin(fSlow77);
		float fSlow79 = std::cos(fSlow77);
		float fSlow80 = std::sin(fSlow75);
		float fSlow81 = 0.63617253f * fSlow62;
		float fSlow82 = std::sin(fSlow81);
		float fSlow83 = std::cos(fSlow81);
		float fSlow84 = 0.53407073f * fSlow62;
		float fSlow85 = std::sin(fSlow84);
		float fSlow86 = std::cos(fSlow84);
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			iVec0[0] = 1;
			int iTemp0 = faust_wrap_sub(1, iVec0[1]);
			fRec48[0] = ((iTemp0) ? fSlow0 : fSlow1 + fConst1 * fRec48[1]);
			float fTemp1 = 0.38f + 0.28f * fRec48[0];
			float fTemp2 = fRec0[1] * fTemp1 + fRec47[1];
			fVec1[IOTA0 & 4095] = fTemp2;
			fRec49[0] = ((iTemp0) ? fSlow2 : fSlow3 + fConst1 * fRec49[1]);
			float fTemp3 = std::max<float>(1.0f, std::min<float>(4094.0f, -1.0f + fConst3 * fRec49[0]));
			int iTemp4 = static_cast<int>(fTemp3);
			float fTemp5 = static_cast<float>(iTemp4);
			fRec0[0] = fVec1[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, iTemp4)))) & 4095] * (1.0f - fTemp3 + fTemp5) + (fTemp3 - fTemp5) * fVec1[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, faust_wrap_add(1, iTemp4))))) & 4095];
			float fTemp6 = fTemp1 * fRec1[1] + fRec41[1];
			fVec2[IOTA0 & 8191] = fTemp6;
			float fTemp7 = std::max<float>(1.0f, std::min<float>(8.19e+03f, -1.0f + fConst4 * fRec49[0]));
			int iTemp8 = static_cast<int>(fTemp7);
			float fTemp9 = static_cast<float>(iTemp8);
			fRec1[0] = fVec2[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, iTemp8)))) & 8191] * (1.0f - fTemp7 + fTemp9) + (fTemp7 - fTemp9) * fVec2[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, faust_wrap_add(1, iTemp8))))) & 8191];
			float fTemp10 = fTemp1 * fRec2[1] + fRec40[1];
			fVec3[IOTA0 & 2047] = fTemp10;
			float fTemp11 = std::max<float>(1.0f, std::min<float>(2046.0f, -1.0f + fConst5 * fRec49[0]));
			int iTemp12 = static_cast<int>(fTemp11);
			float fTemp13 = static_cast<float>(iTemp12);
			fRec2[0] = fVec3[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, iTemp12)))) & 2047] * (1.0f - fTemp11 + fTemp13) + (fTemp11 - fTemp13) * fVec3[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, faust_wrap_add(1, iTemp12))))) & 2047];
			float fTemp14 = fTemp1 * fRec6[1] + fRec45[1];
			fVec4[IOTA0 & 4095] = fTemp14;
			float fRec3 = -(fTemp1 * fTemp14);
			float fRec4 = -(fTemp1 * fTemp6);
			float fTemp15 = fTemp1 * fRec5[1] + fRec42[1];
			fVec5[IOTA0 & 8191] = fTemp15;
			float fTemp16 = std::max<float>(1.0f, std::min<float>(8.19e+03f, -1.0f + fConst6 * fRec49[0]));
			int iTemp17 = static_cast<int>(fTemp16);
			float fTemp18 = static_cast<float>(iTemp17);
			fRec5[0] = fVec5[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, iTemp17)))) & 8191] * (1.0f - fTemp16 + fTemp18) + (fTemp16 - fTemp18) * fVec5[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, faust_wrap_add(1, iTemp17))))) & 8191];
			float fTemp19 = std::max<float>(1.0f, std::min<float>(4094.0f, -1.0f + fConst7 * fRec49[0]));
			int iTemp20 = static_cast<int>(fTemp19);
			float fTemp21 = static_cast<float>(iTemp20);
			fRec6[0] = fVec4[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, iTemp20)))) & 4095] * (1.0f - fTemp19 + fTemp21) + (fTemp19 - fTemp21) * fVec4[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, faust_wrap_add(1, iTemp20))))) & 4095];
			float fTemp22 = fRec6[1] + fRec3;
			fVec6[IOTA0 & 16383] = fTemp22;
			fRec50[0] = fSlow5 - static_cast<float>((fSlow5 + fRec50[1]) >= 1.0f) + fRec50[1];
			float fTemp23 = 1.0f - 4.0f * std::fabs(fRec50[0] - static_cast<float>((0.5f + fRec50[0]) >= 1.0f));
			fRec51[0] = ((iTemp0) ? fSlow6 : fSlow7 + fConst1 * fRec51[1]);
			float fTemp24 = std::max<float>(0.0f, std::min<float>(1.0f, 0.01f * fRec51[0]));
			float fTemp25 = std::max<float>(1.0f, std::min<float>(16382.0f, fConst0 * (0.0347f * fRec49[0] + 0.00055f * fTemp24 * fTemp23 * (1.5f - 0.5f * SteelPlateDsp_faustpower2_f(fTemp23)))));
			int iTemp26 = static_cast<int>(fTemp25);
			float fTemp27 = static_cast<float>(iTemp26);
			float fTemp28 = fVec6[(faust_wrap_sub(IOTA0, std::min<int>(16383, std::max<int>(0, iTemp26)))) & 16383] * (1.0f - fTemp25 + fTemp27) + (fTemp25 - fTemp27) * fVec6[(faust_wrap_sub(IOTA0, std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp26))))) & 16383];
			fRec7[0] = fConst10 * fRec7[1] + fConst11 * fTemp28;
			float fRec8 = -(fTemp1 * fTemp15);
			float fTemp29 = fRec1[1] + fRec4;
			fVec7[IOTA0 & 16383] = fTemp29;
			fRec52[0] = fSlow8 - static_cast<float>((fSlow8 + fRec52[1]) >= 1.0f) + fRec52[1];
			float fTemp30 = 1.0f - 4.0f * std::fabs(0.125f - static_cast<float>((0.625f + fRec52[0]) >= 1.0f) + fRec52[0]);
			float fTemp31 = std::max<float>(1.0f, std::min<float>(16382.0f, fConst0 * (0.0389f * fRec49[0] + 0.00055f * fTemp24 * fTemp30 * (1.5f - 0.5f * SteelPlateDsp_faustpower2_f(fTemp30)))));
			int iTemp32 = static_cast<int>(fTemp31);
			float fTemp33 = static_cast<float>(iTemp32);
			float fTemp34 = fVec7[(faust_wrap_sub(IOTA0, std::min<int>(16383, std::max<int>(0, iTemp32)))) & 16383] * (1.0f - fTemp31 + fTemp33) + (fTemp31 - fTemp33) * fVec7[(faust_wrap_sub(IOTA0, std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp32))))) & 16383];
			fRec9[0] = fConst10 * fRec9[1] + fConst11 * fTemp34;
			float fTemp35 = fTemp1 * fRec10[1] + fRec43[1];
			fVec8[IOTA0 & 4095] = fTemp35;
			float fTemp36 = std::max<float>(1.0f, std::min<float>(4094.0f, -1.0f + fConst13 * fRec49[0]));
			int iTemp37 = static_cast<int>(fTemp36);
			float fTemp38 = static_cast<float>(iTemp37);
			fRec10[0] = fVec8[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, iTemp37)))) & 4095] * (1.0f - fTemp36 + fTemp38) + (fTemp36 - fTemp38) * fVec8[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, faust_wrap_add(1, iTemp37))))) & 4095];
			fRec11[0] = fConst14 * fRec11[1] + fConst15 * (fTemp28 - fRec7[0]);
			float fTemp39 = fTemp1 * fRec16[1] + fRec44[1];
			fVec9[IOTA0 & 4095] = fTemp39;
			float fRec12 = -(fTemp1 * fTemp39);
			float fRec13 = -(fTemp1 * fTemp10);
			float fTemp40 = fRec7[0] + fRec11[0];
			fRec14[0] = fSlow11 * fRec14[1] + fSlow12 * (fTemp28 - fTemp40);
			float fRec15 = -(fTemp1 * fTemp35);
			float fTemp41 = std::max<float>(1.0f, std::min<float>(4094.0f, -1.0f + fConst18 * fRec49[0]));
			int iTemp42 = static_cast<int>(fTemp41);
			float fTemp43 = static_cast<float>(iTemp42);
			fRec16[0] = fVec9[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, iTemp42)))) & 4095] * (1.0f - fTemp41 + fTemp43) + (fTemp41 - fTemp43) * fVec9[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, faust_wrap_add(1, iTemp42))))) & 4095];
			fRec17[0] = fConst14 * fRec17[1] + fConst15 * (fTemp34 - fRec9[0]);
			float fTemp44 = fRec9[0] + fRec17[0];
			fRec18[0] = fSlow11 * fRec18[1] + fSlow12 * (fTemp34 - fTemp44);
			float fTemp45 = fTemp1 * fRec19[1] + fRec46[1];
			fVec10[IOTA0 & 8191] = fTemp45;
			float fTemp46 = std::max<float>(1.0f, std::min<float>(8.19e+03f, -1.0f + fConst19 * fRec49[0]));
			int iTemp47 = static_cast<int>(fTemp46);
			float fTemp48 = static_cast<float>(iTemp47);
			fRec19[0] = fVec10[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, iTemp47)))) & 8191] * (1.0f - fTemp46 + fTemp48) + (fTemp46 - fTemp48) * fVec10[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, faust_wrap_add(1, iTemp47))))) & 8191];
			float fRec20 = -(fTemp1 * fTemp2);
			float fRec21 = -(fTemp1 * fTemp45);
			float fTemp49 = fRec19[1] + fRec21;
			fVec11[IOTA0 & 32767] = fTemp49;
			fRec53[0] = fSlow13 - static_cast<float>((fSlow13 + fRec53[1]) >= 1.0f) + fRec53[1];
			float fTemp50 = 1.0f - 4.0f * std::fabs(0.375f - static_cast<float>((0.875f + fRec53[0]) >= 1.0f) + fRec53[0]);
			float fTemp51 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (0.0479f * fRec49[0] + 0.00055f * fTemp24 * fTemp50 * (1.5f - 0.5f * SteelPlateDsp_faustpower2_f(fTemp50)))));
			int iTemp52 = static_cast<int>(fTemp51);
			float fTemp53 = static_cast<float>(iTemp52);
			float fTemp54 = fVec11[(faust_wrap_sub(IOTA0, std::min<int>(32767, std::max<int>(0, iTemp52)))) & 32767] * (1.0f - fTemp51 + fTemp53) + (fTemp51 - fTemp53) * fVec11[(faust_wrap_sub(IOTA0, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp52))))) & 32767];
			fRec22[0] = fConst10 * fRec22[1] + fConst11 * fTemp54;
			float fTemp55 = fRec10[1] + fRec15;
			fVec12[IOTA0 & 16383] = fTemp55;
			fRec54[0] = fSlow14 - static_cast<float>((fSlow14 + fRec54[1]) >= 1.0f) + fRec54[1];
			float fTemp56 = 1.0f - 4.0f * std::fabs(-0.25f - static_cast<float>((0.25f + fRec54[0]) >= 1.0f) + fRec54[0]);
			float fTemp57 = std::max<float>(1.0f, std::min<float>(16382.0f, fConst0 * (0.0263f * fRec49[0] + 0.00055f * fTemp24 * fTemp56 * (1.5f - 0.5f * SteelPlateDsp_faustpower2_f(fTemp56)))));
			int iTemp58 = static_cast<int>(fTemp57);
			float fTemp59 = static_cast<float>(iTemp58);
			float fTemp60 = fVec12[(faust_wrap_sub(IOTA0, std::min<int>(16383, std::max<int>(0, iTemp58)))) & 16383] * (1.0f - fTemp57 + fTemp59) + (fTemp57 - fTemp59) * fVec12[(faust_wrap_sub(IOTA0, std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp58))))) & 16383];
			fRec23[0] = fConst10 * fRec23[1] + fConst11 * fTemp60;
			fRec24[0] = fConst14 * fRec24[1] + fConst15 * (fTemp54 - fRec22[0]);
			float fTemp61 = fRec2[1] + fRec13;
			fVec13[IOTA0 & 8191] = fTemp61;
			fRec55[0] = fSlow15 - static_cast<float>((fSlow15 + fRec55[1]) >= 1.0f) + fRec55[1];
			float fTemp62 = 1.0f - 4.0f * std::fabs(-0.5f - static_cast<float>(fRec55[0] >= 1.0f) + fRec55[0]);
			float fTemp63 = std::max<float>(1.0f, std::min<float>(8.19e+03f, fConst0 * (0.0193f * fRec49[0] + 0.00055f * fTemp24 * fTemp62 * (1.5f - 0.5f * SteelPlateDsp_faustpower2_f(fTemp62)))));
			int iTemp64 = static_cast<int>(fTemp63);
			float fTemp65 = static_cast<float>(iTemp64);
			float fTemp66 = fVec13[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, iTemp64)))) & 8191] * (1.0f - fTemp63 + fTemp65) + (fTemp63 - fTemp65) * fVec13[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, faust_wrap_add(1, iTemp64))))) & 8191];
			fRec25[0] = fConst10 * fRec25[1] + fConst11 * fTemp66;
			fRec26[0] = fConst14 * fRec26[1] + fConst15 * (fTemp66 - fRec25[0]);
			float fTemp67 = fRec22[0] + fRec24[0];
			fRec27[0] = fSlow11 * fRec27[1] + fSlow12 * (fTemp54 - fTemp67);
			float fTemp68 = fRec5[1] + fRec8;
			fVec14[IOTA0 & 32767] = fTemp68;
			fRec56[0] = fSlow16 - static_cast<float>((fSlow16 + fRec56[1]) >= 1.0f) + fRec56[1];
			float fTemp69 = 1.0f - 4.0f * std::fabs(0.25f - static_cast<float>((0.75f + fRec56[0]) >= 1.0f) + fRec56[0]);
			float fTemp70 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (0.0431f * fRec49[0] + 0.00055f * fTemp24 * fTemp69 * (1.5f - 0.5f * SteelPlateDsp_faustpower2_f(fTemp69)))));
			int iTemp71 = static_cast<int>(fTemp70);
			float fTemp72 = static_cast<float>(iTemp71);
			float fTemp73 = fVec14[(faust_wrap_sub(IOTA0, std::min<int>(32767, std::max<int>(0, iTemp71)))) & 32767] * (1.0f - fTemp70 + fTemp72) + (fTemp70 - fTemp72) * fVec14[(faust_wrap_sub(IOTA0, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp71))))) & 32767];
			fRec28[0] = fConst10 * fRec28[1] + fConst11 * fTemp73;
			float fTemp74 = fRec25[0] + fRec26[0];
			fRec29[0] = fSlow11 * fRec29[1] + fSlow12 * (fTemp66 - fTemp74);
			float fTemp75 = fRec16[1] + fRec12;
			fVec15[IOTA0 & 16383] = fTemp75;
			fRec57[0] = fSlow17 - static_cast<float>((fSlow17 + fRec57[1]) >= 1.0f) + fRec57[1];
			float fTemp76 = 1.0f - 4.0f * std::fabs(-0.125f - static_cast<float>((0.375f + fRec57[0]) >= 1.0f) + fRec57[0]);
			float fTemp77 = std::max<float>(1.0f, std::min<float>(16382.0f, fConst0 * (0.0299f * fRec49[0] + 0.00055f * fTemp24 * fTemp76 * (1.5f - 0.5f * SteelPlateDsp_faustpower2_f(fTemp76)))));
			int iTemp78 = static_cast<int>(fTemp77);
			float fTemp79 = static_cast<float>(iTemp78);
			float fTemp80 = fVec15[(faust_wrap_sub(IOTA0, std::min<int>(16383, std::max<int>(0, iTemp78)))) & 16383] * (1.0f - fTemp77 + fTemp79) + (fTemp77 - fTemp79) * fVec15[(faust_wrap_sub(IOTA0, std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp78))))) & 16383];
			fRec30[0] = fConst10 * fRec30[1] + fConst11 * fTemp80;
			fRec31[0] = fConst14 * fRec31[1] + fConst15 * (fTemp60 - fRec23[0]);
			float fTemp81 = fRec23[0] + fRec31[0];
			fRec32[0] = fSlow11 * fRec32[1] + fSlow12 * (fTemp60 - fTemp81);
			float fTemp82 = fRec0[1] + fRec20;
			fVec16[IOTA0 & 16383] = fTemp82;
			fRec58[0] = fSlow18 - static_cast<float>((fSlow18 + fRec58[1]) >= 1.0f) + fRec58[1];
			float fTemp83 = 1.0f - 4.0f * std::fabs(-0.375f - static_cast<float>((0.125f + fRec58[0]) >= 1.0f) + fRec58[0]);
			float fTemp84 = std::max<float>(1.0f, std::min<float>(16382.0f, fConst0 * (0.0227f * fRec49[0] + 0.00055f * fTemp24 * fTemp83 * (1.5f - 0.5f * SteelPlateDsp_faustpower2_f(fTemp83)))));
			int iTemp85 = static_cast<int>(fTemp84);
			float fTemp86 = static_cast<float>(iTemp85);
			float fTemp87 = fVec16[(faust_wrap_sub(IOTA0, std::min<int>(16383, std::max<int>(0, iTemp85)))) & 16383] * (1.0f - fTemp84 + fTemp86) + (fTemp84 - fTemp86) * fVec16[(faust_wrap_sub(IOTA0, std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp85))))) & 16383];
			fRec33[0] = fConst10 * fRec33[1] + fConst11 * fTemp87;
			fRec34[0] = fConst14 * fRec34[1] + fConst15 * (fTemp73 - fRec28[0]);
			fRec35[0] = fConst14 * fRec35[1] + fConst15 * (fTemp80 - fRec30[0]);
			fRec36[0] = fConst14 * fRec36[1] + fConst15 * (fTemp87 - fRec33[0]);
			float fTemp88 = fRec33[0] + fRec36[0];
			fRec37[0] = fSlow11 * fRec37[1] + fSlow12 * (fTemp87 - fTemp88);
			float fTemp89 = fRec28[0] + fRec34[0];
			fRec38[0] = fSlow11 * fRec38[1] + fSlow12 * (fTemp73 - fTemp89);
			float fTemp90 = fRec30[0] + fRec35[0];
			fRec39[0] = fSlow11 * fRec39[1] + fSlow12 * (fTemp80 - fTemp90);
			float fTemp91 = fConst27 * fRec59[1];
			float fTemp92 = fConst28 * fRec60[1];
			float fTemp93 = fConst29 * fRec61[1];
			float fTemp94 = fConst30 * fRec62[1];
			float fTemp95 = fConst31 * fRec63[1];
			float fTemp96 = fConst32 * fRec64[1];
			float fTemp97 = fConst33 * fRec65[1];
			float fTemp98 = fConst34 * fRec66[1];
			float fTemp99 = fConst35 * fRec67[1];
			float fTemp100 = fConst36 * fRec68[1];
			float fTemp101 = fConst37 * fRec69[1];
			float fTemp102 = fConst38 * fRec70[1];
			float fTemp103 = fConst39 * fRec71[1];
			float fTemp104 = fConst40 * fRec72[1];
			float fTemp105 = fConst41 * fRec73[1];
			float fTemp106 = fConst42 * fRec74[1];
			fRec75[0] = ((iTemp0) ? fSlow20 : fSlow21 + fConst1 * fRec75[1]);
			float fTemp107 = std::max<float>(0.0f, std::min<float>(1.0f, fRec75[0]));
			fRec76[0] = ((iTemp0) ? fSlow22 : fSlow23 + fConst1 * fRec76[1]);
			float fTemp108 = std::max<float>(0.0f, std::min<float>(1.0f, fRec76[0]));
			float fTemp109 = std::max<float>(0.0f, std::min<float>(1.0f, 1.0f + fTemp108 * (-1.0f + 0.35f * fTemp107)));
			fRec74[0] = static_cast<float>(input0[i0]) * fTemp109 - fSlow19 * (fSlow19 * fRec74[2] - fTemp106);
			fRec73[0] = fRec74[2] + fSlow19 * (fSlow19 * fRec74[0] - fTemp106 - (fSlow19 * fRec73[2] - fTemp105));
			fRec72[0] = fRec73[2] + fSlow19 * (fSlow19 * fRec73[0] - fTemp105 - (fSlow19 * fRec72[2] - fTemp104));
			fRec71[0] = fRec72[2] + fSlow19 * (fSlow19 * fRec72[0] - fTemp104 - (fSlow19 * fRec71[2] - fTemp103));
			fRec70[0] = fRec71[2] + fSlow19 * (fSlow19 * fRec71[0] - fTemp103 - (fSlow19 * fRec70[2] - fTemp102));
			fRec69[0] = fRec70[2] + fSlow19 * (fSlow19 * fRec70[0] - fTemp102 - (fSlow19 * fRec69[2] - fTemp101));
			fRec68[0] = fRec69[2] + fSlow19 * (fSlow19 * fRec69[0] - fTemp101 - (fSlow19 * fRec68[2] - fTemp100));
			fRec67[0] = fRec68[2] + fSlow19 * (fSlow19 * fRec68[0] - fTemp100 - (fSlow19 * fRec67[2] - fTemp99));
			fRec66[0] = fRec67[2] + fSlow19 * (fSlow19 * fRec67[0] - fTemp99 - (fSlow19 * fRec66[2] - fTemp98));
			fRec65[0] = fRec66[2] + fSlow19 * (fSlow19 * fRec66[0] - fTemp98 - (fSlow19 * fRec65[2] - fTemp97));
			fRec64[0] = fRec65[2] + fSlow19 * (fSlow19 * fRec65[0] - fTemp97 - (fSlow19 * fRec64[2] - fTemp96));
			fRec63[0] = fRec64[2] + fSlow19 * (fSlow19 * fRec64[0] - fTemp96 - (fSlow19 * fRec63[2] - fTemp95));
			fRec62[0] = fRec63[2] + fSlow19 * (fSlow19 * fRec63[0] - fTemp95 - (fSlow19 * fRec62[2] - fTemp94));
			fRec61[0] = fRec62[2] + fSlow19 * (fSlow19 * fRec62[0] - fTemp94 - (fSlow19 * fRec61[2] - fTemp93));
			fRec60[0] = fRec61[2] + fSlow19 * (fSlow19 * fRec61[0] - fTemp93 - (fSlow19 * fRec60[2] - fTemp92));
			fRec59[0] = fRec60[2] + fSlow19 * (fSlow19 * fRec60[0] - fTemp92 - (fSlow19 * fRec59[2] - fTemp91));
			float fTemp110 = 0.35f + 0.38f * fRec48[0];
			float fTemp111 = fSlow19 * (fSlow19 * fRec59[0] - fTemp91) + fTemp110 * fRec77[1] + fRec59[2];
			fVec17[IOTA0 & 2047] = fTemp111;
			float fTemp112 = std::max<float>(1.0f, std::min<float>(2046.0f, -1.0f + fConst43 * fRec49[0]));
			int iTemp113 = static_cast<int>(fTemp112);
			float fTemp114 = static_cast<float>(iTemp113);
			fRec77[0] = fVec17[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, iTemp113)))) & 2047] * (1.0f - fTemp112 + fTemp114) + (fTemp112 - fTemp114) * fVec17[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, faust_wrap_add(1, iTemp113))))) & 2047];
			float fTemp115 = fRec77[1] + fTemp110 * (0.88f * fRec78[1] - fTemp111);
			fVec18[IOTA0 & 2047] = fTemp115;
			float fTemp116 = std::max<float>(1.0f, std::min<float>(2046.0f, -1.0f + fConst44 * fRec49[0]));
			int iTemp117 = static_cast<int>(fTemp116);
			float fTemp118 = static_cast<float>(iTemp117);
			fRec78[0] = fVec18[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, iTemp117)))) & 2047] * (1.0f - fTemp116 + fTemp118) + (fTemp116 - fTemp118) * fVec18[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, faust_wrap_add(1, iTemp117))))) & 2047];
			float fTemp119 = 0.88f * fTemp110 * fTemp115;
			float fTemp120 = fRec78[1] - fTemp119;
			float fTemp121 = fSlow33 * fRec22[0] + fSlow31 * fRec24[0] + fSlow29 * fRec27[0] + fSlow27 * (fTemp54 - (fTemp67 + fRec27[0]));
			float fTemp122 = fSlow37 * fRec30[0] + fSlow36 * fRec35[0] + fSlow35 * fRec39[0] + fSlow34 * (fTemp80 - (fTemp90 + fRec39[0]));
			float fTemp123 = fTemp122 - fTemp121;
			float fTemp124 = fSlow41 * fRec9[0] + fSlow40 * fRec17[0] + fSlow39 * fRec18[0] + fSlow38 * (fTemp34 - (fTemp44 + fRec18[0]));
			float fTemp125 = fSlow45 * fRec33[0] + fSlow44 * fRec36[0] + fSlow43 * fRec37[0] + fSlow42 * (fTemp87 - (fTemp88 + fRec37[0]));
			float fTemp126 = fTemp125 - fTemp124;
			float fTemp127 = fTemp126 + fTemp123;
			float fTemp128 = fSlow49 * fRec28[0] + fSlow48 * fRec34[0] + fSlow47 * fRec38[0] + fSlow46 * (fTemp73 - (fTemp89 + fRec38[0]));
			float fTemp129 = fSlow53 * fRec23[0] + fSlow52 * fRec31[0] + fSlow51 * fRec32[0] + fSlow50 * (fTemp60 - (fTemp81 + fRec32[0]));
			float fTemp130 = fTemp129 - fTemp128;
			float fTemp131 = fSlow57 * fRec7[0] + fSlow56 * fRec11[0] + fSlow55 * fRec14[0] + fSlow54 * (fTemp28 - (fTemp40 + fRec14[0]));
			float fTemp132 = fSlow61 * fRec25[0] + fSlow60 * fRec26[0] + fSlow59 * fRec29[0] + fSlow58 * (fTemp66 - (fTemp74 + fRec29[0]));
			float fTemp133 = fTemp132 - fTemp131;
			float fTemp134 = fTemp133 + fTemp130;
			float fTemp135 = fTemp108 * (1.0f - 0.025f * fTemp107);
			float fTemp136 = 1.0f - fTemp135;
			float fTemp137 = fTemp80 - fTemp54;
			float fTemp138 = fTemp87 - fTemp34;
			float fTemp139 = fTemp138 + fTemp137;
			float fTemp140 = fTemp60 - fTemp73;
			float fTemp141 = fTemp66 - fTemp28;
			float fTemp142 = fTemp141 + fTemp140;
			fVec19[IOTA0 & 511] = fTemp135 * (fTemp142 - fTemp139) + fTemp136 * (fTemp134 - fTemp127);
			float fTemp143 = fVec19[(faust_wrap_sub(IOTA0, iConst45)) & 511];
			fVec20[IOTA0 & 511] = fTemp135 * (fTemp142 + fTemp139) + fTemp136 * (fTemp134 + fTemp127);
			float fTemp144 = fVec20[(faust_wrap_sub(IOTA0, iConst46)) & 511];
			float fTemp145 = fSlow65 * fTemp144 - fSlow64 * fTemp143;
			float fTemp146 = fTemp122 + fTemp121;
			float fTemp147 = fTemp125 + fTemp124;
			float fTemp148 = fTemp147 + fTemp146;
			float fTemp149 = fTemp129 + fTemp128;
			float fTemp150 = fTemp132 + fTemp131;
			float fTemp151 = fTemp150 + fTemp149;
			float fTemp152 = fTemp54 + fTemp80;
			float fTemp153 = fTemp34 + fTemp87;
			float fTemp154 = fTemp153 + fTemp152;
			float fTemp155 = fTemp60 + fTemp73;
			float fTemp156 = fTemp28 + fTemp66;
			float fTemp157 = fTemp156 + fTemp155;
			fVec21[IOTA0 & 127] = fTemp135 * (fTemp157 - fTemp154) + fTemp136 * (fTemp151 - fTemp148);
			float fTemp158 = fVec21[(faust_wrap_sub(IOTA0, iConst47)) & 127];
			fVec22[IOTA0 & 63] = fTemp135 * (fTemp157 + fTemp154) + fTemp136 * (fTemp151 + fTemp148);
			float fTemp159 = fVec22[(faust_wrap_sub(IOTA0, iConst48)) & 63];
			float fTemp160 = fSlow70 * fTemp159 - fSlow69 * fTemp158;
			float fTemp161 = fConst49 * fRec79[1];
			float fTemp162 = fConst50 * fRec80[1];
			float fTemp163 = fConst51 * fRec81[1];
			float fTemp164 = fConst52 * fRec82[1];
			float fTemp165 = fConst53 * fRec83[1];
			float fTemp166 = fConst54 * fRec84[1];
			float fTemp167 = fConst55 * fRec85[1];
			float fTemp168 = fConst56 * fRec86[1];
			float fTemp169 = fConst57 * fRec87[1];
			float fTemp170 = fConst58 * fRec88[1];
			float fTemp171 = fConst59 * fRec89[1];
			float fTemp172 = fConst60 * fRec90[1];
			float fTemp173 = fConst61 * fRec91[1];
			float fTemp174 = fConst62 * fRec92[1];
			float fTemp175 = fConst63 * fRec93[1];
			float fTemp176 = fConst64 * fRec94[1];
			fRec94[0] = static_cast<float>(input1[i0]) * fTemp109 - fSlow19 * (fSlow19 * fRec94[2] - fTemp176);
			fRec93[0] = fRec94[2] + fSlow19 * (fSlow19 * fRec94[0] - fTemp176 - (fSlow19 * fRec93[2] - fTemp175));
			fRec92[0] = fRec93[2] + fSlow19 * (fSlow19 * fRec93[0] - fTemp175 - (fSlow19 * fRec92[2] - fTemp174));
			fRec91[0] = fRec92[2] + fSlow19 * (fSlow19 * fRec92[0] - fTemp174 - (fSlow19 * fRec91[2] - fTemp173));
			fRec90[0] = fRec91[2] + fSlow19 * (fSlow19 * fRec91[0] - fTemp173 - (fSlow19 * fRec90[2] - fTemp172));
			fRec89[0] = fRec90[2] + fSlow19 * (fSlow19 * fRec90[0] - fTemp172 - (fSlow19 * fRec89[2] - fTemp171));
			fRec88[0] = fRec89[2] + fSlow19 * (fSlow19 * fRec89[0] - fTemp171 - (fSlow19 * fRec88[2] - fTemp170));
			fRec87[0] = fRec88[2] + fSlow19 * (fSlow19 * fRec88[0] - fTemp170 - (fSlow19 * fRec87[2] - fTemp169));
			fRec86[0] = fRec87[2] + fSlow19 * (fSlow19 * fRec87[0] - fTemp169 - (fSlow19 * fRec86[2] - fTemp168));
			fRec85[0] = fRec86[2] + fSlow19 * (fSlow19 * fRec86[0] - fTemp168 - (fSlow19 * fRec85[2] - fTemp167));
			fRec84[0] = fRec85[2] + fSlow19 * (fSlow19 * fRec85[0] - fTemp167 - (fSlow19 * fRec84[2] - fTemp166));
			fRec83[0] = fRec84[2] + fSlow19 * (fSlow19 * fRec84[0] - fTemp166 - (fSlow19 * fRec83[2] - fTemp165));
			fRec82[0] = fRec83[2] + fSlow19 * (fSlow19 * fRec83[0] - fTemp165 - (fSlow19 * fRec82[2] - fTemp164));
			fRec81[0] = fRec82[2] + fSlow19 * (fSlow19 * fRec82[0] - fTemp164 - (fSlow19 * fRec81[2] - fTemp163));
			fRec80[0] = fRec81[2] + fSlow19 * (fSlow19 * fRec81[0] - fTemp163 - (fSlow19 * fRec80[2] - fTemp162));
			fRec79[0] = fRec80[2] + fSlow19 * (fSlow19 * fRec80[0] - fTemp162 - (fSlow19 * fRec79[2] - fTemp161));
			float fTemp177 = fSlow19 * (fSlow19 * fRec79[0] - fTemp161) + fTemp110 * fRec95[1] + fRec79[2];
			fVec23[IOTA0 & 2047] = fTemp177;
			float fTemp178 = std::max<float>(1.0f, std::min<float>(2046.0f, -1.0f + fConst65 * fRec49[0]));
			int iTemp179 = static_cast<int>(fTemp178);
			float fTemp180 = static_cast<float>(iTemp179);
			fRec95[0] = fVec23[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, iTemp179)))) & 2047] * (1.0f - fTemp178 + fTemp180) + (fTemp178 - fTemp180) * fVec23[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, faust_wrap_add(1, iTemp179))))) & 2047];
			float fTemp181 = fRec95[1] + fTemp110 * (0.88f * fRec96[1] - fTemp177);
			fVec24[IOTA0 & 2047] = fTemp181;
			float fTemp182 = std::max<float>(1.0f, std::min<float>(2046.0f, -1.0f + fConst66 * fRec49[0]));
			int iTemp183 = static_cast<int>(fTemp182);
			float fTemp184 = static_cast<float>(iTemp183);
			fRec96[0] = fVec24[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, iTemp183)))) & 2047] * (1.0f - fTemp182 + fTemp184) + (fTemp182 - fTemp184) * fVec24[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, faust_wrap_add(1, iTemp183))))) & 2047];
			float fTemp185 = 0.88f * fTemp110 * fTemp181;
			float fTemp186 = fRec96[1] - fTemp185;
			fRec40[0] = 0.14f * fTemp186 + 0.35355338f * (fSlow71 * fTemp160 - fSlow67 * fTemp145) + 0.45f * fTemp120;
			float fTemp187 = fTemp126 - fTemp123;
			float fTemp188 = fTemp133 - fTemp130;
			float fTemp189 = fTemp138 - fTemp137;
			float fTemp190 = fTemp141 - fTemp140;
			fVec25[IOTA0 & 1023] = fTemp135 * (fTemp190 - fTemp189) + fTemp136 * (fTemp188 - fTemp187);
			float fTemp191 = fVec25[(faust_wrap_sub(IOTA0, iConst67)) & 1023];
			fVec26[IOTA0 & 511] = fTemp135 * (fTemp190 + fTemp189) + fTemp136 * (fTemp188 + fTemp187);
			float fTemp192 = fVec26[(faust_wrap_sub(IOTA0, iConst68)) & 511];
			float fTemp193 = fSlow74 * fTemp192 - fSlow73 * fTemp191;
			float fTemp194 = fTemp147 - fTemp146;
			float fTemp195 = fTemp150 - fTemp149;
			float fTemp196 = fTemp153 - fTemp152;
			float fTemp197 = fTemp156 - fTemp155;
			fVec27[IOTA0 & 255] = fTemp135 * (fTemp197 - fTemp196) + fTemp136 * (fTemp195 - fTemp194);
			float fTemp198 = fVec27[(faust_wrap_sub(IOTA0, iConst69)) & 255];
			fVec28[IOTA0 & 255] = fTemp135 * (fTemp197 + fTemp196) + fTemp136 * (fTemp195 + fTemp194);
			float fTemp199 = fVec28[(faust_wrap_sub(IOTA0, iConst70)) & 255];
			float fTemp200 = fSlow79 * fTemp199 - fSlow78 * fTemp198;
			fRec41[0] = 0.35355338f * (fSlow80 * fTemp200 + fSlow76 * fTemp193) + 0.15f * fTemp120 + 0.42f * fTemp186;
			float fTemp201 = fTemp119 - fRec78[1];
			float fTemp202 = fSlow73 * fTemp192 + fSlow74 * fTemp191;
			float fTemp203 = fSlow78 * fTemp199 + fSlow79 * fTemp198;
			float fTemp204 = fTemp185 - fRec96[1];
			fRec42[0] = 0.13f * fTemp204 + 0.35355338f * (fSlow83 * fTemp203 - fSlow82 * fTemp202) + 0.4f * fTemp201;
			float fTemp205 = fSlow64 * fTemp144 + fSlow65 * fTemp143;
			float fTemp206 = fSlow69 * fTemp159 + fSlow70 * fTemp158;
			fRec43[0] = 0.35355338f * (fSlow86 * fTemp206 - fSlow85 * fTemp205) + 0.43f * fTemp201 + 0.12f * fTemp204;
			fRec44[0] = 0.35355338f * (fSlow85 * fTemp206 + fSlow86 * fTemp205) + 0.12f * fTemp201 + 0.43f * fTemp204;
			fRec45[0] = 0.35355338f * (fSlow76 * fTemp200 - fSlow80 * fTemp193) + 0.42f * fTemp120 + 0.15f * fTemp186;
			fRec46[0] = 0.35355338f * (fSlow82 * fTemp203 + fSlow83 * fTemp202) + 0.13f * fTemp201 + 0.4f * fTemp204;
			fRec47[0] = 0.35355338f * (fSlow67 * fTemp160 + fSlow71 * fTemp145) + 0.14f * fTemp120 + 0.45f * fTemp186;
			output0[i0] = static_cast<FAUSTFLOAT>(0.78f * (0.44f * fRec40[0] + 0.4f * fRec45[0] - (0.42f * fRec43[0] + 0.38f * fRec42[0])));
			output1[i0] = static_cast<FAUSTFLOAT>(0.78f * (0.44f * fRec47[0] + 0.4f * fRec41[0] - (0.42f * fRec44[0] + 0.38f * fRec46[0])));
			iVec0[1] = iVec0[0];
			fRec48[1] = fRec48[0];
			IOTA0 = faust_wrap_add(IOTA0, 1);
			fRec49[1] = fRec49[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fRec2[1] = fRec2[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec50[1] = fRec50[0];
			fRec51[1] = fRec51[0];
			fRec7[1] = fRec7[0];
			fRec52[1] = fRec52[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec14[1] = fRec14[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fRec53[1] = fRec53[0];
			fRec22[1] = fRec22[0];
			fRec54[1] = fRec54[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec55[1] = fRec55[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec56[1] = fRec56[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec57[1] = fRec57[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec58[1] = fRec58[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec39[1] = fRec39[0];
			fRec75[1] = fRec75[0];
			fRec76[1] = fRec76[0];
			fRec74[2] = fRec74[1];
			fRec74[1] = fRec74[0];
			fRec73[2] = fRec73[1];
			fRec73[1] = fRec73[0];
			fRec72[2] = fRec72[1];
			fRec72[1] = fRec72[0];
			fRec71[2] = fRec71[1];
			fRec71[1] = fRec71[0];
			fRec70[2] = fRec70[1];
			fRec70[1] = fRec70[0];
			fRec69[2] = fRec69[1];
			fRec69[1] = fRec69[0];
			fRec68[2] = fRec68[1];
			fRec68[1] = fRec68[0];
			fRec67[2] = fRec67[1];
			fRec67[1] = fRec67[0];
			fRec66[2] = fRec66[1];
			fRec66[1] = fRec66[0];
			fRec65[2] = fRec65[1];
			fRec65[1] = fRec65[0];
			fRec64[2] = fRec64[1];
			fRec64[1] = fRec64[0];
			fRec63[2] = fRec63[1];
			fRec63[1] = fRec63[0];
			fRec62[2] = fRec62[1];
			fRec62[1] = fRec62[0];
			fRec61[2] = fRec61[1];
			fRec61[1] = fRec61[0];
			fRec60[2] = fRec60[1];
			fRec60[1] = fRec60[0];
			fRec59[2] = fRec59[1];
			fRec59[1] = fRec59[0];
			fRec77[1] = fRec77[0];
			fRec78[1] = fRec78[0];
			fRec94[2] = fRec94[1];
			fRec94[1] = fRec94[0];
			fRec93[2] = fRec93[1];
			fRec93[1] = fRec93[0];
			fRec92[2] = fRec92[1];
			fRec92[1] = fRec92[0];
			fRec91[2] = fRec91[1];
			fRec91[1] = fRec91[0];
			fRec90[2] = fRec90[1];
			fRec90[1] = fRec90[0];
			fRec89[2] = fRec89[1];
			fRec89[1] = fRec89[0];
			fRec88[2] = fRec88[1];
			fRec88[1] = fRec88[0];
			fRec87[2] = fRec87[1];
			fRec87[1] = fRec87[0];
			fRec86[2] = fRec86[1];
			fRec86[1] = fRec86[0];
			fRec85[2] = fRec85[1];
			fRec85[1] = fRec85[0];
			fRec84[2] = fRec84[1];
			fRec84[1] = fRec84[0];
			fRec83[2] = fRec83[1];
			fRec83[1] = fRec83[0];
			fRec82[2] = fRec82[1];
			fRec82[1] = fRec82[0];
			fRec81[2] = fRec81[1];
			fRec81[1] = fRec81[0];
			fRec80[2] = fRec80[1];
			fRec80[1] = fRec80[0];
			fRec79[2] = fRec79[1];
			fRec79[1] = fRec79[0];
			fRec95[1] = fRec95[0];
			fRec96[1] = fRec96[0];
			fRec40[1] = fRec40[0];
			fRec41[1] = fRec41[0];
			fRec42[1] = fRec42[0];
			fRec43[1] = fRec43[0];
			fRec44[1] = fRec44[0];
			fRec45[1] = fRec45[0];
			fRec46[1] = fRec46[0];
			fRec47[1] = fRec47[0];
		}
	}

};

#endif
