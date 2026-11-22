/* ------------------------------------------------------------
name: "shoebox_hall"
Code generated with Faust 2.88.0 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 1 -cn ShoeboxHallDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __ShoeboxHallDsp_H__
#define  __ShoeboxHallDsp_H__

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
#define FAUSTCLASS ShoeboxHallDsp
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

static float ShoeboxHallDsp_faustpower2_f(float value) {
	return value * value;
}

class ShoeboxHallDsp : public dsp {
	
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
	float fRec3[2];
	float fConst9;
	float fRec69[2];
	float fRec4[2];
	float fConst10;
	float fRec70[2];
	float fRec5[2];
	float fConst11;
	float fRec71[2];
	float fRec6[2];
	float fRec7[2];
	float fConst12;
	float fConst13;
	float fRec8[2];
	float fRec9[2];
	float fConst14;
	float fRec72[2];
	float fRec10[2];
	float fRec11[2];
	float fRec12[2];
	float fRec13[2];
	float fRec14[2];
	float fRec15[2];
	float fRec16[2];
	float fRec17[2];
	float fRec18[2];
	float fConst15;
	float fRec73[2];
	float fRec19[2];
	float fRec20[2];
	float fRec21[2];
	float fRec22[2];
	float fConst16;
	FAUSTFLOAT fHslider3;
	float fConst17;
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
	float fRec77[2];
	float fVec1[2048];
	float fConst18;
	float fRec76[2];
	float fVec2[4096];
	float fConst19;
	float fRec78[2];
	float fVec3[4096];
	float fConst20;
	float fRec79[2];
	float fVec4[2048];
	float fConst21;
	float fRec81[2];
	float fVec5[4096];
	float fConst22;
	float fRec82[2];
	float fVec6[4096];
	float fConst23;
	float fRec83[2];
	float fVec7[8192];
	float fConst24;
	float fConst25;
	float fConst26;
	float fRec80[2];
	FAUSTFLOAT fHslider7;
	float fRec84[2];
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT fHslider9;
	FAUSTFLOAT fHslider10;
	FAUSTFLOAT fHslider11;
	float fVec8[1024];
	int iConst27;
	float fVec9[1024];
	int iConst28;
	float fVec10[256];
	int iConst29;
	float fVec11[128];
	int iConst30;
	float fVec12[8192];
	float fConst31;
	float fRec85[2];
	float fRec48[65536];
	float fRec49[65536];
	float fVec13[512];
	int iConst32;
	float fVec14[512];
	int iConst33;
	float fVec15[128];
	int iConst34;
	float fVec16[64];
	int iConst35;
	float fRec50[32768];
	float fVec17[1024];
	int iConst36;
	float fVec18[1024];
	int iConst37;
	float fVec19[512];
	int iConst38;
	float fVec20[512];
	int iConst39;
	float fRec51[131072];
	float fRec52[131072];
	float fRec53[32768];
	float fVec21[1024];
	int iConst40;
	float fVec22[1024];
	int iConst41;
	float fVec23[256];
	int iConst42;
	float fVec24[256];
	int iConst43;
	float fRec54[131072];
	float fRec55[131072];
	float fRec56[65536];
	float fRec57[65536];
	float fRec58[131072];
	float fRec59[32768];
	float fRec60[65536];
	float fRec61[131072];
	float fRec62[65536];
	float fRec63[65536];
	
 public:
	ShoeboxHallDsp() {
	}
	
	ShoeboxHallDsp(const ShoeboxHallDsp&) = default;
	
	virtual ~ShoeboxHallDsp() = default;
	
	ShoeboxHallDsp& operator=(const ShoeboxHallDsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.23.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 1 -cn ShoeboxHallDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("delays.lib/name", "Faust Delay Library");
		m->declare("delays.lib/version", "1.2.0");
		m->declare("filename", "shoebox_hall.dsp");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("name", "shoebox_hall");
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
		fConst1 = 0.89f / fConst0;
		fConst2 = std::exp(-(5e+01f / fConst0));
		fConst3 = 1.0f - fConst2;
		fConst4 = 0.47f * fConst0;
		fConst5 = std::exp(-(6.2831855f * (std::max<float>(2e+01f, std::min<float>(fConst4, 165.0f)) / fConst0)));
		fConst6 = 1.0f - fConst5;
		fConst7 = 1.13f / fConst0;
		fConst8 = 1.0f / fConst0;
		fConst9 = 1.07f / fConst0;
		fConst10 = 0.93f / fConst0;
		fConst11 = 0.97f / fConst0;
		fConst12 = std::exp(-(6.2831855f * (std::max<float>(2e+01f, std::min<float>(fConst4, 7.2e+02f)) / fConst0)));
		fConst13 = 1.0f - fConst12;
		fConst14 = 1.23f / fConst0;
		fConst15 = 1.19f / fConst0;
		fConst16 = 0.48f * fConst0;
		fConst17 = 6.2831855f / fConst0;
		fConst18 = 0.00313f * fConst0;
		fConst19 = 0.00571f * fConst0;
		fConst20 = 0.00929f * fConst0;
		fConst21 = 0.00367f * fConst0;
		fConst22 = 0.00643f * fConst0;
		fConst23 = 0.01013f * fConst0;
		fConst24 = 0.0173f * fConst0;
		fConst25 = std::exp(-(6.2831855f * (std::max<float>(2e+01f, std::min<float>(fConst4, 2.6e+03f)) / fConst0)));
		fConst26 = 1.0f - fConst25;
		iConst27 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0031041666f * fConst0 + 0.5f)))));
		iConst28 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0027291668f * fConst0 + 0.5f)))));
		iConst29 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.00077083334f * fConst0 + 0.5f)))));
		iConst30 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.00060416665f * fConst0 + 0.5f)))));
		fConst31 = 0.0209f * fConst0;
		iConst32 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0023541667f * fConst0 + 0.5f)))));
		iConst33 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0020208333f * fConst0 + 0.5f)))));
		iConst34 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.00039583334f * fConst0 + 0.5f)))));
		iConst35 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.00027083332f * fConst0 + 0.5f)))));
		iConst36 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0046458333f * fConst0 + 0.5f)))));
		iConst37 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.004145833f * fConst0 + 0.5f)))));
		iConst38 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0017291667f * fConst0 + 0.5f)))));
		iConst39 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0014791667f * fConst0 + 0.5f)))));
		iConst40 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0037708334f * fConst0 + 0.5f)))));
		iConst41 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0034791667f * fConst0 + 0.5f)))));
		iConst42 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0012291666f * fConst0 + 0.5f)))));
		iConst43 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0009791667f * fConst0 + 0.5f)))));
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(0.4f);
		fHslider1 = static_cast<FAUSTFLOAT>(18.0f);
		fHslider2 = static_cast<FAUSTFLOAT>(1e+02f);
		fHslider3 = static_cast<FAUSTFLOAT>(7.5e+03f);
		fHslider4 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider5 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider6 = static_cast<FAUSTFLOAT>(8e+01f);
		fHslider7 = static_cast<FAUSTFLOAT>(45.0f);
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
			fRec3[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fRec69[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fRec4[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fRec70[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec5[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fRec71[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec6[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec7[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fRec8[l17] = 0.0f;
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
			fRec14[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = faust_wrap_add(l25, 1)) {
			fRec15[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			fRec16[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = faust_wrap_add(l27, 1)) {
			fRec17[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = faust_wrap_add(l28, 1)) {
			fRec18[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = faust_wrap_add(l29, 1)) {
			fRec73[l29] = 0.0f;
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
			fRec77[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2048; l62 = faust_wrap_add(l62, 1)) {
			fVec1[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = faust_wrap_add(l63, 1)) {
			fRec76[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 4096; l64 = faust_wrap_add(l64, 1)) {
			fVec2[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = faust_wrap_add(l65, 1)) {
			fRec78[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 4096; l66 = faust_wrap_add(l66, 1)) {
			fVec3[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = faust_wrap_add(l67, 1)) {
			fRec79[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2048; l68 = faust_wrap_add(l68, 1)) {
			fVec4[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = faust_wrap_add(l69, 1)) {
			fRec81[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 4096; l70 = faust_wrap_add(l70, 1)) {
			fVec5[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = faust_wrap_add(l71, 1)) {
			fRec82[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 4096; l72 = faust_wrap_add(l72, 1)) {
			fVec6[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = faust_wrap_add(l73, 1)) {
			fRec83[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 8192; l74 = faust_wrap_add(l74, 1)) {
			fVec7[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = faust_wrap_add(l75, 1)) {
			fRec80[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = faust_wrap_add(l76, 1)) {
			fRec84[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 1024; l77 = faust_wrap_add(l77, 1)) {
			fVec8[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 1024; l78 = faust_wrap_add(l78, 1)) {
			fVec9[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 256; l79 = faust_wrap_add(l79, 1)) {
			fVec10[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 128; l80 = faust_wrap_add(l80, 1)) {
			fVec11[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 8192; l81 = faust_wrap_add(l81, 1)) {
			fVec12[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = faust_wrap_add(l82, 1)) {
			fRec85[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 65536; l83 = faust_wrap_add(l83, 1)) {
			fRec48[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 65536; l84 = faust_wrap_add(l84, 1)) {
			fRec49[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 512; l85 = faust_wrap_add(l85, 1)) {
			fVec13[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 512; l86 = faust_wrap_add(l86, 1)) {
			fVec14[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 128; l87 = faust_wrap_add(l87, 1)) {
			fVec15[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 64; l88 = faust_wrap_add(l88, 1)) {
			fVec16[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 32768; l89 = faust_wrap_add(l89, 1)) {
			fRec50[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 1024; l90 = faust_wrap_add(l90, 1)) {
			fVec17[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 1024; l91 = faust_wrap_add(l91, 1)) {
			fVec18[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 512; l92 = faust_wrap_add(l92, 1)) {
			fVec19[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 512; l93 = faust_wrap_add(l93, 1)) {
			fVec20[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 131072; l94 = faust_wrap_add(l94, 1)) {
			fRec51[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 131072; l95 = faust_wrap_add(l95, 1)) {
			fRec52[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 32768; l96 = faust_wrap_add(l96, 1)) {
			fRec53[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 1024; l97 = faust_wrap_add(l97, 1)) {
			fVec21[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 1024; l98 = faust_wrap_add(l98, 1)) {
			fVec22[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 256; l99 = faust_wrap_add(l99, 1)) {
			fVec23[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 256; l100 = faust_wrap_add(l100, 1)) {
			fVec24[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 131072; l101 = faust_wrap_add(l101, 1)) {
			fRec54[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 131072; l102 = faust_wrap_add(l102, 1)) {
			fRec55[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 65536; l103 = faust_wrap_add(l103, 1)) {
			fRec56[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 65536; l104 = faust_wrap_add(l104, 1)) {
			fRec57[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 131072; l105 = faust_wrap_add(l105, 1)) {
			fRec58[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 32768; l106 = faust_wrap_add(l106, 1)) {
			fRec59[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 65536; l107 = faust_wrap_add(l107, 1)) {
			fRec60[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 131072; l108 = faust_wrap_add(l108, 1)) {
			fRec61[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 65536; l109 = faust_wrap_add(l109, 1)) {
			fRec62[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 65536; l110 = faust_wrap_add(l110, 1)) {
			fRec63[l110] = 0.0f;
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
	
	virtual ShoeboxHallDsp* clone() {
		return new ShoeboxHallDsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("shoebox_hall");
		ui_interface->addHorizontalSlider("character", &fHslider7, FAUSTFLOAT(45.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("damp_air", &fHslider3, FAUSTFLOAT(7.5e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.8e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("damp_hmid", &fHslider8, FAUSTFLOAT(0.85f), FAUSTFLOAT(0.3f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("damp_lmid", &fHslider10, FAUSTFLOAT(1.05f), FAUSTFLOAT(0.4f), FAUSTFLOAT(1.8f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("damp_sub", &fHslider11, FAUSTFLOAT(1.1f), FAUSTFLOAT(0.3f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("decay", &fHslider9, FAUSTFLOAT(2.2f), FAUSTFLOAT(0.15f), FAUSTFLOAT(25.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("diffusion", &fHslider6, FAUSTFLOAT(8e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("freeze", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("mod_depth", &fHslider1, FAUSTFLOAT(18.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("mod_rate", &fHslider0, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("overdub", &fHslider4, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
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
		float fSlow9 = std::max<float>(0.0f, std::min<float>(0.25f, fConst10 * fSlow0));
		float fSlow10 = std::max<float>(0.0f, std::min<float>(0.25f, fConst11 * fSlow0));
		float fSlow11 = std::max<float>(0.0f, std::min<float>(0.25f, fConst14 * fSlow0));
		float fSlow12 = std::max<float>(0.0f, std::min<float>(0.25f, fConst15 * fSlow0));
		float fSlow13 = static_cast<float>(fHslider3);
		float fSlow14 = std::exp(-(fConst17 * std::max<float>(2e+01f, std::min<float>(fConst4, std::max<float>(9e+02f, std::min<float>(fConst16, 1.25f * fSlow13))))));
		float fSlow15 = 1.0f - fSlow14;
		float fSlow16 = static_cast<float>(fHslider4);
		float fSlow17 = fConst3 * fSlow16;
		float fSlow18 = static_cast<float>(fHslider5);
		float fSlow19 = fConst3 * fSlow18;
		float fSlow20 = std::max<float>(0.0f, std::min<float>(1.0f, 0.01f * static_cast<float>(fHslider6)));
		float fSlow21 = fConst3 * fSlow20;
		float fSlow22 = static_cast<float>(fHslider7);
		float fSlow23 = fConst3 * fSlow22;
		float fSlow24 = static_cast<float>(fHslider9);
		float fSlow25 = std::max<float>(0.04f, fSlow24 * static_cast<float>(fHslider8));
		float fSlow26 = fSlow4 * (2.5f * std::max<float>(0.0f, std::min<float>(1.0f, 5.952381e-05f * (1.8e+04f - fSlow13))) + 1.0f) / fSlow25;
		float fSlow27 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.8240952f * fSlow26))));
		float fSlow28 = fSlow4 / fSlow25;
		float fSlow29 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.8240952f * fSlow28))));
		float fSlow30 = fSlow4 / std::max<float>(0.04f, fSlow24 * static_cast<float>(fHslider10));
		float fSlow31 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.8240952f * fSlow30))));
		float fSlow32 = fSlow4 / std::max<float>(0.04f, fSlow24 * static_cast<float>(fHslider11));
		float fSlow33 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.8240952f * fSlow32))));
		float fSlow34 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4552211f * fSlow26))));
		float fSlow35 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4552211f * fSlow28))));
		float fSlow36 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4552211f * fSlow30))));
		float fSlow37 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4552211f * fSlow32))));
		float fSlow38 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.6348227f * fSlow26))));
		float fSlow39 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.6348227f * fSlow28))));
		float fSlow40 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.6348227f * fSlow30))));
		float fSlow41 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.6348227f * fSlow32))));
		float fSlow42 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.30601355f * fSlow26))));
		float fSlow43 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.30601355f * fSlow28))));
		float fSlow44 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.30601355f * fSlow30))));
		float fSlow45 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.30601355f * fSlow32))));
		float fSlow46 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.7260051f * fSlow26))));
		float fSlow47 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.7260051f * fSlow28))));
		float fSlow48 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.7260051f * fSlow30))));
		float fSlow49 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.7260051f * fSlow32))));
		float fSlow50 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.37785423f * fSlow26))));
		float fSlow51 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.37785423f * fSlow28))));
		float fSlow52 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.37785423f * fSlow30))));
		float fSlow53 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.37785423f * fSlow32))));
		float fSlow54 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.5436403f * fSlow26))));
		float fSlow55 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.5436403f * fSlow28))));
		float fSlow56 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.5436403f * fSlow30))));
		float fSlow57 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.5436403f * fSlow32))));
		float fSlow58 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.24384376f * fSlow26))));
		float fSlow59 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.24384376f * fSlow28))));
		float fSlow60 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.24384376f * fSlow30))));
		float fSlow61 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.24384376f * fSlow32))));
		float fSlow62 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.7757409f * fSlow26))));
		float fSlow63 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.7757409f * fSlow28))));
		float fSlow64 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.7757409f * fSlow30))));
		float fSlow65 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.7757409f * fSlow32))));
		float fSlow66 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4151561f * fSlow26))));
		float fSlow67 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4151561f * fSlow28))));
		float fSlow68 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4151561f * fSlow30))));
		float fSlow69 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4151561f * fSlow32))));
		float fSlow70 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.58923155f * fSlow26))));
		float fSlow71 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.58923155f * fSlow28))));
		float fSlow72 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.58923155f * fSlow30))));
		float fSlow73 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.58923155f * fSlow32))));
		float fSlow74 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.27423787f * fSlow26))));
		float fSlow75 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.27423787f * fSlow28))));
		float fSlow76 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.27423787f * fSlow30))));
		float fSlow77 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.27423787f * fSlow32))));
		float fSlow78 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.6790323f * fSlow26))));
		float fSlow79 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.6790323f * fSlow28))));
		float fSlow80 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.6790323f * fSlow30))));
		float fSlow81 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.6790323f * fSlow32))));
		float fSlow82 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.33917078f * fSlow26))));
		float fSlow83 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.33917078f * fSlow28))));
		float fSlow84 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.33917078f * fSlow30))));
		float fSlow85 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.33917078f * fSlow32))));
		float fSlow86 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4966676f * fSlow26))));
		float fSlow87 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4966676f * fSlow28))));
		float fSlow88 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4966676f * fSlow30))));
		float fSlow89 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4966676f * fSlow32))));
		float fSlow90 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.21483119f * fSlow26))));
		float fSlow91 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.21483119f * fSlow28))));
		float fSlow92 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.21483119f * fSlow30))));
		float fSlow93 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.21483119f * fSlow32))));
		float fSlow94 = std::max<float>(0.0f, std::min<float>(1.0f, 0.55f * fSlow20 + 0.45f));
		float fSlow95 = 0.856084f * fSlow94;
		float fSlow96 = std::sin(fSlow95);
		float fSlow97 = std::cos(fSlow95);
		float fSlow98 = 0.8953539f * fSlow94;
		float fSlow99 = std::sin(fSlow98);
		float fSlow100 = 0.92676985f * fSlow94;
		float fSlow101 = std::sin(fSlow100);
		float fSlow102 = std::cos(fSlow100);
		float fSlow103 = std::cos(fSlow98);
		float fSlow104 = 0.52621675f * fSlow94;
		float fSlow105 = std::cos(fSlow104);
		float fSlow106 = std::sin(fSlow104);
		float fSlow107 = 0.50265485f * fSlow94;
		float fSlow108 = std::sin(fSlow107);
		float fSlow109 = std::cos(fSlow107);
		float fSlow110 = 0.99745566f * fSlow94;
		float fSlow111 = std::cos(fSlow110);
		float fSlow112 = 0.57334065f * fSlow94;
		float fSlow113 = std::sin(fSlow112);
		float fSlow114 = std::cos(fSlow112);
		float fSlow115 = std::sin(fSlow110);
		float fSlow116 = 0.7382743f * fSlow94;
		float fSlow117 = std::cos(fSlow116);
		float fSlow118 = std::sin(fSlow116);
		float fSlow119 = 0.9503318f * fSlow94;
		float fSlow120 = std::sin(fSlow119);
		float fSlow121 = 1.0288715f * fSlow94;
		float fSlow122 = std::cos(fSlow121);
		float fSlow123 = std::sin(fSlow121);
		float fSlow124 = std::cos(fSlow119);
		float fSlow125 = 0.7696902f * fSlow94;
		float fSlow126 = std::sin(fSlow125);
		float fSlow127 = std::cos(fSlow125);
		float fSlow128 = 0.5576327f * fSlow94;
		float fSlow129 = std::sin(fSlow128);
		float fSlow130 = std::cos(fSlow128);
		float fSlow131 = 1.1152654f * fSlow94;
		float fSlow132 = std::cos(fSlow131);
		float fSlow133 = std::sin(fSlow131);
		float fSlow134 = 0.6518805f * fSlow94;
		float fSlow135 = std::cos(fSlow134);
		float fSlow136 = 0.6754424f * fSlow94;
		float fSlow137 = std::cos(fSlow136);
		float fSlow138 = std::sin(fSlow136);
		float fSlow139 = std::sin(fSlow134);
		float fSlow140 = 1.0681415f * fSlow94;
		float fSlow141 = std::sin(fSlow140);
		float fSlow142 = std::cos(fSlow140);
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			iVec0[0] = 1;
			fRec64[0] = fSlow1 - static_cast<float>((fSlow1 + fRec64[1]) >= 1.0f) + fRec64[1];
			float fTemp0 = 1.0f - 4.0f * std::fabs(fRec64[0] - static_cast<float>((0.5f + fRec64[0]) >= 1.0f));
			int iTemp1 = faust_wrap_sub(1, iVec0[1]);
			fRec65[0] = ((iTemp1) ? fSlow2 : fSlow3 + fConst2 * fRec65[1]);
			float fTemp2 = std::max<float>(0.0f, std::min<float>(1.0f, 0.01f * fRec65[0]));
			float fTemp3 = 0.00075f * fTemp2 * fTemp0 * (1.5f - 0.5f * ShoeboxHallDsp_faustpower2_f(fTemp0));
			fRec66[0] = ((iTemp1) ? fSlow4 : fSlow5 + fConst2 * fRec66[1]);
			float fTemp4 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (0.0491f * fRec66[0] + fTemp3)));
			int iTemp5 = static_cast<int>(fTemp4);
			float fTemp6 = static_cast<float>(iTemp5);
			float fTemp7 = fRec48[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, iTemp5))))) & 65535] * (1.0f - fTemp4 + fTemp6) + (fTemp4 - fTemp6) * fRec48[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp5)))))) & 65535];
			fRec0[0] = fConst5 * fRec0[1] + fConst6 * fTemp7;
			fRec67[0] = fSlow6 - static_cast<float>((fSlow6 + fRec67[1]) >= 1.0f) + fRec67[1];
			float fTemp8 = 1.0f - 4.0f * std::fabs(-0.125f - static_cast<float>((0.375f + fRec67[0]) >= 1.0f) + fRec67[0]);
			float fTemp9 = 0.00075f * fTemp2 * fTemp8 * (1.5f - 0.5f * ShoeboxHallDsp_faustpower2_f(fTemp8));
			float fTemp10 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (0.0443f * fRec66[0] + fTemp9)));
			int iTemp11 = static_cast<int>(fTemp10);
			float fTemp12 = static_cast<float>(iTemp11);
			float fTemp13 = fRec57[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, iTemp11))))) & 65535] * (1.0f - fTemp10 + fTemp12) + (fTemp10 - fTemp12) * fRec57[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp11)))))) & 65535];
			fRec1[0] = fConst5 * fRec1[1] + fConst6 * fTemp13;
			fRec68[0] = fSlow7 - static_cast<float>((fSlow7 + fRec68[1]) >= 1.0f) + fRec68[1];
			float fTemp14 = 1.0f - 4.0f * std::fabs(-0.5f - static_cast<float>(fRec68[0] >= 1.0f) + fRec68[0]);
			float fTemp15 = 0.00075f * fTemp2 * fTemp14 * (1.5f - 0.5f * ShoeboxHallDsp_faustpower2_f(fTemp14));
			float fTemp16 = std::max<float>(1.0f, std::min<float>(16382.0f, fConst0 * (0.0311f * fRec66[0] + fTemp15)));
			int iTemp17 = static_cast<int>(fTemp16);
			float fTemp18 = static_cast<float>(iTemp17);
			float fTemp19 = fRec59[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, iTemp17))))) & 32767] * (1.0f - fTemp16 + fTemp18) + (fTemp16 - fTemp18) * fRec59[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp17)))))) & 32767];
			fRec2[0] = fConst5 * fRec2[1] + fConst6 * fTemp19;
			float fTemp20 = std::max<float>(1.0f, std::min<float>(65534.0f, fConst0 * (0.0983f * fRec66[0] - fTemp3)));
			int iTemp21 = static_cast<int>(fTemp20);
			float fTemp22 = static_cast<float>(iTemp21);
			float fTemp23 = fRec52[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, iTemp21))))) & 131071] * (1.0f - fTemp20 + fTemp22) + (fTemp20 - fTemp22) * fRec52[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, faust_wrap_add(1, iTemp21)))))) & 131071];
			fRec3[0] = fConst5 * fRec3[1] + fConst6 * fTemp23;
			fRec69[0] = fSlow8 - static_cast<float>((fSlow8 + fRec69[1]) >= 1.0f) + fRec69[1];
			float fTemp24 = 1.0f - 4.0f * std::fabs(-0.375f - static_cast<float>((0.125f + fRec69[0]) >= 1.0f) + fRec69[0]);
			float fTemp25 = 0.00075f * fTemp2 * fTemp24 * (1.5f - 0.5f * ShoeboxHallDsp_faustpower2_f(fTemp24));
			float fTemp26 = std::max<float>(1.0f, std::min<float>(16382.0f, fConst0 * (0.0353f * fRec66[0] + fTemp25)));
			int iTemp27 = static_cast<int>(fTemp26);
			float fTemp28 = static_cast<float>(iTemp27);
			float fTemp29 = fRec50[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, iTemp27))))) & 32767] * (1.0f - fTemp26 + fTemp28) + (fTemp26 - fTemp28) * fRec50[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp27)))))) & 32767];
			fRec4[0] = fConst5 * fRec4[1] + fConst6 * fTemp29;
			fRec70[0] = fSlow9 - static_cast<float>((fSlow9 + fRec70[1]) >= 1.0f) + fRec70[1];
			float fTemp30 = 1.0f - 4.0f * std::fabs(-0.25f - static_cast<float>((0.25f + fRec70[0]) >= 1.0f) + fRec70[0]);
			float fTemp31 = 0.00075f * fTemp2 * fTemp30 * (1.5f - 0.5f * ShoeboxHallDsp_faustpower2_f(fTemp30));
			float fTemp32 = std::max<float>(1.0f, std::min<float>(16382.0f, fConst0 * (0.0397f * fRec66[0] + fTemp31)));
			int iTemp33 = static_cast<int>(fTemp32);
			float fTemp34 = static_cast<float>(iTemp33);
			float fTemp35 = fRec53[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, iTemp33))))) & 32767] * (1.0f - fTemp32 + fTemp34) + (fTemp32 - fTemp34) * fRec53[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp33)))))) & 32767];
			fRec5[0] = fConst5 * fRec5[1] + fConst6 * fTemp35;
			fRec71[0] = fSlow10 - static_cast<float>((fSlow10 + fRec71[1]) >= 1.0f) + fRec71[1];
			float fTemp36 = 1.0f - 4.0f * std::fabs(0.25f - static_cast<float>((0.75f + fRec71[0]) >= 1.0f) + fRec71[0]);
			float fTemp37 = 0.00075f * fTemp2 * fTemp36 * (1.5f - 0.5f * ShoeboxHallDsp_faustpower2_f(fTemp36));
			float fTemp38 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (0.0601f * fRec66[0] + fTemp37)));
			int iTemp39 = static_cast<int>(fTemp38);
			float fTemp40 = static_cast<float>(iTemp39);
			float fTemp41 = fRec56[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, iTemp39))))) & 65535] * (1.0f - fTemp38 + fTemp40) + (fTemp38 - fTemp40) * fRec56[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp39)))))) & 65535];
			fRec6[0] = fConst5 * fRec6[1] + fConst6 * fTemp41;
			float fTemp42 = std::max<float>(1.0f, std::min<float>(65534.0f, fConst0 * (0.0853f * fRec66[0] - fTemp31)));
			int iTemp43 = static_cast<int>(fTemp42);
			float fTemp44 = static_cast<float>(iTemp43);
			float fTemp45 = fRec58[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, iTemp43))))) & 131071] * (1.0f - fTemp42 + fTemp44) + (fTemp42 - fTemp44) * fRec58[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, faust_wrap_add(1, iTemp43)))))) & 131071];
			fRec7[0] = fConst5 * fRec7[1] + fConst6 * fTemp45;
			fRec8[0] = fConst12 * fRec8[1] + fConst13 * (fTemp41 - fRec6[0]);
			fRec9[0] = fConst12 * fRec9[1] + fConst13 * (fTemp19 - fRec2[0]);
			fRec72[0] = fSlow11 - static_cast<float>((fSlow11 + fRec72[1]) >= 1.0f) + fRec72[1];
			float fTemp46 = 1.0f - 4.0f * std::fabs(0.375f - static_cast<float>((0.875f + fRec72[0]) >= 1.0f) + fRec72[0]);
			float fTemp47 = 0.00075f * fTemp2 * fTemp46 * (1.5f - 0.5f * ShoeboxHallDsp_faustpower2_f(fTemp46));
			float fTemp48 = std::max<float>(1.0f, std::min<float>(65534.0f, fConst0 * (0.1193f * fRec66[0] - fTemp47)));
			int iTemp49 = static_cast<int>(fTemp48);
			float fTemp50 = static_cast<float>(iTemp49);
			float fTemp51 = fRec55[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, iTemp49))))) & 131071] * (1.0f - fTemp48 + fTemp50) + (fTemp48 - fTemp50) * fRec55[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, faust_wrap_add(1, iTemp49)))))) & 131071];
			fRec10[0] = fConst5 * fRec10[1] + fConst6 * fTemp51;
			fRec11[0] = fConst12 * fRec11[1] + fConst13 * (fTemp45 - fRec7[0]);
			fRec12[0] = fConst12 * fRec12[1] + fConst13 * (fTemp7 - fRec0[0]);
			float fTemp52 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (0.0719f * fRec66[0] - fTemp15)));
			int iTemp53 = static_cast<int>(fTemp52);
			float fTemp54 = static_cast<float>(iTemp53);
			float fTemp55 = fRec62[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, iTemp53))))) & 65535] * (1.0f - fTemp52 + fTemp54) + (fTemp52 - fTemp54) * fRec62[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp53)))))) & 65535];
			fRec13[0] = fConst5 * fRec13[1] + fConst6 * fTemp55;
			float fTemp56 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (fTemp47 + 0.0659f * fRec66[0])));
			int iTemp57 = static_cast<int>(fTemp56);
			float fTemp58 = static_cast<float>(iTemp57);
			float fTemp59 = fRec49[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, iTemp57))))) & 65535] * (1.0f - fTemp56 + fTemp58) + (fTemp56 - fTemp58) * fRec49[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp57)))))) & 65535];
			fRec14[0] = fConst5 * fRec14[1] + fConst6 * fTemp59;
			float fTemp60 = std::max<float>(1.0f, std::min<float>(65534.0f, fConst0 * (0.0919f * fRec66[0] - fTemp9)));
			int iTemp61 = static_cast<int>(fTemp60);
			float fTemp62 = static_cast<float>(iTemp61);
			float fTemp63 = fRec54[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, iTemp61))))) & 131071] * (1.0f - fTemp60 + fTemp62) + (fTemp60 - fTemp62) * fRec54[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, faust_wrap_add(1, iTemp61)))))) & 131071];
			fRec15[0] = fConst5 * fRec15[1] + fConst6 * fTemp63;
			float fTemp64 = std::max<float>(1.0f, std::min<float>(65534.0f, fConst0 * (0.1123f * fRec66[0] - fTemp37)));
			int iTemp65 = static_cast<int>(fTemp64);
			float fTemp66 = static_cast<float>(iTemp65);
			float fTemp67 = fRec51[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, iTemp65))))) & 131071] * (1.0f - fTemp64 + fTemp66) + (fTemp64 - fTemp66) * fRec51[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, faust_wrap_add(1, iTemp65)))))) & 131071];
			fRec16[0] = fConst5 * fRec16[1] + fConst6 * fTemp67;
			float fTemp68 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (0.0787f * fRec66[0] - fTemp25)));
			int iTemp69 = static_cast<int>(fTemp68);
			float fTemp70 = static_cast<float>(iTemp69);
			float fTemp71 = fRec63[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, iTemp69))))) & 65535] * (1.0f - fTemp68 + fTemp70) + (fTemp68 - fTemp70) * fRec63[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp69)))))) & 65535];
			fRec17[0] = fConst5 * fRec17[1] + fConst6 * fTemp71;
			fRec18[0] = fConst12 * fRec18[1] + fConst13 * (fTemp55 - fRec13[0]);
			fRec73[0] = fSlow12 - static_cast<float>((fSlow12 + fRec73[1]) >= 1.0f) + fRec73[1];
			float fTemp72 = 1.0f - 4.0f * std::fabs(0.125f - static_cast<float>((0.625f + fRec73[0]) >= 1.0f) + fRec73[0]);
			float fTemp73 = 0.00075f * fTemp2 * fTemp72 * (1.5f - 0.5f * ShoeboxHallDsp_faustpower2_f(fTemp72));
			float fTemp74 = std::max<float>(1.0f, std::min<float>(65534.0f, fConst0 * (0.1051f * fRec66[0] - fTemp73)));
			int iTemp75 = static_cast<int>(fTemp74);
			float fTemp76 = static_cast<float>(iTemp75);
			float fTemp77 = fRec61[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, iTemp75))))) & 131071] * (1.0f - fTemp74 + fTemp76) + (fTemp74 - fTemp76) * fRec61[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, faust_wrap_add(1, iTemp75)))))) & 131071];
			fRec19[0] = fConst5 * fRec19[1] + fConst6 * fTemp77;
			fRec20[0] = fConst12 * fRec20[1] + fConst13 * (fTemp59 - fRec14[0]);
			fRec21[0] = fConst12 * fRec21[1] + fConst13 * (fTemp13 - fRec1[0]);
			float fTemp78 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (fTemp73 + 0.0547f * fRec66[0])));
			int iTemp79 = static_cast<int>(fTemp78);
			float fTemp80 = static_cast<float>(iTemp79);
			float fTemp81 = fRec60[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, iTemp79))))) & 65535] * (1.0f - fTemp78 + fTemp80) + (fTemp78 - fTemp80) * fRec60[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp79)))))) & 65535];
			fRec22[0] = fConst5 * fRec22[1] + fConst6 * fTemp81;
			float fTemp82 = fRec0[0] + fRec12[0];
			fRec23[0] = fSlow14 * fRec23[1] + fSlow15 * (fTemp7 - fTemp82);
			float fTemp83 = fRec13[0] + fRec18[0];
			fRec24[0] = fSlow14 * fRec24[1] + fSlow15 * (fTemp55 - fTemp83);
			fRec25[0] = fConst12 * fRec25[1] + fConst13 * (fTemp81 - fRec22[0]);
			float fTemp84 = fRec14[0] + fRec20[0];
			fRec26[0] = fSlow14 * fRec26[1] + fSlow15 * (fTemp59 - fTemp84);
			fRec27[0] = fConst12 * fRec27[1] + fConst13 * (fTemp29 - fRec4[0]);
			float fTemp85 = fRec7[0] + fRec11[0];
			fRec28[0] = fSlow14 * fRec28[1] + fSlow15 * (fTemp45 - fTemp85);
			fRec29[0] = fConst12 * fRec29[1] + fConst13 * (fTemp35 - fRec5[0]);
			fRec30[0] = fConst12 * fRec30[1] + fConst13 * (fTemp23 - fRec3[0]);
			float fTemp86 = fRec3[0] + fRec30[0];
			fRec31[0] = fSlow14 * fRec31[1] + fSlow15 * (fTemp23 - fTemp86);
			fRec32[0] = fConst12 * fRec32[1] + fConst13 * (fTemp63 - fRec15[0]);
			float fTemp87 = fRec22[0] + fRec25[0];
			fRec33[0] = fSlow14 * fRec33[1] + fSlow15 * (fTemp81 - fTemp87);
			float fTemp88 = fRec2[0] + fRec9[0];
			fRec34[0] = fSlow14 * fRec34[1] + fSlow15 * (fTemp19 - fTemp88);
			float fTemp89 = fRec6[0] + fRec8[0];
			fRec35[0] = fSlow14 * fRec35[1] + fSlow15 * (fTemp41 - fTemp89);
			fRec36[0] = fConst12 * fRec36[1] + fConst13 * (fTemp51 - fRec10[0]);
			fRec37[0] = fConst12 * fRec37[1] + fConst13 * (fTemp71 - fRec17[0]);
			float fTemp90 = fRec5[0] + fRec29[0];
			fRec38[0] = fSlow14 * fRec38[1] + fSlow15 * (fTemp35 - fTemp90);
			fRec39[0] = fConst12 * fRec39[1] + fConst13 * (fTemp67 - fRec16[0]);
			fRec40[0] = fConst12 * fRec40[1] + fConst13 * (fTemp77 - fRec19[0]);
			float fTemp91 = fRec19[0] + fRec40[0];
			fRec41[0] = fSlow14 * fRec41[1] + fSlow15 * (fTemp77 - fTemp91);
			float fTemp92 = fRec4[0] + fRec27[0];
			fRec42[0] = fSlow14 * fRec42[1] + fSlow15 * (fTemp29 - fTemp92);
			float fTemp93 = fRec17[0] + fRec37[0];
			fRec43[0] = fSlow14 * fRec43[1] + fSlow15 * (fTemp71 - fTemp93);
			float fTemp94 = fRec1[0] + fRec21[0];
			fRec44[0] = fSlow14 * fRec44[1] + fSlow15 * (fTemp13 - fTemp94);
			float fTemp95 = fRec16[0] + fRec39[0];
			fRec45[0] = fSlow14 * fRec45[1] + fSlow15 * (fTemp67 - fTemp95);
			float fTemp96 = fRec15[0] + fRec32[0];
			fRec46[0] = fSlow14 * fRec46[1] + fSlow15 * (fTemp63 - fTemp96);
			float fTemp97 = fRec10[0] + fRec36[0];
			fRec47[0] = fSlow14 * fRec47[1] + fSlow15 * (fTemp51 - fTemp97);
			fRec74[0] = ((iTemp1) ? fSlow16 : fSlow17 + fConst2 * fRec74[1]);
			float fTemp98 = std::max<float>(0.0f, std::min<float>(1.0f, fRec74[0]));
			fRec75[0] = ((iTemp1) ? fSlow18 : fSlow19 + fConst2 * fRec75[1]);
			float fTemp99 = std::max<float>(0.0f, std::min<float>(1.0f, fRec75[0]));
			float fTemp100 = std::max<float>(0.0f, std::min<float>(1.0f, 1.0f + fTemp99 * (-1.0f + 0.35f * fTemp98)));
			fRec77[0] = ((iTemp1) ? fSlow20 : fSlow21 + fConst2 * fRec77[1]);
			float fTemp101 = 0.25f + 0.42f * fRec77[0];
			float fTemp102 = fTemp101 * fRec76[1] + static_cast<float>(input0[i0]) * fTemp100;
			fVec1[IOTA0 & 2047] = fTemp102;
			float fTemp103 = std::max<float>(1.0f, std::min<float>(2046.0f, -1.0f + fConst18 * fRec66[0]));
			int iTemp104 = static_cast<int>(fTemp103);
			float fTemp105 = static_cast<float>(iTemp104);
			fRec76[0] = fVec1[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, iTemp104)))) & 2047] * (1.0f - fTemp103 + fTemp105) + (fTemp103 - fTemp105) * fVec1[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, faust_wrap_add(1, iTemp104))))) & 2047];
			float fTemp106 = fRec76[1] + fTemp101 * (0.92f * fRec78[1] - fTemp102);
			fVec2[IOTA0 & 4095] = fTemp106;
			float fTemp107 = std::max<float>(1.0f, std::min<float>(4094.0f, -1.0f + fConst19 * fRec66[0]));
			int iTemp108 = static_cast<int>(fTemp107);
			float fTemp109 = static_cast<float>(iTemp108);
			fRec78[0] = fVec2[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, iTemp108)))) & 4095] * (1.0f - fTemp107 + fTemp109) + (fTemp107 - fTemp109) * fVec2[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, faust_wrap_add(1, iTemp108))))) & 4095];
			float fTemp110 = fRec78[1] + fTemp101 * (0.85f * fRec79[1] - 0.92f * fTemp106);
			fVec3[IOTA0 & 4095] = fTemp110;
			float fTemp111 = std::max<float>(1.0f, std::min<float>(4094.0f, -1.0f + fConst20 * fRec66[0]));
			int iTemp112 = static_cast<int>(fTemp111);
			float fTemp113 = static_cast<float>(iTemp112);
			fRec79[0] = fVec3[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, iTemp112)))) & 4095] * (1.0f - fTemp111 + fTemp113) + (fTemp111 - fTemp113) * fVec3[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, faust_wrap_add(1, iTemp112))))) & 4095];
			float fTemp114 = 0.85f * fTemp101 * fTemp110;
			float fTemp115 = fTemp101 * fRec81[1] + static_cast<float>(input1[i0]) * fTemp100;
			fVec4[IOTA0 & 2047] = fTemp115;
			float fTemp116 = std::max<float>(1.0f, std::min<float>(2046.0f, -1.0f + fConst21 * fRec66[0]));
			int iTemp117 = static_cast<int>(fTemp116);
			float fTemp118 = static_cast<float>(iTemp117);
			fRec81[0] = fVec4[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, iTemp117)))) & 2047] * (1.0f - fTemp116 + fTemp118) + (fTemp116 - fTemp118) * fVec4[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, faust_wrap_add(1, iTemp117))))) & 2047];
			float fTemp119 = fRec81[1] + fTemp101 * (0.92f * fRec82[1] - fTemp115);
			fVec5[IOTA0 & 4095] = fTemp119;
			float fTemp120 = std::max<float>(1.0f, std::min<float>(4094.0f, -1.0f + fConst22 * fRec66[0]));
			int iTemp121 = static_cast<int>(fTemp120);
			float fTemp122 = static_cast<float>(iTemp121);
			fRec82[0] = fVec5[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, iTemp121)))) & 4095] * (1.0f - fTemp120 + fTemp122) + (fTemp120 - fTemp122) * fVec5[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, faust_wrap_add(1, iTemp121))))) & 4095];
			float fTemp123 = fRec82[1] + fTemp101 * (0.85f * fRec83[1] - 0.92f * fTemp119);
			fVec6[IOTA0 & 4095] = fTemp123;
			float fTemp124 = std::max<float>(1.0f, std::min<float>(4094.0f, -1.0f + fConst23 * fRec66[0]));
			int iTemp125 = static_cast<int>(fTemp124);
			float fTemp126 = static_cast<float>(iTemp125);
			fRec83[0] = fVec6[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, iTemp125)))) & 4095] * (1.0f - fTemp124 + fTemp126) + (fTemp124 - fTemp126) * fVec6[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, faust_wrap_add(1, iTemp125))))) & 4095];
			float fTemp127 = 0.85f * fTemp101 * fTemp123;
			float fTemp128 = fRec83[1] - fTemp127;
			fVec7[IOTA0 & 8191] = fTemp128;
			float fTemp129 = std::max<float>(1.0f, std::min<float>(8.19e+03f, fConst24 * fRec66[0]));
			int iTemp130 = static_cast<int>(fTemp129);
			float fTemp131 = static_cast<float>(iTemp130);
			fRec80[0] = fConst25 * fRec80[1] + fConst26 * (fVec7[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, iTemp130)))) & 8191] * (1.0f - fTemp129 + fTemp131) + (fTemp129 - fTemp131) * fVec7[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, faust_wrap_add(1, iTemp130))))) & 8191]);
			fRec84[0] = ((iTemp1) ? fSlow22 : fSlow23 + fConst2 * fRec84[1]);
			float fTemp132 = std::max<float>(0.0f, std::min<float>(1.0f, 0.01f * fRec84[0]));
			float fTemp133 = fRec79[1] + 0.28f * fTemp132 * fRec80[0];
			float fTemp134 = fTemp133 - fTemp114;
			float fTemp135 = fSlow33 * fRec10[0] + fSlow31 * fRec36[0] + fSlow29 * fRec47[0] + fSlow27 * (fTemp51 - (fTemp97 + fRec47[0]));
			float fTemp136 = fSlow37 * fRec14[0] + fSlow36 * fRec20[0] + fSlow35 * fRec26[0] + fSlow34 * (fTemp59 - (fTemp84 + fRec26[0]));
			float fTemp137 = fTemp136 - fTemp135;
			float fTemp138 = fSlow41 * fRec15[0] + fSlow40 * fRec32[0] + fSlow39 * fRec46[0] + fSlow38 * (fTemp63 - (fTemp96 + fRec46[0]));
			float fTemp139 = fSlow45 * fRec1[0] + fSlow44 * fRec21[0] + fSlow43 * fRec44[0] + fSlow42 * (fTemp13 - (fTemp94 + fRec44[0]));
			float fTemp140 = fTemp139 - fTemp138;
			float fTemp141 = fTemp140 + fTemp137;
			float fTemp142 = fSlow49 * fRec19[0] + fSlow48 * fRec40[0] + fSlow47 * fRec41[0] + fSlow46 * (fTemp77 - (fTemp91 + fRec41[0]));
			float fTemp143 = fSlow53 * fRec22[0] + fSlow52 * fRec25[0] + fSlow51 * fRec33[0] + fSlow50 * (fTemp81 - (fTemp87 + fRec33[0]));
			float fTemp144 = fTemp143 - fTemp142;
			float fTemp145 = fSlow57 * fRec17[0] + fSlow56 * fRec37[0] + fSlow55 * fRec43[0] + fSlow54 * (fTemp71 - (fTemp93 + fRec43[0]));
			float fTemp146 = fSlow61 * fRec4[0] + fSlow60 * fRec27[0] + fSlow59 * fRec42[0] + fSlow58 * (fTemp29 - (fTemp92 + fRec42[0]));
			float fTemp147 = fTemp146 - fTemp145;
			float fTemp148 = fTemp147 + fTemp144;
			float fTemp149 = fTemp148 - fTemp141;
			float fTemp150 = fSlow65 * fRec16[0] + fSlow64 * fRec39[0] + fSlow63 * fRec45[0] + fSlow62 * (fTemp67 - (fTemp95 + fRec45[0]));
			float fTemp151 = fSlow69 * fRec6[0] + fSlow68 * fRec8[0] + fSlow67 * fRec35[0] + fSlow66 * (fTemp41 - (fTemp89 + fRec35[0]));
			float fTemp152 = fTemp151 - fTemp150;
			float fTemp153 = fSlow73 * fRec7[0] + fSlow72 * fRec11[0] + fSlow71 * fRec28[0] + fSlow70 * (fTemp45 - (fTemp85 + fRec28[0]));
			float fTemp154 = fSlow77 * fRec5[0] + fSlow76 * fRec29[0] + fSlow75 * fRec38[0] + fSlow74 * (fTemp35 - (fTemp90 + fRec38[0]));
			float fTemp155 = fTemp154 - fTemp153;
			float fTemp156 = fTemp155 + fTemp152;
			float fTemp157 = fSlow81 * fRec3[0] + fSlow80 * fRec30[0] + fSlow79 * fRec31[0] + fSlow78 * (fTemp23 - (fTemp86 + fRec31[0]));
			float fTemp158 = fSlow85 * fRec0[0] + fSlow84 * fRec12[0] + fSlow83 * fRec23[0] + fSlow82 * (fTemp7 - (fTemp82 + fRec23[0]));
			float fTemp159 = fTemp158 - fTemp157;
			float fTemp160 = fSlow89 * fRec13[0] + fSlow88 * fRec18[0] + fSlow87 * fRec24[0] + fSlow86 * (fTemp55 - (fTemp83 + fRec24[0]));
			float fTemp161 = fSlow93 * fRec2[0] + fSlow92 * fRec9[0] + fSlow91 * fRec34[0] + fSlow90 * (fTemp19 - (fTemp88 + fRec34[0]));
			float fTemp162 = fTemp161 - fTemp160;
			float fTemp163 = fTemp162 + fTemp159;
			float fTemp164 = fTemp163 - fTemp156;
			float fTemp165 = fTemp99 * (1.0f - 0.025f * fTemp98);
			float fTemp166 = 1.0f - fTemp165;
			float fTemp167 = fTemp59 - fTemp51;
			float fTemp168 = fTemp13 - fTemp63;
			float fTemp169 = fTemp168 + fTemp167;
			float fTemp170 = fTemp81 - fTemp77;
			float fTemp171 = fTemp29 - fTemp71;
			float fTemp172 = fTemp171 + fTemp170;
			float fTemp173 = fTemp172 - fTemp169;
			float fTemp174 = fTemp41 - fTemp67;
			float fTemp175 = fTemp35 - fTemp45;
			float fTemp176 = fTemp175 + fTemp174;
			float fTemp177 = fTemp7 - fTemp23;
			float fTemp178 = fTemp19 - fTemp55;
			float fTemp179 = fTemp178 + fTemp177;
			float fTemp180 = fTemp179 - fTemp176;
			fVec8[IOTA0 & 1023] = fTemp165 * (fTemp180 - fTemp173) + fTemp166 * (fTemp164 - fTemp149);
			float fTemp181 = fVec8[(faust_wrap_sub(IOTA0, iConst27)) & 1023];
			fVec9[IOTA0 & 1023] = fTemp165 * (fTemp180 + fTemp173) + fTemp166 * (fTemp164 + fTemp149);
			float fTemp182 = fVec9[(faust_wrap_sub(IOTA0, iConst28)) & 1023];
			float fTemp183 = fSlow97 * fTemp182 - fSlow96 * fTemp181;
			float fTemp184 = fTemp136 + fTemp135;
			float fTemp185 = fTemp139 + fTemp138;
			float fTemp186 = fTemp185 + fTemp184;
			float fTemp187 = fTemp143 + fTemp142;
			float fTemp188 = fTemp146 + fTemp145;
			float fTemp189 = fTemp188 + fTemp187;
			float fTemp190 = fTemp189 - fTemp186;
			float fTemp191 = fTemp151 + fTemp150;
			float fTemp192 = fTemp154 + fTemp153;
			float fTemp193 = fTemp192 + fTemp191;
			float fTemp194 = fTemp158 + fTemp157;
			float fTemp195 = fTemp161 + fTemp160;
			float fTemp196 = fTemp195 + fTemp194;
			float fTemp197 = fTemp196 - fTemp193;
			float fTemp198 = fTemp51 + fTemp59;
			float fTemp199 = fTemp13 + fTemp63;
			float fTemp200 = fTemp199 + fTemp198;
			float fTemp201 = fTemp77 + fTemp81;
			float fTemp202 = fTemp29 + fTemp71;
			float fTemp203 = fTemp202 + fTemp201;
			float fTemp204 = fTemp203 - fTemp200;
			float fTemp205 = fTemp41 + fTemp67;
			float fTemp206 = fTemp35 + fTemp45;
			float fTemp207 = fTemp206 + fTemp205;
			float fTemp208 = fTemp7 + fTemp23;
			float fTemp209 = fTemp19 + fTemp55;
			float fTemp210 = fTemp209 + fTemp208;
			float fTemp211 = fTemp210 - fTemp207;
			fVec10[IOTA0 & 255] = fTemp165 * (fTemp211 - fTemp204) + fTemp166 * (fTemp197 - fTemp190);
			float fTemp212 = fVec10[(faust_wrap_sub(IOTA0, iConst29)) & 255];
			fVec11[IOTA0 & 127] = fTemp165 * (fTemp211 + fTemp204) + fTemp166 * (fTemp197 + fTemp190);
			float fTemp213 = fVec11[(faust_wrap_sub(IOTA0, iConst30)) & 127];
			float fTemp214 = fSlow102 * fTemp213 - fSlow101 * fTemp212;
			float fTemp215 = fRec79[1] - fTemp114;
			fVec12[IOTA0 & 8191] = fTemp215;
			float fTemp216 = std::max<float>(1.0f, std::min<float>(8.19e+03f, fConst31 * fRec66[0]));
			int iTemp217 = static_cast<int>(fTemp216);
			float fTemp218 = static_cast<float>(iTemp217);
			fRec85[0] = fConst25 * fRec85[1] + fConst26 * (fVec12[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, iTemp217)))) & 8191] * (1.0f - fTemp216 + fTemp218) + (fTemp216 - fTemp218) * fVec12[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, faust_wrap_add(1, iTemp217))))) & 8191]);
			float fTemp219 = fRec83[1] + 0.28f * fTemp132 * fRec85[0];
			float fTemp220 = fTemp219 - fTemp127;
			fRec48[IOTA0 & 65535] = 0.11f * fTemp220 + 0.25f * (fSlow103 * fTemp214 - fSlow99 * fTemp183) + 0.34f * fTemp134;
			float fTemp221 = fTemp114 - fTemp133;
			float fTemp222 = fSlow96 * fTemp182 + fSlow97 * fTemp181;
			float fTemp223 = fSlow101 * fTemp213 + fSlow102 * fTemp212;
			float fTemp224 = fTemp127 - fTemp219;
			fRec49[IOTA0 & 65535] = 0.33f * fTemp224 + 0.25f * (fSlow106 * fTemp223 + fSlow105 * fTemp222) + 0.08f * fTemp221;
			float fTemp225 = fTemp148 + fTemp141;
			float fTemp226 = fTemp163 + fTemp156;
			float fTemp227 = fTemp172 + fTemp169;
			float fTemp228 = fTemp179 + fTemp176;
			fVec13[IOTA0 & 511] = fTemp165 * (fTemp228 - fTemp227) + fTemp166 * (fTemp226 - fTemp225);
			float fTemp229 = fVec13[(faust_wrap_sub(IOTA0, iConst32)) & 511];
			fVec14[IOTA0 & 511] = fTemp165 * (fTemp228 + fTemp227) + fTemp166 * (fTemp226 + fTemp225);
			float fTemp230 = fVec14[(faust_wrap_sub(IOTA0, iConst33)) & 511];
			float fTemp231 = fSlow109 * fTemp230 - fSlow108 * fTemp229;
			float fTemp232 = fTemp189 + fTemp186;
			float fTemp233 = fTemp196 + fTemp193;
			float fTemp234 = fTemp203 + fTemp200;
			float fTemp235 = fTemp210 + fTemp207;
			fVec15[IOTA0 & 127] = fTemp165 * (fTemp235 - fTemp234) + fTemp166 * (fTemp233 - fTemp232);
			float fTemp236 = fVec15[(faust_wrap_sub(IOTA0, iConst34)) & 127];
			fVec16[IOTA0 & 63] = fTemp165 * (fTemp235 + fTemp234) + fTemp166 * (fTemp233 + fTemp232);
			float fTemp237 = fVec16[(faust_wrap_sub(IOTA0, iConst35)) & 63];
			float fTemp238 = fSlow114 * fTemp237 - fSlow113 * fTemp236;
			fRec50[IOTA0 & 32767] = 0.25f * (fSlow115 * fTemp238 + fSlow111 * fTemp231) + 0.09f * fTemp134 + 0.36f * fTemp220;
			float fTemp239 = fTemp140 - fTemp137;
			float fTemp240 = fTemp147 - fTemp144;
			float fTemp241 = fTemp240 - fTemp239;
			float fTemp242 = fTemp155 - fTemp152;
			float fTemp243 = fTemp162 - fTemp159;
			float fTemp244 = fTemp243 - fTemp242;
			float fTemp245 = fTemp168 - fTemp167;
			float fTemp246 = fTemp171 - fTemp170;
			float fTemp247 = fTemp246 - fTemp245;
			float fTemp248 = fTemp175 - fTemp174;
			float fTemp249 = fTemp178 - fTemp177;
			float fTemp250 = fTemp249 - fTemp248;
			fVec17[IOTA0 & 1023] = fTemp165 * (fTemp250 - fTemp247) + fTemp166 * (fTemp244 - fTemp241);
			float fTemp251 = fVec17[(faust_wrap_sub(IOTA0, iConst36)) & 1023];
			fVec18[IOTA0 & 1023] = fTemp165 * (fTemp250 + fTemp247) + fTemp166 * (fTemp244 + fTemp241);
			float fTemp252 = fVec18[(faust_wrap_sub(IOTA0, iConst37)) & 1023];
			float fTemp253 = fSlow118 * fTemp252 + fSlow117 * fTemp251;
			float fTemp254 = fTemp185 - fTemp184;
			float fTemp255 = fTemp188 - fTemp187;
			float fTemp256 = fTemp255 - fTemp254;
			float fTemp257 = fTemp192 - fTemp191;
			float fTemp258 = fTemp195 - fTemp194;
			float fTemp259 = fTemp258 - fTemp257;
			float fTemp260 = fTemp199 - fTemp198;
			float fTemp261 = fTemp202 - fTemp201;
			float fTemp262 = fTemp261 - fTemp260;
			float fTemp263 = fTemp206 - fTemp205;
			float fTemp264 = fTemp209 - fTemp208;
			float fTemp265 = fTemp264 - fTemp263;
			fVec19[IOTA0 & 511] = fTemp165 * (fTemp265 - fTemp262) + fTemp166 * (fTemp259 - fTemp256);
			float fTemp266 = fVec19[(faust_wrap_sub(IOTA0, iConst38)) & 511];
			fVec20[IOTA0 & 511] = fTemp165 * (fTemp265 + fTemp262) + fTemp166 * (fTemp259 + fTemp256);
			float fTemp267 = fVec20[(faust_wrap_sub(IOTA0, iConst39)) & 511];
			float fTemp268 = fSlow123 * fTemp267 + fSlow122 * fTemp266;
			fRec51[IOTA0 & 131071] = 0.25f * (fSlow124 * fTemp268 - fSlow120 * fTemp253) + 0.32f * fTemp221 + 0.11f * fTemp224;
			float fTemp269 = fSlow117 * fTemp252 - fSlow118 * fTemp251;
			float fTemp270 = fSlow122 * fTemp267 - fSlow123 * fTemp266;
			fRec52[IOTA0 & 131071] = 0.25f * (fSlow127 * fTemp270 - fSlow126 * fTemp269) + 0.33f * fTemp134 + 0.08f * fTemp220;
			float fTemp271 = fSlow108 * fTemp230 + fSlow109 * fTemp229;
			float fTemp272 = fSlow113 * fTemp237 + fSlow114 * fTemp236;
			fRec53[IOTA0 & 32767] = 0.25f * (fSlow130 * fTemp272 - fSlow129 * fTemp271) + 0.35f * fTemp221 + 0.1f * fTemp224;
			float fTemp273 = fTemp240 + fTemp239;
			float fTemp274 = fTemp243 + fTemp242;
			float fTemp275 = fTemp246 + fTemp245;
			float fTemp276 = fTemp249 + fTemp248;
			fVec21[IOTA0 & 1023] = fTemp165 * (fTemp276 - fTemp275) + fTemp166 * (fTemp274 - fTemp273);
			float fTemp277 = fVec21[(faust_wrap_sub(IOTA0, iConst40)) & 1023];
			fVec22[IOTA0 & 1023] = fTemp165 * (fTemp276 + fTemp275) + fTemp166 * (fTemp274 + fTemp273);
			float fTemp278 = fVec22[(faust_wrap_sub(IOTA0, iConst41)) & 1023];
			float fTemp279 = fSlow133 * fTemp278 + fSlow132 * fTemp277;
			float fTemp280 = fTemp255 + fTemp254;
			float fTemp281 = fTemp258 + fTemp257;
			float fTemp282 = fTemp261 + fTemp260;
			float fTemp283 = fTemp264 + fTemp263;
			fVec23[IOTA0 & 255] = fTemp165 * (fTemp283 - fTemp282) + fTemp166 * (fTemp281 - fTemp280);
			float fTemp284 = fVec23[(faust_wrap_sub(IOTA0, iConst42)) & 255];
			fVec24[IOTA0 & 255] = fTemp165 * (fTemp283 + fTemp282) + fTemp166 * (fTemp281 + fTemp280);
			float fTemp285 = fVec24[(faust_wrap_sub(IOTA0, iConst43)) & 255];
			float fTemp286 = fSlow138 * fTemp285 + fSlow137 * fTemp284;
			fRec54[IOTA0 & 131071] = 0.25f * (fSlow139 * fTemp286 + fSlow135 * fTemp279) + 0.09f * fTemp221 + 0.34f * fTemp224;
			fRec55[IOTA0 & 131071] = 0.25f * (fSlow120 * fTemp268 + fSlow124 * fTemp253) + 0.11f * fTemp221 + 0.32f * fTemp224;
			fRec56[IOTA0 & 65535] = 0.25f * (fSlow105 * fTemp223 - fSlow106 * fTemp222) + 0.33f * fTemp221 + 0.08f * fTemp224;
			fRec57[IOTA0 & 65535] = 0.25f * (fSlow129 * fTemp272 + fSlow130 * fTemp271) + 0.1f * fTemp221 + 0.35f * fTemp224;
			fRec58[IOTA0 & 131071] = 0.25f * (fSlow135 * fTemp286 - fSlow139 * fTemp279) + 0.34f * fTemp221 + 0.09f * fTemp224;
			fRec59[IOTA0 & 32767] = 0.25f * (fSlow111 * fTemp238 - fSlow115 * fTemp231) + 0.36f * fTemp134 + 0.09f * fTemp220;
			fRec60[IOTA0 & 65535] = 0.25f * (fSlow99 * fTemp214 + fSlow103 * fTemp183) + 0.11f * fTemp134 + 0.34f * fTemp220;
			fRec61[IOTA0 & 131071] = 0.25f * (fSlow126 * fTemp270 + fSlow127 * fTemp269) + 0.08f * fTemp134 + 0.33f * fTemp220;
			float fTemp287 = fSlow132 * fTemp278 - fSlow133 * fTemp277;
			float fTemp288 = fSlow137 * fTemp285 - fSlow138 * fTemp284;
			fRec62[IOTA0 & 65535] = 0.25f * (fSlow142 * fTemp288 - fSlow141 * fTemp287) + 0.35f * fTemp134 + 0.1f * fTemp220;
			fRec63[IOTA0 & 65535] = 0.25f * (fSlow141 * fTemp288 + fSlow142 * fTemp287) + 0.1f * fTemp134 + 0.35f * fTemp220;
			output0[i0] = static_cast<FAUSTFLOAT>(0.252f * (fRec59[IOTA0 & 32767] - fRec53[IOTA0 & 32767] + fRec48[IOTA0 & 65535] - fRec56[IOTA0 & 65535] + fRec62[IOTA0 & 65535] - fRec58[IOTA0 & 131071] + fRec52[IOTA0 & 131071] - fRec51[IOTA0 & 131071]));
			output1[i0] = static_cast<FAUSTFLOAT>(-(0.252f * (fRec55[IOTA0 & 131071] - (fRec61[IOTA0 & 131071] - (fRec54[IOTA0 & 131071] - (fRec63[IOTA0 & 65535] - (fRec49[IOTA0 & 65535] - (fRec60[IOTA0 & 65535] + (fRec50[IOTA0 & 32767] - fRec57[IOTA0 & 65535])))))))));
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
			fRec3[1] = fRec3[0];
			fRec69[1] = fRec69[0];
			fRec4[1] = fRec4[0];
			fRec70[1] = fRec70[0];
			fRec5[1] = fRec5[0];
			fRec71[1] = fRec71[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec72[1] = fRec72[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec15[1] = fRec15[0];
			fRec16[1] = fRec16[0];
			fRec17[1] = fRec17[0];
			fRec18[1] = fRec18[0];
			fRec73[1] = fRec73[0];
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
			fRec77[1] = fRec77[0];
			fRec76[1] = fRec76[0];
			fRec78[1] = fRec78[0];
			fRec79[1] = fRec79[0];
			fRec81[1] = fRec81[0];
			fRec82[1] = fRec82[0];
			fRec83[1] = fRec83[0];
			fRec80[1] = fRec80[0];
			fRec84[1] = fRec84[0];
			fRec85[1] = fRec85[0];
		}
	}

};

#endif
