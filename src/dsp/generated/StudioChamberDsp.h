/* ------------------------------------------------------------
name: "studio_chamber"
Code generated with Faust 2.88.0 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 1 -cn StudioChamberDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __StudioChamberDsp_H__
#define  __StudioChamberDsp_H__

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
#define FAUSTCLASS StudioChamberDsp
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

static float StudioChamberDsp_faustpower2_f(float value) {
	return value * value;
}

class StudioChamberDsp : public dsp {
	
 private:
	
	int IOTA0;
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec64[2];
	float fConst2;
	FAUSTFLOAT fHslider1;
	float fConst3;
	float fRec65[2];
	FAUSTFLOAT fHslider2;
	float fRec66[2];
	float fConst4;
	float fConst5;
	float fConst6;
	float fRec0[2];
	float fConst7;
	float fRec67[2];
	float fRec1[2];
	float fConst8;
	float fRec68[2];
	float fRec2[2];
	float fConst9;
	float fRec69[2];
	float fRec3[2];
	float fRec4[2];
	float fConst10;
	float fConst11;
	float fRec5[2];
	float fConst12;
	FAUSTFLOAT fHslider3;
	float fConst13;
	float fRec6[2];
	float fConst14;
	float fRec70[2];
	float fRec7[2];
	float fRec8[2];
	float fConst15;
	float fRec71[2];
	float fRec9[2];
	float fConst16;
	float fRec72[2];
	float fRec10[2];
	float fRec11[2];
	float fRec12[2];
	float fRec13[2];
	float fConst17;
	float fRec73[2];
	float fRec14[2];
	float fRec15[2];
	float fRec16[2];
	float fRec17[2];
	float fRec18[2];
	float fRec19[2];
	float fRec20[2];
	float fRec21[2];
	float fRec22[2];
	float fRec23[2];
	float fRec24[2];
	float fRec25[2];
	float fRec26[2];
	float fRec27[2];
	float fRec28[2];
	float fRec29[2];
	float fRec30[2];
	float fRec31[2];
	float fRec32[2];
	float fRec33[2];
	float fRec34[2];
	float fRec35[2];
	float fRec36[2];
	float fRec37[2];
	float fRec38[2];
	float fRec39[2];
	float fRec40[2];
	float fRec41[2];
	float fRec42[2];
	float fRec43[2];
	float fRec44[2];
	float fRec45[2];
	float fRec46[2];
	float fRec47[2];
	FAUSTFLOAT fHslider4;
	float fRec74[2];
	FAUSTFLOAT fHslider5;
	float fRec75[2];
	FAUSTFLOAT fHslider6;
	float fRec76[2];
	FAUSTFLOAT fHslider7;
	float fRec78[2];
	float fVec1[2048];
	float fConst18;
	float fRec77[2];
	float fVec2[2048];
	float fConst19;
	float fRec79[2];
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT fHslider9;
	FAUSTFLOAT fHslider10;
	FAUSTFLOAT fHslider11;
	float fVec3[512];
	int iConst20;
	float fVec4[512];
	int iConst21;
	float fVec5[128];
	int iConst22;
	float fVec6[64];
	int iConst23;
	float fVec7[512];
	float fVec8[512];
	float fVec9[128];
	float fVec10[64];
	float fRec48[65536];
	float fRec49[32768];
	float fVec11[2048];
	float fConst24;
	float fRec81[2];
	float fVec12[2048];
	float fConst25;
	float fRec80[2];
	float fRec50[16384];
	float fVec13[1024];
	int iConst26;
	float fVec14[512];
	int iConst27;
	float fVec15[256];
	int iConst28;
	float fVec16[256];
	int iConst29;
	float fVec17[1024];
	float fVec18[512];
	float fVec19[256];
	float fVec20[256];
	float fRec51[65536];
	float fRec52[32768];
	float fRec53[65536];
	float fRec54[32768];
	float fRec55[32768];
	float fRec56[32768];
	float fRec57[32768];
	float fRec58[32768];
	float fRec59[16384];
	float fRec60[16384];
	float fRec61[65536];
	float fRec62[65536];
	float fRec63[65536];
	
 public:
	StudioChamberDsp() {
	}
	
	StudioChamberDsp(const StudioChamberDsp&) = default;
	
	virtual ~StudioChamberDsp() = default;
	
	StudioChamberDsp& operator=(const StudioChamberDsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.23.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 1 -cn StudioChamberDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("delays.lib/name", "Faust Delay Library");
		m->declare("delays.lib/version", "1.2.0");
		m->declare("filename", "studio_chamber.dsp");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("name", "studio_chamber");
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
		fConst1 = 1.19f / fConst0;
		fConst2 = std::exp(-(5e+01f / fConst0));
		fConst3 = 1.0f - fConst2;
		fConst4 = 0.47f * fConst0;
		fConst5 = std::exp(-(6.2831855f * (std::max<float>(2e+01f, std::min<float>(fConst4, 165.0f)) / fConst0)));
		fConst6 = 1.0f - fConst5;
		fConst7 = 0.89f / fConst0;
		fConst8 = 0.97f / fConst0;
		fConst9 = 1.13f / fConst0;
		fConst10 = std::exp(-(6.2831855f * (std::max<float>(2e+01f, std::min<float>(fConst4, 7.2e+02f)) / fConst0)));
		fConst11 = 1.0f - fConst10;
		fConst12 = 0.48f * fConst0;
		fConst13 = 6.2831855f / fConst0;
		fConst14 = 1.07f / fConst0;
		fConst15 = 0.93f / fConst0;
		fConst16 = 1.0f / fConst0;
		fConst17 = 1.23f / fConst0;
		fConst18 = 0.00211f * fConst0;
		fConst19 = 0.00419f * fConst0;
		iConst20 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0020208333f * fConst0 + 0.5f)))));
		iConst21 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0014791667f * fConst0 + 0.5f)))));
		iConst22 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.00047916666f * fConst0 + 0.5f)))));
		iConst23 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.00027083332f * fConst0 + 0.5f)))));
		fConst24 = 0.00257f * fConst0;
		fConst25 = 0.00479f * fConst0;
		iConst26 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0033958333f * fConst0 + 0.5f)))));
		iConst27 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0026458334f * fConst0 + 0.5f)))));
		iConst28 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0011041666f * fConst0 + 0.5f)))));
		iConst29 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.00077083334f * fConst0 + 0.5f)))));
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(0.4f);
		fHslider1 = static_cast<FAUSTFLOAT>(18.0f);
		fHslider2 = static_cast<FAUSTFLOAT>(1e+02f);
		fHslider3 = static_cast<FAUSTFLOAT>(7.5e+03f);
		fHslider4 = static_cast<FAUSTFLOAT>(45.0f);
		fHslider5 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider6 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider7 = static_cast<FAUSTFLOAT>(8e+01f);
		fHslider8 = static_cast<FAUSTFLOAT>(0.85f);
		fHslider9 = static_cast<FAUSTFLOAT>(2.2f);
		fHslider10 = static_cast<FAUSTFLOAT>(1.05f);
		fHslider11 = static_cast<FAUSTFLOAT>(1.1f);
	}
	
	virtual void instanceClear() {
		IOTA0 = 0;
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			fRec64[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			fRec65[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fRec66[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fRec0[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec67[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fRec1[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fRec68[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fRec2[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fRec69[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fRec3[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fRec4[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fRec5[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec6[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fRec70[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec7[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec8[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fRec71[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fRec9[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			fRec72[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fRec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fRec11[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			fRec12[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			fRec13[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fRec73[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = faust_wrap_add(l25, 1)) {
			fRec14[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			fRec15[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = faust_wrap_add(l27, 1)) {
			fRec16[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = faust_wrap_add(l28, 1)) {
			fRec17[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = faust_wrap_add(l29, 1)) {
			fRec18[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = faust_wrap_add(l30, 1)) {
			fRec19[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			fRec20[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = faust_wrap_add(l32, 1)) {
			fRec21[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = faust_wrap_add(l33, 1)) {
			fRec22[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = faust_wrap_add(l34, 1)) {
			fRec23[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = faust_wrap_add(l35, 1)) {
			fRec24[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = faust_wrap_add(l36, 1)) {
			fRec25[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = faust_wrap_add(l37, 1)) {
			fRec26[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = faust_wrap_add(l38, 1)) {
			fRec27[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = faust_wrap_add(l39, 1)) {
			fRec28[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = faust_wrap_add(l40, 1)) {
			fRec29[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = faust_wrap_add(l41, 1)) {
			fRec30[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = faust_wrap_add(l42, 1)) {
			fRec31[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = faust_wrap_add(l43, 1)) {
			fRec32[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = faust_wrap_add(l44, 1)) {
			fRec33[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = faust_wrap_add(l45, 1)) {
			fRec34[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = faust_wrap_add(l46, 1)) {
			fRec35[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = faust_wrap_add(l47, 1)) {
			fRec36[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = faust_wrap_add(l48, 1)) {
			fRec37[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = faust_wrap_add(l49, 1)) {
			fRec38[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = faust_wrap_add(l50, 1)) {
			fRec39[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = faust_wrap_add(l51, 1)) {
			fRec40[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = faust_wrap_add(l52, 1)) {
			fRec41[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = faust_wrap_add(l53, 1)) {
			fRec42[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = faust_wrap_add(l54, 1)) {
			fRec43[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = faust_wrap_add(l55, 1)) {
			fRec44[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = faust_wrap_add(l56, 1)) {
			fRec45[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = faust_wrap_add(l57, 1)) {
			fRec46[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = faust_wrap_add(l58, 1)) {
			fRec47[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = faust_wrap_add(l59, 1)) {
			fRec74[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = faust_wrap_add(l60, 1)) {
			fRec75[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = faust_wrap_add(l61, 1)) {
			fRec76[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = faust_wrap_add(l62, 1)) {
			fRec78[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2048; l63 = faust_wrap_add(l63, 1)) {
			fVec1[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = faust_wrap_add(l64, 1)) {
			fRec77[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2048; l65 = faust_wrap_add(l65, 1)) {
			fVec2[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = faust_wrap_add(l66, 1)) {
			fRec79[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 512; l67 = faust_wrap_add(l67, 1)) {
			fVec3[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 512; l68 = faust_wrap_add(l68, 1)) {
			fVec4[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 128; l69 = faust_wrap_add(l69, 1)) {
			fVec5[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 64; l70 = faust_wrap_add(l70, 1)) {
			fVec6[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 512; l71 = faust_wrap_add(l71, 1)) {
			fVec7[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 512; l72 = faust_wrap_add(l72, 1)) {
			fVec8[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 128; l73 = faust_wrap_add(l73, 1)) {
			fVec9[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 64; l74 = faust_wrap_add(l74, 1)) {
			fVec10[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 65536; l75 = faust_wrap_add(l75, 1)) {
			fRec48[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 32768; l76 = faust_wrap_add(l76, 1)) {
			fRec49[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2048; l77 = faust_wrap_add(l77, 1)) {
			fVec11[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = faust_wrap_add(l78, 1)) {
			fRec81[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2048; l79 = faust_wrap_add(l79, 1)) {
			fVec12[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = faust_wrap_add(l80, 1)) {
			fRec80[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 16384; l81 = faust_wrap_add(l81, 1)) {
			fRec50[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 1024; l82 = faust_wrap_add(l82, 1)) {
			fVec13[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 512; l83 = faust_wrap_add(l83, 1)) {
			fVec14[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 256; l84 = faust_wrap_add(l84, 1)) {
			fVec15[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 256; l85 = faust_wrap_add(l85, 1)) {
			fVec16[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 1024; l86 = faust_wrap_add(l86, 1)) {
			fVec17[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 512; l87 = faust_wrap_add(l87, 1)) {
			fVec18[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 256; l88 = faust_wrap_add(l88, 1)) {
			fVec19[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 256; l89 = faust_wrap_add(l89, 1)) {
			fVec20[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 65536; l90 = faust_wrap_add(l90, 1)) {
			fRec51[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 32768; l91 = faust_wrap_add(l91, 1)) {
			fRec52[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 65536; l92 = faust_wrap_add(l92, 1)) {
			fRec53[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 32768; l93 = faust_wrap_add(l93, 1)) {
			fRec54[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 32768; l94 = faust_wrap_add(l94, 1)) {
			fRec55[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 32768; l95 = faust_wrap_add(l95, 1)) {
			fRec56[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 32768; l96 = faust_wrap_add(l96, 1)) {
			fRec57[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 32768; l97 = faust_wrap_add(l97, 1)) {
			fRec58[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 16384; l98 = faust_wrap_add(l98, 1)) {
			fRec59[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 16384; l99 = faust_wrap_add(l99, 1)) {
			fRec60[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 65536; l100 = faust_wrap_add(l100, 1)) {
			fRec61[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 65536; l101 = faust_wrap_add(l101, 1)) {
			fRec62[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 65536; l102 = faust_wrap_add(l102, 1)) {
			fRec63[l102] = 0.0f;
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
	
	virtual StudioChamberDsp* clone() {
		return new StudioChamberDsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("studio_chamber");
		ui_interface->addHorizontalSlider("character", &fHslider4, FAUSTFLOAT(45.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("damp_air", &fHslider3, FAUSTFLOAT(7.5e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.8e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("damp_hmid", &fHslider8, FAUSTFLOAT(0.85f), FAUSTFLOAT(0.3f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("damp_lmid", &fHslider10, FAUSTFLOAT(1.05f), FAUSTFLOAT(0.4f), FAUSTFLOAT(1.8f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("damp_sub", &fHslider11, FAUSTFLOAT(1.1f), FAUSTFLOAT(0.3f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("decay", &fHslider9, FAUSTFLOAT(2.2f), FAUSTFLOAT(0.15f), FAUSTFLOAT(25.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("diffusion", &fHslider7, FAUSTFLOAT(8e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("freeze", &fHslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("mod_depth", &fHslider1, FAUSTFLOAT(18.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("mod_rate", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("overdub", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("size", &fHslider2, FAUSTFLOAT(1e+02f), FAUSTFLOAT(25.0f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(0.1f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = static_cast<float>(fHslider0);
		float fSlow1 = std::max<float>(0.0f, std::min<float>(0.25f, fConst1 * fSlow0));
		float fSlow2 = static_cast<float>(fHslider1);
		float fSlow3 = fConst3 * fSlow2;
		float fSlow4 = std::max<float>(0.25f, std::min<float>(2.0f, 0.01f * static_cast<float>(fHslider2)));
		float fSlow5 = fConst3 * fSlow4;
		float fSlow6 = std::max<float>(0.0f, std::min<float>(0.25f, fConst7 * fSlow0));
		float fSlow7 = std::max<float>(0.0f, std::min<float>(0.25f, fConst8 * fSlow0));
		float fSlow8 = std::max<float>(0.0f, std::min<float>(0.25f, fConst9 * fSlow0));
		float fSlow9 = static_cast<float>(fHslider3);
		float fSlow10 = std::exp(-(fConst13 * std::max<float>(2e+01f, std::min<float>(fConst4, std::max<float>(9e+02f, std::min<float>(fConst12, 1.25f * fSlow9))))));
		float fSlow11 = 1.0f - fSlow10;
		float fSlow12 = std::max<float>(0.0f, std::min<float>(0.25f, fConst14 * fSlow0));
		float fSlow13 = std::max<float>(0.0f, std::min<float>(0.25f, fConst15 * fSlow0));
		float fSlow14 = std::max<float>(0.0f, std::min<float>(0.25f, fConst16 * fSlow0));
		float fSlow15 = std::max<float>(0.0f, std::min<float>(0.25f, fConst17 * fSlow0));
		float fSlow16 = std::exp(-(fConst13 * std::max<float>(2e+01f, std::min<float>(fConst4, std::max<float>(9e+02f, std::min<float>(fConst12, 1.0625f * fSlow9))))));
		float fSlow17 = 1.0f - fSlow16;
		float fSlow18 = std::max<float>(0.0f, std::min<float>(1.0f, 0.01f * static_cast<float>(fHslider4)));
		float fSlow19 = fConst3 * fSlow18;
		float fSlow20 = static_cast<float>(fHslider5);
		float fSlow21 = fConst3 * fSlow20;
		float fSlow22 = static_cast<float>(fHslider6);
		float fSlow23 = fConst3 * fSlow22;
		float fSlow24 = std::max<float>(0.0f, std::min<float>(1.0f, 0.01f * static_cast<float>(fHslider7)));
		float fSlow25 = fConst3 * fSlow24;
		float fSlow26 = static_cast<float>(fHslider8);
		float fSlow27 = static_cast<float>(fHslider9);
		float fSlow28 = fSlow27 * (0.35f * (1.0f - 0.4f * fSlow18) + 1.0f);
		float fSlow29 = std::max<float>(0.04f, 0.88f * fSlow28 * fSlow26);
		float fSlow30 = fSlow4 * (2.5f * std::max<float>(0.0f, std::min<float>(1.0f, 5.952381e-05f * (1.8e+04f - 0.85f * fSlow9))) + 1.0f) / fSlow29;
		float fSlow31 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.5256802f * fSlow30))));
		float fSlow32 = fSlow4 / fSlow29;
		float fSlow33 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.5256802f * fSlow32))));
		float fSlow34 = static_cast<float>(fHslider10);
		float fSlow35 = fSlow4 / std::max<float>(0.04f, 1.08f * fSlow28 * fSlow34);
		float fSlow36 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.5256802f * fSlow35))));
		float fSlow37 = static_cast<float>(fHslider11);
		float fSlow38 = fSlow4 / std::max<float>(0.04f, 1.12f * fSlow28 * fSlow37);
		float fSlow39 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.5256802f * fSlow38))));
		float fSlow40 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.33088148f * fSlow30))));
		float fSlow41 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.33088148f * fSlow32))));
		float fSlow42 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.33088148f * fSlow35))));
		float fSlow43 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.33088148f * fSlow38))));
		float fSlow44 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4234454f * fSlow30))));
		float fSlow45 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4234454f * fSlow32))));
		float fSlow46 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4234454f * fSlow35))));
		float fSlow47 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4234454f * fSlow38))));
		float fSlow48 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.25351462f * fSlow30))));
		float fSlow49 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.25351462f * fSlow32))));
		float fSlow50 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.25351462f * fSlow35))));
		float fSlow51 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.25351462f * fSlow38))));
		float fSlow52 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4717997f * fSlow30))));
		float fSlow53 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4717997f * fSlow32))));
		float fSlow54 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4717997f * fSlow35))));
		float fSlow55 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4717997f * fSlow38))));
		float fSlow56 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.2908165f * fSlow30))));
		float fSlow57 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.2908165f * fSlow32))));
		float fSlow58 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.2908165f * fSlow35))));
		float fSlow59 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.2908165f * fSlow38))));
		float fSlow60 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.37370956f * fSlow30))));
		float fSlow61 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.37370956f * fSlow32))));
		float fSlow62 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.37370956f * fSlow35))));
		float fSlow63 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.37370956f * fSlow38))));
		float fSlow64 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.21621273f * fSlow30))));
		float fSlow65 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.21621273f * fSlow32))));
		float fSlow66 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.21621273f * fSlow35))));
		float fSlow67 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.21621273f * fSlow38))));
		float fSlow68 = std::max<float>(0.0f, std::min<float>(1.0f, 0.6f * fSlow24 + 0.4f));
		float fSlow69 = 0.69900435f * fSlow68;
		float fSlow70 = std::cos(fSlow69);
		float fSlow71 = std::sin(fSlow69);
		float fSlow72 = 0.53407073f * fSlow68;
		float fSlow73 = std::sin(fSlow72);
		float fSlow74 = 0.57334065f * fSlow68;
		float fSlow75 = std::cos(fSlow74);
		float fSlow76 = std::sin(fSlow74);
		float fSlow77 = std::cos(fSlow72);
		float fSlow78 = 0.72f * fSlow18 + 0.05f;
		float fSlow79 = std::cos(fSlow78);
		float fSlow80 = 0.18f * fSlow18 + 0.72f;
		float fSlow81 = std::max<float>(0.04f, fSlow27 * fSlow26 * fSlow80);
		float fSlow82 = fSlow4 * (2.5f * std::max<float>(0.0f, std::min<float>(1.0f, 5.952381e-05f * (1.8e+04f - fSlow9))) + 1.0f) / fSlow81;
		float fSlow83 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.27423787f * fSlow82))));
		float fSlow84 = fSlow4 / fSlow81;
		float fSlow85 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.27423787f * fSlow84))));
		float fSlow86 = fSlow4 / std::max<float>(0.04f, fSlow27 * fSlow34 * fSlow80);
		float fSlow87 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.27423787f * fSlow86))));
		float fSlow88 = fSlow4 / std::max<float>(0.04f, fSlow27 * fSlow37 * fSlow80);
		float fSlow89 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.27423787f * fSlow88))));
		float fSlow90 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.1609507f * fSlow82))));
		float fSlow91 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.1609507f * fSlow84))));
		float fSlow92 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.1609507f * fSlow86))));
		float fSlow93 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.1609507f * fSlow88))));
		float fSlow94 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.21206808f * fSlow82))));
		float fSlow95 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.21206808f * fSlow84))));
		float fSlow96 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.21206808f * fSlow86))));
		float fSlow97 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.21206808f * fSlow88))));
		float fSlow98 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.11950417f * fSlow82))));
		float fSlow99 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.11950417f * fSlow84))));
		float fSlow100 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.11950417f * fSlow86))));
		float fSlow101 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.11950417f * fSlow88))));
		float fSlow102 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.24108066f * fSlow82))));
		float fSlow103 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.24108066f * fSlow84))));
		float fSlow104 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.24108066f * fSlow86))));
		float fSlow105 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.24108066f * fSlow88))));
		float fSlow106 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.13884588f * fSlow82))));
		float fSlow107 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.13884588f * fSlow84))));
		float fSlow108 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.13884588f * fSlow86))));
		float fSlow109 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.13884588f * fSlow88))));
		float fSlow110 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.18581861f * fSlow82))));
		float fSlow111 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.18581861f * fSlow84))));
		float fSlow112 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.18581861f * fSlow86))));
		float fSlow113 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.18581861f * fSlow88))));
		float fSlow114 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.102925554f * fSlow82))));
		float fSlow115 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.102925554f * fSlow84))));
		float fSlow116 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.102925554f * fSlow86))));
		float fSlow117 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.102925554f * fSlow88))));
		float fSlow118 = std::sin(fSlow78);
		float fSlow119 = 0.9738937f * fSlow68;
		float fSlow120 = std::sin(fSlow119);
		float fSlow121 = std::cos(fSlow119);
		float fSlow122 = 1.0288715f * fSlow68;
		float fSlow123 = std::sin(fSlow122);
		float fSlow124 = std::cos(fSlow122);
		float fSlow125 = 0.87179196f * fSlow68;
		float fSlow126 = std::sin(fSlow125);
		float fSlow127 = 0.92676985f * fSlow68;
		float fSlow128 = std::sin(fSlow127);
		float fSlow129 = std::cos(fSlow127);
		float fSlow130 = std::cos(fSlow125);
		float fSlow131 = 0.63617253f * fSlow68;
		float fSlow132 = std::sin(fSlow131);
		float fSlow133 = std::cos(fSlow131);
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			iVec0[0] = 1;
			fRec64[0] = fSlow1 - static_cast<float>((fSlow1 + fRec64[1]) >= 1.0f) + fRec64[1];
			float fTemp0 = 1.0f - 4.0f * std::fabs(0.125f - static_cast<float>((0.625f + fRec64[0]) >= 1.0f) + fRec64[0]);
			int iTemp1 = faust_wrap_sub(1, iVec0[1]);
			fRec65[0] = ((iTemp1) ? fSlow2 : fSlow3 + fConst2 * fRec65[1]);
			float fTemp2 = std::max<float>(0.0f, std::min<float>(1.0f, 0.01f * fRec65[0]));
			float fTemp3 = 0.00045f * fTemp2 * fTemp0 * (1.5f - 0.5f * StudioChamberDsp_faustpower2_f(fTemp0));
			fRec66[0] = ((iTemp1) ? fSlow4 : fSlow5 + fConst2 * fRec66[1]);
			float fTemp4 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (0.0613f * fRec66[0] - fTemp3)));
			int iTemp5 = static_cast<int>(fTemp4);
			float fTemp6 = static_cast<float>(iTemp5);
			float fTemp7 = fRec53[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, iTemp5))))) & 65535] * (1.0f - fTemp4 + fTemp6) + (fTemp4 - fTemp6) * fRec53[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp5)))))) & 65535];
			fRec0[0] = fConst5 * fRec0[1] + fConst6 * fTemp7;
			fRec67[0] = fSlow6 - static_cast<float>((fSlow6 + fRec67[1]) >= 1.0f) + fRec67[1];
			float fTemp8 = 1.0f - 4.0f * std::fabs(fRec67[0] - static_cast<float>((0.5f + fRec67[0]) >= 1.0f));
			float fTemp9 = 0.00045f * fTemp2 * fTemp8 * (1.5f - 0.5f * StudioChamberDsp_faustpower2_f(fTemp8));
			float fTemp10 = std::max<float>(1.0f, std::min<float>(16382.0f, fConst0 * (0.0269f * fRec66[0] + fTemp9)));
			int iTemp11 = static_cast<int>(fTemp10);
			float fTemp12 = static_cast<float>(iTemp11);
			float fTemp13 = fRec55[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, iTemp11))))) & 32767] * (1.0f - fTemp10 + fTemp12) + (fTemp10 - fTemp12) * fRec55[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp11)))))) & 32767];
			fRec1[0] = fConst5 * fRec1[1] + fConst6 * fTemp13;
			fRec68[0] = fSlow7 - static_cast<float>((fSlow7 + fRec68[1]) >= 1.0f) + fRec68[1];
			float fTemp14 = 1.0f - 4.0f * std::fabs(0.25f - static_cast<float>((0.75f + fRec68[0]) >= 1.0f) + fRec68[0]);
			float fTemp15 = 0.00045f * fTemp2 * fTemp14 * (1.5f - 0.5f * StudioChamberDsp_faustpower2_f(fTemp14));
			float fTemp16 = std::max<float>(1.0f, std::min<float>(16382.0f, fConst0 * (0.0349f * fRec66[0] + fTemp15)));
			int iTemp17 = static_cast<int>(fTemp16);
			float fTemp18 = static_cast<float>(iTemp17);
			float fTemp19 = fRec54[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, iTemp17))))) & 32767] * (1.0f - fTemp16 + fTemp18) + (fTemp16 - fTemp18) * fRec54[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp17)))))) & 32767];
			fRec2[0] = fConst5 * fRec2[1] + fConst6 * fTemp19;
			fRec69[0] = fSlow8 - static_cast<float>((fSlow8 + fRec69[1]) >= 1.0f) + fRec69[1];
			float fTemp20 = 1.0f - 4.0f * std::fabs(-0.125f - static_cast<float>((0.375f + fRec69[0]) >= 1.0f) + fRec69[0]);
			float fTemp21 = 0.00045f * fTemp2 * fTemp20 * (1.5f - 0.5f * StudioChamberDsp_faustpower2_f(fTemp20));
			float fTemp22 = std::max<float>(1.0f, std::min<float>(16382.0f, fConst0 * (0.0233f * fRec66[0] + fTemp21)));
			int iTemp23 = static_cast<int>(fTemp22);
			float fTemp24 = static_cast<float>(iTemp23);
			float fTemp25 = fRec58[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, iTemp23))))) & 32767] * (1.0f - fTemp22 + fTemp24) + (fTemp22 - fTemp24) * fRec58[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp23)))))) & 32767];
			fRec3[0] = fConst5 * fRec3[1] + fConst6 * fTemp25;
			float fTemp26 = std::max<float>(1.0f, std::min<float>(16382.0f, fConst0 * (fTemp3 + 0.0307f * fRec66[0])));
			int iTemp27 = static_cast<int>(fTemp26);
			float fTemp28 = static_cast<float>(iTemp27);
			float fTemp29 = fRec52[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, iTemp27))))) & 32767] * (1.0f - fTemp26 + fTemp28) + (fTemp26 - fTemp28) * fRec52[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp27)))))) & 32767];
			fRec4[0] = fConst5 * fRec4[1] + fConst6 * fTemp29;
			fRec5[0] = fConst10 * fRec5[1] + fConst11 * (fTemp13 - fRec1[0]);
			float fTemp30 = fRec1[0] + fRec5[0];
			fRec6[0] = fSlow10 * fRec6[1] + fSlow11 * (fTemp13 - fTemp30);
			fRec70[0] = fSlow12 - static_cast<float>((fSlow12 + fRec70[1]) >= 1.0f) + fRec70[1];
			float fTemp31 = 1.0f - 4.0f * std::fabs(-0.375f - static_cast<float>((0.125f + fRec70[0]) >= 1.0f) + fRec70[0]);
			float fTemp32 = 0.00045f * fTemp2 * fTemp31 * (1.5f - 0.5f * StudioChamberDsp_faustpower2_f(fTemp31));
			float fTemp33 = std::max<float>(1.0f, std::min<float>(8.19e+03f, fConst0 * (0.0173f * fRec66[0] + fTemp32)));
			int iTemp34 = static_cast<int>(fTemp33);
			float fTemp35 = static_cast<float>(iTemp34);
			float fTemp36 = fRec60[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(8191, std::max<int>(0, iTemp34))))) & 16383] * (1.0f - fTemp33 + fTemp35) + (fTemp33 - fTemp35) * fRec60[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(8191, std::max<int>(0, faust_wrap_add(1, iTemp34)))))) & 16383];
			fRec7[0] = fConst5 * fRec7[1] + fConst6 * fTemp36;
			float fTemp37 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (0.0541f * fRec66[0] - fTemp9)));
			int iTemp38 = static_cast<int>(fTemp37);
			float fTemp39 = static_cast<float>(iTemp38);
			float fTemp40 = fRec51[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, iTemp38))))) & 65535] * (1.0f - fTemp37 + fTemp39) + (fTemp37 - fTemp39) * fRec51[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp38)))))) & 65535];
			fRec8[0] = fConst5 * fRec8[1] + fConst6 * fTemp40;
			fRec71[0] = fSlow13 - static_cast<float>((fSlow13 + fRec71[1]) >= 1.0f) + fRec71[1];
			float fTemp41 = 1.0f - 4.0f * std::fabs(-0.25f - static_cast<float>((0.25f + fRec71[0]) >= 1.0f) + fRec71[0]);
			float fTemp42 = 0.00045f * fTemp2 * fTemp41 * (1.5f - 0.5f * StudioChamberDsp_faustpower2_f(fTemp41));
			float fTemp43 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (0.0421f * fRec66[0] - fTemp42)));
			int iTemp44 = static_cast<int>(fTemp43);
			float fTemp45 = static_cast<float>(iTemp44);
			float fTemp46 = fRec48[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, iTemp44))))) & 65535] * (1.0f - fTemp43 + fTemp45) + (fTemp43 - fTemp45) * fRec48[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp44)))))) & 65535];
			fRec9[0] = fConst5 * fRec9[1] + fConst6 * fTemp46;
			fRec72[0] = fSlow14 - static_cast<float>((fSlow14 + fRec72[1]) >= 1.0f) + fRec72[1];
			float fTemp47 = 1.0f - 4.0f * std::fabs(-0.5f - static_cast<float>(fRec72[0] >= 1.0f) + fRec72[0]);
			float fTemp48 = 0.00045f * fTemp2 * fTemp47 * (1.5f - 0.5f * StudioChamberDsp_faustpower2_f(fTemp47));
			float fTemp49 = std::max<float>(1.0f, std::min<float>(16382.0f, fConst0 * (0.0313f * fRec66[0] - fTemp48)));
			int iTemp50 = static_cast<int>(fTemp49);
			float fTemp51 = static_cast<float>(iTemp50);
			float fTemp52 = fRec49[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, iTemp50))))) & 32767] * (1.0f - fTemp49 + fTemp51) + (fTemp49 - fTemp51) * fRec49[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp50)))))) & 32767];
			fRec10[0] = fConst5 * fRec10[1] + fConst6 * fTemp52;
			float fTemp53 = std::max<float>(1.0f, std::min<float>(8.19e+03f, fConst0 * (fTemp48 + 0.0149f * fRec66[0])));
			int iTemp54 = static_cast<int>(fTemp53);
			float fTemp55 = static_cast<float>(iTemp54);
			float fTemp56 = fRec59[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(8191, std::max<int>(0, iTemp54))))) & 16383] * (1.0f - fTemp53 + fTemp55) + (fTemp53 - fTemp55) * fRec59[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(8191, std::max<int>(0, faust_wrap_add(1, iTemp54)))))) & 16383];
			fRec11[0] = fConst5 * fRec11[1] + fConst6 * fTemp56;
			fRec12[0] = fConst10 * fRec12[1] + fConst11 * (fTemp19 - fRec2[0]);
			float fTemp57 = std::max<float>(1.0f, std::min<float>(16382.0f, fConst0 * (0.0367f * fRec66[0] - fTemp32)));
			int iTemp58 = static_cast<int>(fTemp57);
			float fTemp59 = static_cast<float>(iTemp58);
			float fTemp60 = fRec57[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, iTemp58))))) & 32767] * (1.0f - fTemp57 + fTemp59) + (fTemp57 - fTemp59) * fRec57[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp58)))))) & 32767];
			fRec13[0] = fConst5 * fRec13[1] + fConst6 * fTemp60;
			fRec73[0] = fSlow15 - static_cast<float>((fSlow15 + fRec73[1]) >= 1.0f) + fRec73[1];
			float fTemp61 = 1.0f - 4.0f * std::fabs(0.375f - static_cast<float>((0.875f + fRec73[0]) >= 1.0f) + fRec73[0]);
			float fTemp62 = 0.00045f * fTemp2 * fTemp61 * (1.5f - 0.5f * StudioChamberDsp_faustpower2_f(fTemp61));
			float fTemp63 = std::max<float>(1.0f, std::min<float>(16382.0f, fConst0 * (0.0397f * fRec66[0] + fTemp62)));
			int iTemp64 = static_cast<int>(fTemp63);
			float fTemp65 = static_cast<float>(iTemp64);
			float fTemp66 = fRec56[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, iTemp64))))) & 32767] * (1.0f - fTemp63 + fTemp65) + (fTemp63 - fTemp65) * fRec56[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp64)))))) & 32767];
			fRec14[0] = fConst5 * fRec14[1] + fConst6 * fTemp66;
			float fTemp67 = fRec2[0] + fRec12[0];
			fRec15[0] = fSlow10 * fRec15[1] + fSlow11 * (fTemp19 - fTemp67);
			float fTemp68 = std::max<float>(1.0f, std::min<float>(8.19e+03f, fConst0 * (fTemp42 + 0.0201f * fRec66[0])));
			int iTemp69 = static_cast<int>(fTemp68);
			float fTemp70 = static_cast<float>(iTemp69);
			float fTemp71 = fRec50[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(8191, std::max<int>(0, iTemp69))))) & 16383] * (1.0f - fTemp68 + fTemp70) + (fTemp68 - fTemp70) * fRec50[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(8191, std::max<int>(0, faust_wrap_add(1, iTemp69)))))) & 16383];
			fRec16[0] = fConst5 * fRec16[1] + fConst6 * fTemp71;
			fRec17[0] = fConst10 * fRec17[1] + fConst11 * (fTemp56 - fRec11[0]);
			float fTemp72 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (0.0761f * fRec66[0] - fTemp62)));
			int iTemp73 = static_cast<int>(fTemp72);
			float fTemp74 = static_cast<float>(iTemp73);
			float fTemp75 = fRec61[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, iTemp73))))) & 65535] * (1.0f - fTemp72 + fTemp74) + (fTemp72 - fTemp74) * fRec61[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp73)))))) & 65535];
			fRec18[0] = fConst5 * fRec18[1] + fConst6 * fTemp75;
			fRec19[0] = fConst10 * fRec19[1] + fConst11 * (fTemp7 - fRec0[0]);
			float fTemp76 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (0.0479f * fRec66[0] - fTemp21)));
			int iTemp77 = static_cast<int>(fTemp76);
			float fTemp78 = static_cast<float>(iTemp77);
			float fTemp79 = fRec62[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, iTemp77))))) & 65535] * (1.0f - fTemp76 + fTemp78) + (fTemp76 - fTemp78) * fRec62[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp77)))))) & 65535];
			fRec20[0] = fConst5 * fRec20[1] + fConst6 * fTemp79;
			float fTemp80 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (0.0683f * fRec66[0] - fTemp15)));
			int iTemp81 = static_cast<int>(fTemp80);
			float fTemp82 = static_cast<float>(iTemp81);
			float fTemp83 = fRec63[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, iTemp81))))) & 65535] * (1.0f - fTemp80 + fTemp82) + (fTemp80 - fTemp82) * fRec63[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp81)))))) & 65535];
			fRec21[0] = fConst5 * fRec21[1] + fConst6 * fTemp83;
			fRec22[0] = fConst10 * fRec22[1] + fConst11 * (fTemp46 - fRec9[0]);
			fRec23[0] = fConst10 * fRec23[1] + fConst11 * (fTemp29 - fRec4[0]);
			fRec24[0] = fConst10 * fRec24[1] + fConst11 * (fTemp40 - fRec8[0]);
			fRec25[0] = fConst10 * fRec25[1] + fConst11 * (fTemp25 - fRec3[0]);
			fRec26[0] = fConst10 * fRec26[1] + fConst11 * (fTemp75 - fRec18[0]);
			fRec27[0] = fConst10 * fRec27[1] + fConst11 * (fTemp71 - fRec16[0]);
			float fTemp84 = fRec9[0] + fRec22[0];
			fRec28[0] = fSlow16 * fRec28[1] + fSlow17 * (fTemp46 - fTemp84);
			float fTemp85 = fRec11[0] + fRec17[0];
			fRec29[0] = fSlow10 * fRec29[1] + fSlow11 * (fTemp56 - fTemp85);
			fRec30[0] = fConst10 * fRec30[1] + fConst11 * (fTemp83 - fRec21[0]);
			fRec31[0] = fConst10 * fRec31[1] + fConst11 * (fTemp60 - fRec13[0]);
			fRec32[0] = fConst10 * fRec32[1] + fConst11 * (fTemp52 - fRec10[0]);
			float fTemp86 = fRec10[0] + fRec32[0];
			fRec33[0] = fSlow16 * fRec33[1] + fSlow17 * (fTemp52 - fTemp86);
			fRec34[0] = fConst10 * fRec34[1] + fConst11 * (fTemp36 - fRec7[0]);
			float fTemp87 = fRec21[0] + fRec30[0];
			fRec35[0] = fSlow16 * fRec35[1] + fSlow17 * (fTemp83 - fTemp87);
			float fTemp88 = fRec4[0] + fRec23[0];
			fRec36[0] = fSlow10 * fRec36[1] + fSlow11 * (fTemp29 - fTemp88);
			fRec37[0] = fConst10 * fRec37[1] + fConst11 * (fTemp66 - fRec14[0]);
			float fTemp89 = fRec0[0] + fRec19[0];
			fRec38[0] = fSlow16 * fRec38[1] + fSlow17 * (fTemp7 - fTemp89);
			fRec39[0] = fConst10 * fRec39[1] + fConst11 * (fTemp79 - fRec20[0]);
			float fTemp90 = fRec8[0] + fRec24[0];
			fRec40[0] = fSlow16 * fRec40[1] + fSlow17 * (fTemp40 - fTemp90);
			float fTemp91 = fRec20[0] + fRec39[0];
			fRec41[0] = fSlow16 * fRec41[1] + fSlow17 * (fTemp79 - fTemp91);
			float fTemp92 = fRec3[0] + fRec25[0];
			fRec42[0] = fSlow10 * fRec42[1] + fSlow11 * (fTemp25 - fTemp92);
			float fTemp93 = fRec16[0] + fRec27[0];
			fRec43[0] = fSlow10 * fRec43[1] + fSlow11 * (fTemp71 - fTemp93);
			float fTemp94 = fRec13[0] + fRec31[0];
			fRec44[0] = fSlow16 * fRec44[1] + fSlow17 * (fTemp60 - fTemp94);
			float fTemp95 = fRec7[0] + fRec34[0];
			fRec45[0] = fSlow10 * fRec45[1] + fSlow11 * (fTemp36 - fTemp95);
			float fTemp96 = fRec18[0] + fRec26[0];
			fRec46[0] = fSlow16 * fRec46[1] + fSlow17 * (fTemp75 - fTemp96);
			float fTemp97 = fRec14[0] + fRec37[0];
			fRec47[0] = fSlow10 * fRec47[1] + fSlow11 * (fTemp66 - fTemp97);
			fRec74[0] = ((iTemp1) ? fSlow18 : fSlow19 + fConst2 * fRec74[1]);
			float fTemp98 = 0.06f + 0.24f * fRec74[0];
			fRec75[0] = ((iTemp1) ? fSlow20 : fSlow21 + fConst2 * fRec75[1]);
			float fTemp99 = std::max<float>(0.0f, std::min<float>(1.0f, fRec75[0]));
			fRec76[0] = ((iTemp1) ? fSlow22 : fSlow23 + fConst2 * fRec76[1]);
			float fTemp100 = std::max<float>(0.0f, std::min<float>(1.0f, fRec76[0]));
			float fTemp101 = std::max<float>(0.0f, std::min<float>(1.0f, 1.0f + fTemp100 * (-1.0f + 0.35f * fTemp99)));
			fRec78[0] = ((iTemp1) ? fSlow24 : fSlow25 + fConst2 * fRec78[1]);
			float fTemp102 = 0.28f + 0.44f * fRec78[0];
			float fTemp103 = fTemp102 * fRec77[1] + static_cast<float>(input0[i0]) * fTemp101;
			fVec1[IOTA0 & 2047] = fTemp103;
			float fTemp104 = std::max<float>(1.0f, std::min<float>(2046.0f, -1.0f + fConst18 * fRec66[0]));
			int iTemp105 = static_cast<int>(fTemp104);
			float fTemp106 = static_cast<float>(iTemp105);
			fRec77[0] = fVec1[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, iTemp105)))) & 2047] * (1.0f - fTemp104 + fTemp106) + (fTemp104 - fTemp106) * fVec1[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, faust_wrap_add(1, iTemp105))))) & 2047];
			float fTemp107 = fRec77[1] + fTemp102 * (0.9f * fRec79[1] - fTemp103);
			fVec2[IOTA0 & 2047] = fTemp107;
			float fTemp108 = std::max<float>(1.0f, std::min<float>(2046.0f, -1.0f + fConst19 * fRec66[0]));
			int iTemp109 = static_cast<int>(fTemp108);
			float fTemp110 = static_cast<float>(iTemp109);
			fRec79[0] = fVec2[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, iTemp109)))) & 2047] * (1.0f - fTemp108 + fTemp110) + (fTemp108 - fTemp110) * fVec2[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, faust_wrap_add(1, iTemp109))))) & 2047];
			float fTemp111 = 0.9f * fTemp102 * fTemp107;
			float fTemp112 = fRec79[1] - fTemp111;
			float fTemp113 = fTemp112 * fTemp98;
			float fTemp114 = fSlow39 * fRec18[0] + fSlow36 * fRec26[0] + fSlow33 * fRec46[0] + fSlow31 * (fTemp75 - (fTemp96 + fRec46[0]));
			float fTemp115 = fSlow43 * fRec20[0] + fSlow42 * fRec39[0] + fSlow41 * fRec41[0] + fSlow40 * (fTemp79 - (fTemp91 + fRec41[0]));
			float fTemp116 = fTemp115 - fTemp114;
			float fTemp117 = fSlow47 * fRec0[0] + fSlow46 * fRec19[0] + fSlow45 * fRec38[0] + fSlow44 * (fTemp7 - (fTemp89 + fRec38[0]));
			float fTemp118 = fSlow51 * fRec13[0] + fSlow50 * fRec31[0] + fSlow49 * fRec44[0] + fSlow48 * (fTemp60 - (fTemp94 + fRec44[0]));
			float fTemp119 = fTemp118 - fTemp117;
			float fTemp120 = fTemp119 + fTemp116;
			float fTemp121 = fSlow55 * fRec21[0] + fSlow54 * fRec30[0] + fSlow53 * fRec35[0] + fSlow52 * (fTemp83 - (fTemp87 + fRec35[0]));
			float fTemp122 = fSlow59 * fRec9[0] + fSlow58 * fRec22[0] + fSlow57 * fRec28[0] + fSlow56 * (fTemp46 - (fTemp84 + fRec28[0]));
			float fTemp123 = fTemp122 - fTemp121;
			float fTemp124 = fSlow63 * fRec8[0] + fSlow62 * fRec24[0] + fSlow61 * fRec40[0] + fSlow60 * (fTemp40 - (fTemp90 + fRec40[0]));
			float fTemp125 = fSlow67 * fRec10[0] + fSlow66 * fRec32[0] + fSlow65 * fRec33[0] + fSlow64 * (fTemp52 - (fTemp86 + fRec33[0]));
			float fTemp126 = fTemp125 - fTemp124;
			float fTemp127 = fTemp126 + fTemp123;
			float fTemp128 = fTemp100 * (1.0f - 0.025f * fTemp99);
			float fTemp129 = 1.0f - fTemp128;
			float fTemp130 = fTemp79 - fTemp75;
			float fTemp131 = fTemp60 - fTemp7;
			float fTemp132 = fTemp131 + fTemp130;
			float fTemp133 = fTemp46 - fTemp83;
			float fTemp134 = fTemp52 - fTemp40;
			float fTemp135 = fTemp134 + fTemp133;
			fVec3[IOTA0 & 511] = fTemp128 * (fTemp135 - fTemp132) + fTemp129 * (fTemp127 - fTemp120);
			float fTemp136 = fVec3[(faust_wrap_sub(IOTA0, iConst20)) & 511];
			fVec4[IOTA0 & 511] = fTemp128 * (fTemp135 + fTemp132) + fTemp129 * (fTemp127 + fTemp120);
			float fTemp137 = fVec4[(faust_wrap_sub(IOTA0, iConst21)) & 511];
			float fTemp138 = fSlow71 * fTemp137 + fSlow70 * fTemp136;
			float fTemp139 = fTemp115 + fTemp114;
			float fTemp140 = fTemp118 + fTemp117;
			float fTemp141 = fTemp140 + fTemp139;
			float fTemp142 = fTemp122 + fTemp121;
			float fTemp143 = fTemp125 + fTemp124;
			float fTemp144 = fTemp143 + fTemp142;
			float fTemp145 = fTemp75 + fTemp79;
			float fTemp146 = fTemp7 + fTemp60;
			float fTemp147 = fTemp146 + fTemp145;
			float fTemp148 = fTemp46 + fTemp83;
			float fTemp149 = fTemp40 + fTemp52;
			float fTemp150 = fTemp149 + fTemp148;
			fVec5[IOTA0 & 127] = fTemp128 * (fTemp150 - fTemp147) + fTemp129 * (fTemp144 - fTemp141);
			float fTemp151 = fVec5[(faust_wrap_sub(IOTA0, iConst22)) & 127];
			fVec6[IOTA0 & 63] = fTemp128 * (fTemp150 + fTemp147) + fTemp129 * (fTemp144 + fTemp141);
			float fTemp152 = fVec6[(faust_wrap_sub(IOTA0, iConst23)) & 63];
			float fTemp153 = fSlow76 * fTemp152 + fSlow75 * fTemp151;
			float fTemp154 = fSlow77 * fTemp153 - fSlow73 * fTemp138;
			float fTemp155 = fSlow89 * fRec14[0] + fSlow87 * fRec37[0] + fSlow85 * fRec47[0] + fSlow83 * (fTemp66 - (fTemp97 + fRec47[0]));
			float fTemp156 = fSlow93 * fRec3[0] + fSlow92 * fRec25[0] + fSlow91 * fRec42[0] + fSlow90 * (fTemp25 - (fTemp92 + fRec42[0]));
			float fTemp157 = fTemp156 - fTemp155;
			float fTemp158 = fSlow97 * fRec4[0] + fSlow96 * fRec23[0] + fSlow95 * fRec36[0] + fSlow94 * (fTemp29 - (fTemp88 + fRec36[0]));
			float fTemp159 = fSlow101 * fRec7[0] + fSlow100 * fRec34[0] + fSlow99 * fRec45[0] + fSlow98 * (fTemp36 - (fTemp95 + fRec45[0]));
			float fTemp160 = fTemp159 - fTemp158;
			float fTemp161 = fTemp160 + fTemp157;
			float fTemp162 = fSlow105 * fRec2[0] + fSlow104 * fRec12[0] + fSlow103 * fRec15[0] + fSlow102 * (fTemp19 - (fTemp67 + fRec15[0]));
			float fTemp163 = fSlow109 * fRec16[0] + fSlow108 * fRec27[0] + fSlow107 * fRec43[0] + fSlow106 * (fTemp71 - (fTemp93 + fRec43[0]));
			float fTemp164 = fTemp163 - fTemp162;
			float fTemp165 = fSlow113 * fRec1[0] + fSlow112 * fRec5[0] + fSlow111 * fRec6[0] + fSlow110 * (fTemp13 - (fTemp30 + fRec6[0]));
			float fTemp166 = fSlow117 * fRec11[0] + fSlow116 * fRec17[0] + fSlow115 * fRec29[0] + fSlow114 * (fTemp56 - (fTemp85 + fRec29[0]));
			float fTemp167 = fTemp166 - fTemp165;
			float fTemp168 = fTemp167 + fTemp164;
			float fTemp169 = fTemp25 - fTemp66;
			float fTemp170 = fTemp36 - fTemp29;
			float fTemp171 = fTemp170 + fTemp169;
			float fTemp172 = fTemp71 - fTemp19;
			float fTemp173 = fTemp56 - fTemp13;
			float fTemp174 = fTemp173 + fTemp172;
			fVec7[IOTA0 & 511] = fTemp128 * (fTemp174 - fTemp171) + fTemp129 * (fTemp168 - fTemp161);
			float fTemp175 = fVec7[(faust_wrap_sub(IOTA0, iConst20)) & 511];
			fVec8[IOTA0 & 511] = fTemp128 * (fTemp174 + fTemp171) + fTemp129 * (fTemp168 + fTemp161);
			float fTemp176 = fVec8[(faust_wrap_sub(IOTA0, iConst21)) & 511];
			float fTemp177 = fSlow71 * fTemp176 + fSlow70 * fTemp175;
			float fTemp178 = fTemp156 + fTemp155;
			float fTemp179 = fTemp159 + fTemp158;
			float fTemp180 = fTemp179 + fTemp178;
			float fTemp181 = fTemp163 + fTemp162;
			float fTemp182 = fTemp166 + fTemp165;
			float fTemp183 = fTemp182 + fTemp181;
			float fTemp184 = fTemp25 + fTemp66;
			float fTemp185 = fTemp29 + fTemp36;
			float fTemp186 = fTemp185 + fTemp184;
			float fTemp187 = fTemp19 + fTemp71;
			float fTemp188 = fTemp13 + fTemp56;
			float fTemp189 = fTemp188 + fTemp187;
			fVec9[IOTA0 & 127] = fTemp128 * (fTemp189 - fTemp186) + fTemp129 * (fTemp183 - fTemp180);
			float fTemp190 = fVec9[(faust_wrap_sub(IOTA0, iConst22)) & 127];
			fVec10[IOTA0 & 63] = fTemp128 * (fTemp189 + fTemp186) + fTemp129 * (fTemp183 + fTemp180);
			float fTemp191 = fVec10[(faust_wrap_sub(IOTA0, iConst23)) & 63];
			float fTemp192 = fSlow76 * fTemp191 + fSlow75 * fTemp190;
			float fTemp193 = fSlow77 * fTemp192 - fSlow73 * fTemp177;
			fRec48[IOTA0 & 65535] = 0.35355338f * (fSlow118 * fTemp193 + fSlow79 * fTemp154) - fTemp113;
			float fTemp194 = fSlow70 * fTemp137 - fSlow71 * fTemp136;
			float fTemp195 = fSlow75 * fTemp152 - fSlow76 * fTemp151;
			float fTemp196 = fSlow121 * fTemp195 - fSlow120 * fTemp194;
			float fTemp197 = fSlow70 * fTemp176 - fSlow71 * fTemp175;
			float fTemp198 = fSlow75 * fTemp191 - fSlow76 * fTemp190;
			float fTemp199 = fSlow121 * fTemp198 - fSlow120 * fTemp197;
			fRec49[IOTA0 & 32767] = fTemp113 + 0.35355338f * (fSlow118 * fTemp199 + fSlow79 * fTemp196);
			float fTemp200 = fTemp111 - fRec79[1];
			float fTemp201 = fTemp102 * fRec81[1] + static_cast<float>(input1[i0]) * fTemp101;
			fVec11[IOTA0 & 2047] = fTemp201;
			float fTemp202 = std::max<float>(1.0f, std::min<float>(2046.0f, -1.0f + fConst24 * fRec66[0]));
			int iTemp203 = static_cast<int>(fTemp202);
			float fTemp204 = static_cast<float>(iTemp203);
			fRec81[0] = fVec11[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, iTemp203)))) & 2047] * (1.0f - fTemp202 + fTemp204) + (fTemp202 - fTemp204) * fVec11[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, faust_wrap_add(1, iTemp203))))) & 2047];
			float fTemp205 = fRec81[1] + fTemp102 * (0.9f * fRec80[1] - fTemp201);
			fVec12[IOTA0 & 2047] = fTemp205;
			float fTemp206 = std::max<float>(1.0f, std::min<float>(2046.0f, -1.0f + fConst25 * fRec66[0]));
			int iTemp207 = static_cast<int>(fTemp206);
			float fTemp208 = static_cast<float>(iTemp207);
			fRec80[0] = fVec12[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, iTemp207)))) & 2047] * (1.0f - fTemp206 + fTemp208) + (fTemp206 - fTemp208) * fVec12[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, faust_wrap_add(1, iTemp207))))) & 2047];
			float fTemp209 = 0.9f * fTemp102 * fTemp205;
			float fTemp210 = fTemp209 - fRec80[1];
			fRec50[IOTA0 & 16383] = 0.09f * fTemp210 + 0.35355338f * (fSlow79 * fTemp193 - fSlow118 * fTemp154) + 0.36f * fTemp200;
			float fTemp211 = fTemp119 - fTemp116;
			float fTemp212 = fTemp126 - fTemp123;
			float fTemp213 = fTemp131 - fTemp130;
			float fTemp214 = fTemp134 - fTemp133;
			fVec13[IOTA0 & 1023] = fTemp128 * (fTemp214 - fTemp213) + fTemp129 * (fTemp212 - fTemp211);
			float fTemp215 = fVec13[(faust_wrap_sub(IOTA0, iConst26)) & 1023];
			fVec14[IOTA0 & 511] = fTemp128 * (fTemp214 + fTemp213) + fTemp129 * (fTemp212 + fTemp211);
			float fTemp216 = fVec14[(faust_wrap_sub(IOTA0, iConst27)) & 511];
			float fTemp217 = fSlow124 * fTemp216 - fSlow123 * fTemp215;
			float fTemp218 = fTemp140 - fTemp139;
			float fTemp219 = fTemp143 - fTemp142;
			float fTemp220 = fTemp146 - fTemp145;
			float fTemp221 = fTemp149 - fTemp148;
			fVec15[IOTA0 & 255] = fTemp128 * (fTemp221 - fTemp220) + fTemp129 * (fTemp219 - fTemp218);
			float fTemp222 = fVec15[(faust_wrap_sub(IOTA0, iConst28)) & 255];
			fVec16[IOTA0 & 255] = fTemp128 * (fTemp221 + fTemp220) + fTemp129 * (fTemp219 + fTemp218);
			float fTemp223 = fVec16[(faust_wrap_sub(IOTA0, iConst29)) & 255];
			float fTemp224 = fSlow129 * fTemp223 - fSlow128 * fTemp222;
			float fTemp225 = fSlow130 * fTemp224 - fSlow126 * fTemp217;
			float fTemp226 = fTemp160 - fTemp157;
			float fTemp227 = fTemp167 - fTemp164;
			float fTemp228 = fTemp170 - fTemp169;
			float fTemp229 = fTemp173 - fTemp172;
			fVec17[IOTA0 & 1023] = fTemp128 * (fTemp229 - fTemp228) + fTemp129 * (fTemp227 - fTemp226);
			float fTemp230 = fVec17[(faust_wrap_sub(IOTA0, iConst26)) & 1023];
			fVec18[IOTA0 & 511] = fTemp128 * (fTemp229 + fTemp228) + fTemp129 * (fTemp227 + fTemp226);
			float fTemp231 = fVec18[(faust_wrap_sub(IOTA0, iConst27)) & 511];
			float fTemp232 = fSlow124 * fTemp231 - fSlow123 * fTemp230;
			float fTemp233 = fTemp179 - fTemp178;
			float fTemp234 = fTemp182 - fTemp181;
			float fTemp235 = fTemp185 - fTemp184;
			float fTemp236 = fTemp188 - fTemp187;
			fVec19[IOTA0 & 255] = fTemp128 * (fTemp236 - fTemp235) + fTemp129 * (fTemp234 - fTemp233);
			float fTemp237 = fVec19[(faust_wrap_sub(IOTA0, iConst28)) & 255];
			fVec20[IOTA0 & 255] = fTemp128 * (fTemp236 + fTemp235) + fTemp129 * (fTemp234 + fTemp233);
			float fTemp238 = fVec20[(faust_wrap_sub(IOTA0, iConst29)) & 255];
			float fTemp239 = fSlow129 * fTemp238 - fSlow128 * fTemp237;
			float fTemp240 = fSlow130 * fTemp239 - fSlow126 * fTemp232;
			fRec51[IOTA0 & 65535] = fTemp113 + 0.35355338f * (fSlow118 * fTemp240 + fSlow79 * fTemp225);
			float fTemp241 = fRec80[1] - fTemp209;
			float fTemp242 = fSlow126 * fTemp224 + fSlow130 * fTemp217;
			float fTemp243 = fSlow126 * fTemp239 + fSlow130 * fTemp232;
			fRec52[IOTA0 & 32767] = 0.35355338f * (fSlow79 * fTemp243 - fSlow118 * fTemp242) + 0.11f * fTemp112 + 0.35f * fTemp241;
			float fTemp244 = fTemp98 * fTemp241;
			fRec53[IOTA0 & 65535] = 0.35355338f * (fSlow118 * fTemp243 + fSlow79 * fTemp242) + fTemp244;
			float fTemp245 = fSlow123 * fTemp216 + fSlow124 * fTemp215;
			float fTemp246 = fSlow128 * fTemp223 + fSlow129 * fTemp222;
			float fTemp247 = fSlow133 * fTemp246 - fSlow132 * fTemp245;
			float fTemp248 = fSlow123 * fTemp231 + fSlow124 * fTemp230;
			float fTemp249 = fSlow128 * fTemp238 + fSlow129 * fTemp237;
			float fTemp250 = fSlow133 * fTemp249 - fSlow132 * fTemp248;
			fRec54[IOTA0 & 32767] = 0.35355338f * (fSlow79 * fTemp250 - fSlow118 * fTemp247) + 0.34f * fTemp200 + 0.08f * fTemp210;
			fRec55[IOTA0 & 32767] = 0.35355338f * (fSlow79 * fTemp240 - fSlow118 * fTemp225) + 0.35f * fTemp112 + 0.11f * fTemp241;
			float fTemp251 = fSlow132 * fTemp246 + fSlow133 * fTemp245;
			float fTemp252 = fSlow132 * fTemp249 + fSlow133 * fTemp248;
			fRec56[IOTA0 & 32767] = 0.35355338f * (fSlow79 * fTemp252 - fSlow118 * fTemp251) + 0.08f * fTemp200 + 0.34f * fTemp210;
			float fTemp253 = fSlow120 * fTemp195 + fSlow121 * fTemp194;
			float fTemp254 = fSlow120 * fTemp198 + fSlow121 * fTemp197;
			fRec57[IOTA0 & 32767] = fTemp244 + 0.35355338f * (fSlow118 * fTemp254 + fSlow79 * fTemp253);
			float fTemp255 = fSlow73 * fTemp153 + fSlow77 * fTemp138;
			float fTemp256 = fSlow73 * fTemp192 + fSlow77 * fTemp177;
			fRec58[IOTA0 & 32767] = 0.35355338f * (fSlow79 * fTemp256 - fSlow118 * fTemp255) + 0.09f * fTemp200 + 0.36f * fTemp210;
			fRec59[IOTA0 & 16383] = 0.35355338f * (fSlow79 * fTemp199 - fSlow118 * fTemp196) + 0.38f * fTemp112 + 0.1f * fTemp241;
			fRec60[IOTA0 & 16383] = 0.35355338f * (fSlow79 * fTemp254 - fSlow118 * fTemp253) + 0.1f * fTemp112 + 0.38f * fTemp241;
			fRec61[IOTA0 & 65535] = 0.35355338f * (fSlow118 * fTemp252 + fSlow79 * fTemp251) - fTemp244;
			fRec62[IOTA0 & 65535] = 0.35355338f * (fSlow118 * fTemp256 + fSlow79 * fTemp255) - fTemp244;
			fRec63[IOTA0 & 65535] = 0.35355338f * (fSlow118 * fTemp250 + fSlow79 * fTemp247) - fTemp113;
			float fTemp257 = 0.3f + 0.55f * fRec74[0];
			output0[i0] = static_cast<FAUSTFLOAT>(0.72f * (0.34f * (fRec59[IOTA0 & 16383] - fRec50[IOTA0 & 16383] + fRec55[IOTA0 & 32767] - fRec54[IOTA0 & 32767]) + 0.3f * fTemp257 * (fRec49[IOTA0 & 32767] - fRec48[IOTA0 & 65535] + fRec51[IOTA0 & 65535] - fRec63[IOTA0 & 65535])));
			output1[i0] = static_cast<FAUSTFLOAT>(0.72f * (0.3f * fTemp257 * (fRec53[IOTA0 & 65535] + (fRec57[IOTA0 & 32767] - fRec62[IOTA0 & 65535]) - fRec61[IOTA0 & 65535]) - 0.34f * (fRec56[IOTA0 & 32767] - (fRec52[IOTA0 & 32767] + (fRec60[IOTA0 & 16383] - fRec58[IOTA0 & 32767])))));
			IOTA0 = faust_wrap_add(IOTA0, 1);
			iVec0[1] = iVec0[0];
			fRec64[1] = fRec64[0];
			fRec65[1] = fRec65[0];
			fRec66[1] = fRec66[0];
			fRec0[1] = fRec0[0];
			fRec67[1] = fRec67[0];
			fRec1[1] = fRec1[0];
			fRec68[1] = fRec68[0];
			fRec2[1] = fRec2[0];
			fRec69[1] = fRec69[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec70[1] = fRec70[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec71[1] = fRec71[0];
			fRec9[1] = fRec9[0];
			fRec72[1] = fRec72[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec73[1] = fRec73[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec19[1] = fRec19[0];
			fRec20[1] = fRec20[0];
			fRec21[1] = fRec21[0];
			fRec22[1] = fRec22[0];
			fRec23[1] = fRec23[0];
			fRec24[1] = fRec24[0];
			fRec25[1] = fRec25[0];
			fRec26[1] = fRec26[0];
			fRec27[1] = fRec27[0];
			fRec28[1] = fRec28[0];
			fRec29[1] = fRec29[0];
			fRec30[1] = fRec30[0];
			fRec31[1] = fRec31[0];
			fRec32[1] = fRec32[0];
			fRec33[1] = fRec33[0];
			fRec34[1] = fRec34[0];
			fRec35[1] = fRec35[0];
			fRec36[1] = fRec36[0];
			fRec37[1] = fRec37[0];
			fRec38[1] = fRec38[0];
			fRec39[1] = fRec39[0];
			fRec40[1] = fRec40[0];
			fRec41[1] = fRec41[0];
			fRec42[1] = fRec42[0];
			fRec43[1] = fRec43[0];
			fRec44[1] = fRec44[0];
			fRec45[1] = fRec45[0];
			fRec46[1] = fRec46[0];
			fRec47[1] = fRec47[0];
			fRec74[1] = fRec74[0];
			fRec75[1] = fRec75[0];
			fRec76[1] = fRec76[0];
			fRec78[1] = fRec78[0];
			fRec77[1] = fRec77[0];
			fRec79[1] = fRec79[0];
			fRec81[1] = fRec81[0];
			fRec80[1] = fRec80[0];
		}
	}

};

#endif
