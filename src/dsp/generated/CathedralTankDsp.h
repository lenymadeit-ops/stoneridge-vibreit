/* ------------------------------------------------------------
name: "cathedral_tank"
Code generated with Faust 2.88.0 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 1 -cn CathedralTankDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __CathedralTankDsp_H__
#define  __CathedralTankDsp_H__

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
#define FAUSTCLASS CathedralTankDsp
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

static float CathedralTankDsp_faustpower2_f(float value) {
	return value * value;
}

class CathedralTankDsp : public dsp {
	
 private:
	
	int IOTA0;
	int iVec0[2];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHslider1;
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fRec64[2];
	float fConst2;
	float fConst3;
	float fRec65[2];
	FAUSTFLOAT fHslider2;
	float fRec66[2];
	FAUSTFLOAT fHslider3;
	float fRec67[2];
	float fConst4;
	float fConst5;
	float fConst6;
	float fRec0[2];
	float fConst7;
	float fRec68[2];
	float fRec1[2];
	float fConst8;
	float fRec69[2];
	float fRec2[2];
	float fConst9;
	float fRec70[2];
	float fRec3[2];
	float fRec4[2];
	float fConst10;
	float fRec71[2];
	float fRec5[2];
	float fConst11;
	float fRec72[2];
	float fRec6[2];
	float fConst12;
	float fConst13;
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	float fRec10[2];
	float fRec11[2];
	float fConst14;
	float fRec73[2];
	float fRec12[2];
	float fRec13[2];
	float fRec14[2];
	float fConst15;
	float fRec74[2];
	float fRec15[2];
	float fRec16[2];
	float fRec17[2];
	float fRec18[2];
	float fRec19[2];
	float fRec20[2];
	float fRec21[2];
	float fConst16;
	FAUSTFLOAT fHslider4;
	float fConst17;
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
	float fConst18;
	float fRec76[2];
	FAUSTFLOAT fHslider5;
	float fRec78[2];
	FAUSTFLOAT fHslider6;
	float fRec79[2];
	FAUSTFLOAT fHslider7;
	float fRec81[2];
	float fVec1[2048];
	float fConst19;
	float fRec80[2];
	float fVec2[4096];
	float fConst20;
	float fRec82[2];
	float fVec3[8192];
	float fConst21;
	float fRec83[2];
	float fVec4[16384];
	float fConst22;
	float fRec84[2];
	float fConst23;
	float fConst24;
	float fRec77[16384];
	float fConst25;
	float fConst26;
	float fConst27;
	float fRec75[2];
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT fHslider9;
	FAUSTFLOAT fHslider10;
	FAUSTFLOAT fHslider11;
	float fVec5[1024];
	int iConst28;
	float fVec6[1024];
	int iConst29;
	float fVec7[512];
	int iConst30;
	float fVec8[512];
	int iConst31;
	float fVec9[2048];
	float fConst32;
	float fRec87[2];
	float fVec10[4096];
	float fConst33;
	float fRec88[2];
	float fVec11[8192];
	float fConst34;
	float fRec89[2];
	float fVec12[16384];
	float fConst35;
	float fRec90[2];
	float fRec86[16384];
	float fRec85[2];
	float fRec48[131072];
	float fVec13[1024];
	int iConst36;
	float fVec14[1024];
	int iConst37;
	float fVec15[256];
	int iConst38;
	float fVec16[128];
	int iConst39;
	float fRec49[131072];
	float fVec17[512];
	int iConst40;
	float fVec18[512];
	int iConst41;
	float fVec19[128];
	int iConst42;
	float fVec20[64];
	int iConst43;
	float fRec50[65536];
	float fRec51[65536];
	float fRec52[65536];
	float fRec53[65536];
	float fVec21[1024];
	int iConst44;
	float fVec22[1024];
	int iConst45;
	float fVec23[256];
	int iConst46;
	float fVec24[256];
	int iConst47;
	float fRec54[131072];
	float fRec55[131072];
	float fRec56[131072];
	float fRec57[131072];
	float fRec58[131072];
	float fRec59[131072];
	float fRec60[65536];
	float fRec61[65536];
	float fRec62[131072];
	float fRec63[131072];
	
 public:
	CathedralTankDsp() {
	}
	
	CathedralTankDsp(const CathedralTankDsp&) = default;
	
	virtual ~CathedralTankDsp() = default;
	
	CathedralTankDsp& operator=(const CathedralTankDsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.23.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 1 -cn CathedralTankDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("delays.lib/name", "Faust Delay Library");
		m->declare("delays.lib/version", "1.2.0");
		m->declare("filename", "cathedral_tank.dsp");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("name", "cathedral_tank");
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
		fConst1 = 1.0f / fConst0;
		fConst2 = std::exp(-(5e+01f / fConst0));
		fConst3 = 1.0f - fConst2;
		fConst4 = 0.47f * fConst0;
		fConst5 = std::exp(-(6.2831855f * (std::max<float>(2e+01f, std::min<float>(fConst4, 165.0f)) / fConst0)));
		fConst6 = 1.0f - fConst5;
		fConst7 = 1.07f / fConst0;
		fConst8 = 1.13f / fConst0;
		fConst9 = 1.23f / fConst0;
		fConst10 = 0.93f / fConst0;
		fConst11 = 1.19f / fConst0;
		fConst12 = std::exp(-(6.2831855f * (std::max<float>(2e+01f, std::min<float>(fConst4, 7.2e+02f)) / fConst0)));
		fConst13 = 1.0f - fConst12;
		fConst14 = 0.89f / fConst0;
		fConst15 = 0.97f / fConst0;
		fConst16 = 0.48f * fConst0;
		fConst17 = 6.2831855f / fConst0;
		fConst18 = 22.727272f / fConst0;
		fConst19 = 0.00433f * fConst0;
		fConst20 = 0.00787f * fConst0;
		fConst21 = 0.01361f * fConst0;
		fConst22 = 0.02111f * fConst0;
		fConst23 = std::exp(-(6.2831855f * (std::max<float>(2e+01f, std::min<float>(fConst4, 5.5e+03f)) / fConst0)));
		fConst24 = 1.0f - fConst23;
		fConst25 = 0.044f * fConst0;
		fConst26 = std::exp(-(6.2831855f * (std::max<float>(2e+01f, std::min<float>(fConst4, 7.8e+03f)) / fConst0)));
		fConst27 = 4.0f * (1.0f - fConst26);
		iConst28 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0046458333f * fConst0 + 0.5f)))));
		iConst29 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.004145833f * fConst0 + 0.5f)))));
		iConst30 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0017291667f * fConst0 + 0.5f)))));
		iConst31 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0014791667f * fConst0 + 0.5f)))));
		fConst32 = 0.00491f * fConst0;
		fConst33 = 0.00863f * fConst0;
		fConst34 = 0.01487f * fConst0;
		fConst35 = 0.02269f * fConst0;
		iConst36 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0031041666f * fConst0 + 0.5f)))));
		iConst37 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0027291668f * fConst0 + 0.5f)))));
		iConst38 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.00077083334f * fConst0 + 0.5f)))));
		iConst39 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.00060416665f * fConst0 + 0.5f)))));
		iConst40 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0023541667f * fConst0 + 0.5f)))));
		iConst41 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0020208333f * fConst0 + 0.5f)))));
		iConst42 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.00039583334f * fConst0 + 0.5f)))));
		iConst43 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.00027083332f * fConst0 + 0.5f)))));
		iConst44 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0037708334f * fConst0 + 0.5f)))));
		iConst45 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0034791667f * fConst0 + 0.5f)))));
		iConst46 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0012291666f * fConst0 + 0.5f)))));
		iConst47 = std::min<int>(1024, std::max<int>(0, std::max<int>(1, std::min<int>(1022, static_cast<int>(0.0009791667f * fConst0 + 0.5f)))));
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(45.0f);
		fHslider1 = static_cast<FAUSTFLOAT>(0.4f);
		fHslider2 = static_cast<FAUSTFLOAT>(18.0f);
		fHslider3 = static_cast<FAUSTFLOAT>(1e+02f);
		fHslider4 = static_cast<FAUSTFLOAT>(7.5e+03f);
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
			fRec67[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec0[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fRec68[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fRec1[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fRec69[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fRec2[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fRec70[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fRec3[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fRec4[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec71[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fRec5[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec72[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec6[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fRec7[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fRec8[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			fRec9[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fRec10[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fRec11[l21] = 0.0f;
		}
		for (int l22 = 0; l22 < 2; l22 = faust_wrap_add(l22, 1)) {
			fRec73[l22] = 0.0f;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			fRec12[l23] = 0.0f;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fRec13[l24] = 0.0f;
		}
		for (int l25 = 0; l25 < 2; l25 = faust_wrap_add(l25, 1)) {
			fRec14[l25] = 0.0f;
		}
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			fRec74[l26] = 0.0f;
		}
		for (int l27 = 0; l27 < 2; l27 = faust_wrap_add(l27, 1)) {
			fRec15[l27] = 0.0f;
		}
		for (int l28 = 0; l28 < 2; l28 = faust_wrap_add(l28, 1)) {
			fRec16[l28] = 0.0f;
		}
		for (int l29 = 0; l29 < 2; l29 = faust_wrap_add(l29, 1)) {
			fRec17[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = faust_wrap_add(l30, 1)) {
			fRec18[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			fRec19[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = faust_wrap_add(l32, 1)) {
			fRec20[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = faust_wrap_add(l33, 1)) {
			fRec21[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = faust_wrap_add(l34, 1)) {
			fRec22[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = faust_wrap_add(l35, 1)) {
			fRec23[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = faust_wrap_add(l36, 1)) {
			fRec24[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = faust_wrap_add(l37, 1)) {
			fRec25[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = faust_wrap_add(l38, 1)) {
			fRec26[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = faust_wrap_add(l39, 1)) {
			fRec27[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = faust_wrap_add(l40, 1)) {
			fRec28[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = faust_wrap_add(l41, 1)) {
			fRec29[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = faust_wrap_add(l42, 1)) {
			fRec30[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = faust_wrap_add(l43, 1)) {
			fRec31[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = faust_wrap_add(l44, 1)) {
			fRec32[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = faust_wrap_add(l45, 1)) {
			fRec33[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = faust_wrap_add(l46, 1)) {
			fRec34[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = faust_wrap_add(l47, 1)) {
			fRec35[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = faust_wrap_add(l48, 1)) {
			fRec36[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = faust_wrap_add(l49, 1)) {
			fRec37[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = faust_wrap_add(l50, 1)) {
			fRec38[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = faust_wrap_add(l51, 1)) {
			fRec39[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = faust_wrap_add(l52, 1)) {
			fRec40[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = faust_wrap_add(l53, 1)) {
			fRec41[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = faust_wrap_add(l54, 1)) {
			fRec42[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = faust_wrap_add(l55, 1)) {
			fRec43[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = faust_wrap_add(l56, 1)) {
			fRec44[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = faust_wrap_add(l57, 1)) {
			fRec45[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = faust_wrap_add(l58, 1)) {
			fRec46[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = faust_wrap_add(l59, 1)) {
			fRec47[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = faust_wrap_add(l60, 1)) {
			fRec76[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = faust_wrap_add(l61, 1)) {
			fRec78[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = faust_wrap_add(l62, 1)) {
			fRec79[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = faust_wrap_add(l63, 1)) {
			fRec81[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2048; l64 = faust_wrap_add(l64, 1)) {
			fVec1[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = faust_wrap_add(l65, 1)) {
			fRec80[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 4096; l66 = faust_wrap_add(l66, 1)) {
			fVec2[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = faust_wrap_add(l67, 1)) {
			fRec82[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 8192; l68 = faust_wrap_add(l68, 1)) {
			fVec3[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = faust_wrap_add(l69, 1)) {
			fRec83[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 16384; l70 = faust_wrap_add(l70, 1)) {
			fVec4[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = faust_wrap_add(l71, 1)) {
			fRec84[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 16384; l72 = faust_wrap_add(l72, 1)) {
			fRec77[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = faust_wrap_add(l73, 1)) {
			fRec75[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 1024; l74 = faust_wrap_add(l74, 1)) {
			fVec5[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 1024; l75 = faust_wrap_add(l75, 1)) {
			fVec6[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 512; l76 = faust_wrap_add(l76, 1)) {
			fVec7[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 512; l77 = faust_wrap_add(l77, 1)) {
			fVec8[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2048; l78 = faust_wrap_add(l78, 1)) {
			fVec9[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = faust_wrap_add(l79, 1)) {
			fRec87[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 4096; l80 = faust_wrap_add(l80, 1)) {
			fVec10[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = faust_wrap_add(l81, 1)) {
			fRec88[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 8192; l82 = faust_wrap_add(l82, 1)) {
			fVec11[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = faust_wrap_add(l83, 1)) {
			fRec89[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 16384; l84 = faust_wrap_add(l84, 1)) {
			fVec12[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = faust_wrap_add(l85, 1)) {
			fRec90[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 16384; l86 = faust_wrap_add(l86, 1)) {
			fRec86[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = faust_wrap_add(l87, 1)) {
			fRec85[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 131072; l88 = faust_wrap_add(l88, 1)) {
			fRec48[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 1024; l89 = faust_wrap_add(l89, 1)) {
			fVec13[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 1024; l90 = faust_wrap_add(l90, 1)) {
			fVec14[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 256; l91 = faust_wrap_add(l91, 1)) {
			fVec15[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 128; l92 = faust_wrap_add(l92, 1)) {
			fVec16[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 131072; l93 = faust_wrap_add(l93, 1)) {
			fRec49[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 512; l94 = faust_wrap_add(l94, 1)) {
			fVec17[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 512; l95 = faust_wrap_add(l95, 1)) {
			fVec18[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 128; l96 = faust_wrap_add(l96, 1)) {
			fVec19[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 64; l97 = faust_wrap_add(l97, 1)) {
			fVec20[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 65536; l98 = faust_wrap_add(l98, 1)) {
			fRec50[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 65536; l99 = faust_wrap_add(l99, 1)) {
			fRec51[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 65536; l100 = faust_wrap_add(l100, 1)) {
			fRec52[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 65536; l101 = faust_wrap_add(l101, 1)) {
			fRec53[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 1024; l102 = faust_wrap_add(l102, 1)) {
			fVec21[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 1024; l103 = faust_wrap_add(l103, 1)) {
			fVec22[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 256; l104 = faust_wrap_add(l104, 1)) {
			fVec23[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 256; l105 = faust_wrap_add(l105, 1)) {
			fVec24[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 131072; l106 = faust_wrap_add(l106, 1)) {
			fRec54[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 131072; l107 = faust_wrap_add(l107, 1)) {
			fRec55[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 131072; l108 = faust_wrap_add(l108, 1)) {
			fRec56[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 131072; l109 = faust_wrap_add(l109, 1)) {
			fRec57[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 131072; l110 = faust_wrap_add(l110, 1)) {
			fRec58[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 131072; l111 = faust_wrap_add(l111, 1)) {
			fRec59[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 65536; l112 = faust_wrap_add(l112, 1)) {
			fRec60[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 65536; l113 = faust_wrap_add(l113, 1)) {
			fRec61[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 131072; l114 = faust_wrap_add(l114, 1)) {
			fRec62[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 131072; l115 = faust_wrap_add(l115, 1)) {
			fRec63[l115] = 0.0f;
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
	
	virtual CathedralTankDsp* clone() {
		return new CathedralTankDsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("cathedral_tank");
		ui_interface->addHorizontalSlider("character", &fHslider0, FAUSTFLOAT(45.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("damp_air", &fHslider4, FAUSTFLOAT(7.5e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.8e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("damp_hmid", &fHslider8, FAUSTFLOAT(0.85f), FAUSTFLOAT(0.3f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("damp_lmid", &fHslider10, FAUSTFLOAT(1.05f), FAUSTFLOAT(0.4f), FAUSTFLOAT(1.8f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("damp_sub", &fHslider11, FAUSTFLOAT(1.1f), FAUSTFLOAT(0.3f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("decay", &fHslider9, FAUSTFLOAT(2.2f), FAUSTFLOAT(0.15f), FAUSTFLOAT(25.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("diffusion", &fHslider7, FAUSTFLOAT(8e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("freeze", &fHslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("mod_depth", &fHslider2, FAUSTFLOAT(18.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("mod_rate", &fHslider1, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("overdub", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("size", &fHslider3, FAUSTFLOAT(1e+02f), FAUSTFLOAT(25.0f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(0.1f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = static_cast<float>(fHslider0);
		float fSlow1 = static_cast<float>(fHslider1) * (0.3f * std::max<float>(0.0f, std::min<float>(1.0f, 0.01f * fSlow0)) + 0.85f);
		float fSlow2 = std::max<float>(0.0f, std::min<float>(0.25f, fConst1 * fSlow1));
		float fSlow3 = fConst3 * fSlow0;
		float fSlow4 = static_cast<float>(fHslider2);
		float fSlow5 = fConst3 * fSlow4;
		float fSlow6 = std::max<float>(0.25f, std::min<float>(2.0f, 0.01f * static_cast<float>(fHslider3)));
		float fSlow7 = fConst3 * fSlow6;
		float fSlow8 = std::max<float>(0.0f, std::min<float>(0.25f, fConst7 * fSlow1));
		float fSlow9 = std::max<float>(0.0f, std::min<float>(0.25f, fConst8 * fSlow1));
		float fSlow10 = std::max<float>(0.0f, std::min<float>(0.25f, fConst9 * fSlow1));
		float fSlow11 = std::max<float>(0.0f, std::min<float>(0.25f, fConst10 * fSlow1));
		float fSlow12 = std::max<float>(0.0f, std::min<float>(0.25f, fConst11 * fSlow1));
		float fSlow13 = std::max<float>(0.0f, std::min<float>(0.25f, fConst14 * fSlow1));
		float fSlow14 = std::max<float>(0.0f, std::min<float>(0.25f, fConst15 * fSlow1));
		float fSlow15 = static_cast<float>(fHslider4);
		float fSlow16 = std::exp(-(fConst17 * std::max<float>(2e+01f, std::min<float>(fConst4, std::max<float>(9e+02f, std::min<float>(fConst16, 1.25f * fSlow15))))));
		float fSlow17 = 1.0f - fSlow16;
		float fSlow18 = static_cast<float>(fHslider5);
		float fSlow19 = fConst3 * fSlow18;
		float fSlow20 = static_cast<float>(fHslider6);
		float fSlow21 = fConst3 * fSlow20;
		float fSlow22 = std::max<float>(0.0f, std::min<float>(1.0f, 0.01f * static_cast<float>(fHslider7)));
		float fSlow23 = fConst3 * fSlow22;
		float fSlow24 = static_cast<float>(fHslider9);
		float fSlow25 = std::max<float>(0.04f, fSlow24 * static_cast<float>(fHslider8));
		float fSlow26 = fSlow6 * (2.5f * std::max<float>(0.0f, std::min<float>(1.0f, 5.952381e-05f * (1.8e+04f - fSlow15))) + 1.0f) / fSlow25;
		float fSlow27 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(1.0824453f * fSlow26))));
		float fSlow28 = fSlow6 / fSlow25;
		float fSlow29 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(1.0824453f * fSlow28))));
		float fSlow30 = fSlow6 / std::max<float>(0.04f, fSlow24 * static_cast<float>(fHslider10));
		float fSlow31 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(1.0824453f * fSlow30))));
		float fSlow32 = fSlow6 / std::max<float>(0.04f, fSlow24 * static_cast<float>(fHslider11));
		float fSlow33 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(1.0824453f * fSlow32))));
		float fSlow34 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.6265334f * fSlow26))));
		float fSlow35 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.6265334f * fSlow28))));
		float fSlow36 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.6265334f * fSlow30))));
		float fSlow37 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.6265334f * fSlow32))));
		float fSlow38 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.8379107f * fSlow26))));
		float fSlow39 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.8379107f * fSlow28))));
		float fSlow40 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.8379107f * fSlow30))));
		float fSlow41 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.8379107f * fSlow32))));
		float fSlow42 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4427871f * fSlow26))));
		float fSlow43 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4427871f * fSlow28))));
		float fSlow44 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4427871f * fSlow30))));
		float fSlow45 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.4427871f * fSlow32))));
		float fSlow46 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.953961f * fSlow26))));
		float fSlow47 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.953961f * fSlow28))));
		float fSlow48 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.953961f * fSlow30))));
		float fSlow49 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.953961f * fSlow32))));
		float fSlow50 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.53396946f * fSlow26))));
		float fSlow51 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.53396946f * fSlow28))));
		float fSlow52 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.53396946f * fSlow30))));
		float fSlow53 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.53396946f * fSlow32))));
		float fSlow54 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.7246235f * fSlow26))));
		float fSlow55 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.7246235f * fSlow28))));
		float fSlow56 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.7246235f * fSlow30))));
		float fSlow57 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.7246235f * fSlow32))));
		float fSlow58 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.3612756f * fSlow26))));
		float fSlow59 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.3612756f * fSlow28))));
		float fSlow60 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.3612756f * fSlow30))));
		float fSlow61 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.3612756f * fSlow32))));
		float fSlow62 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(1.0161308f * fSlow26))));
		float fSlow63 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(1.0161308f * fSlow28))));
		float fSlow64 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(1.0161308f * fSlow30))));
		float fSlow65 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(1.0161308f * fSlow32))));
		float fSlow66 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.5795607f * fSlow26))));
		float fSlow67 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.5795607f * fSlow28))));
		float fSlow68 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.5795607f * fSlow30))));
		float fSlow69 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.5795607f * fSlow32))));
		float fSlow70 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.7798856f * fSlow26))));
		float fSlow71 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.7798856f * fSlow28))));
		float fSlow72 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.7798856f * fSlow30))));
		float fSlow73 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.7798856f * fSlow32))));
		float fSlow74 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.40548524f * fSlow26))));
		float fSlow75 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.40548524f * fSlow28))));
		float fSlow76 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.40548524f * fSlow30))));
		float fSlow77 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.40548524f * fSlow32))));
		float fSlow78 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.89593583f * fSlow26))));
		float fSlow79 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.89593583f * fSlow28))));
		float fSlow80 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.89593583f * fSlow30))));
		float fSlow81 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.89593583f * fSlow32))));
		float fSlow82 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.48975986f * fSlow26))));
		float fSlow83 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.48975986f * fSlow28))));
		float fSlow84 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.48975986f * fSlow30))));
		float fSlow85 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.48975986f * fSlow32))));
		float fSlow86 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.6748877f * fSlow26))));
		float fSlow87 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.6748877f * fSlow28))));
		float fSlow88 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.6748877f * fSlow30))));
		float fSlow89 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.6748877f * fSlow32))));
		float fSlow90 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.32535526f * fSlow26))));
		float fSlow91 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.32535526f * fSlow28))));
		float fSlow92 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.32535526f * fSlow30))));
		float fSlow93 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.32535526f * fSlow32))));
		float fSlow94 = std::max<float>(0.0f, std::min<float>(1.0f, 0.45f * fSlow22 + 0.55f));
		float fSlow95 = 0.7382743f * fSlow94;
		float fSlow96 = std::cos(fSlow95);
		float fSlow97 = std::sin(fSlow95);
		float fSlow98 = 0.9503318f * fSlow94;
		float fSlow99 = std::cos(fSlow98);
		float fSlow100 = 1.0288715f * fSlow94;
		float fSlow101 = std::cos(fSlow100);
		float fSlow102 = std::sin(fSlow100);
		float fSlow103 = std::sin(fSlow98);
		float fSlow104 = 0.856084f * fSlow94;
		float fSlow105 = std::cos(fSlow104);
		float fSlow106 = std::sin(fSlow104);
		float fSlow107 = 0.52621675f * fSlow94;
		float fSlow108 = std::sin(fSlow107);
		float fSlow109 = 0.92676985f * fSlow94;
		float fSlow110 = std::cos(fSlow109);
		float fSlow111 = std::sin(fSlow109);
		float fSlow112 = std::cos(fSlow107);
		float fSlow113 = 0.50265485f * fSlow94;
		float fSlow114 = std::cos(fSlow113);
		float fSlow115 = std::sin(fSlow113);
		float fSlow116 = 0.5576327f * fSlow94;
		float fSlow117 = std::sin(fSlow116);
		float fSlow118 = 0.57334065f * fSlow94;
		float fSlow119 = std::cos(fSlow118);
		float fSlow120 = std::sin(fSlow118);
		float fSlow121 = std::cos(fSlow116);
		float fSlow122 = 0.99745566f * fSlow94;
		float fSlow123 = std::sin(fSlow122);
		float fSlow124 = std::cos(fSlow122);
		float fSlow125 = 1.1152654f * fSlow94;
		float fSlow126 = std::sin(fSlow125);
		float fSlow127 = std::cos(fSlow125);
		float fSlow128 = 1.0681415f * fSlow94;
		float fSlow129 = std::sin(fSlow128);
		float fSlow130 = 0.6754424f * fSlow94;
		float fSlow131 = std::sin(fSlow130);
		float fSlow132 = std::cos(fSlow130);
		float fSlow133 = std::cos(fSlow128);
		float fSlow134 = 0.7696902f * fSlow94;
		float fSlow135 = std::cos(fSlow134);
		float fSlow136 = std::sin(fSlow134);
		float fSlow137 = 0.6518805f * fSlow94;
		float fSlow138 = std::cos(fSlow137);
		float fSlow139 = std::sin(fSlow137);
		float fSlow140 = 0.8953539f * fSlow94;
		float fSlow141 = std::sin(fSlow140);
		float fSlow142 = std::cos(fSlow140);
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			iVec0[0] = 1;
			fRec64[0] = fSlow2 - static_cast<float>((fSlow2 + fRec64[1]) >= 1.0f) + fRec64[1];
			float fTemp0 = 1.0f - 4.0f * std::fabs(-0.5f - static_cast<float>(fRec64[0] >= 1.0f) + fRec64[0]);
			int iTemp1 = faust_wrap_sub(1, iVec0[1]);
			fRec65[0] = ((iTemp1) ? fSlow0 : fSlow3 + fConst2 * fRec65[1]);
			float fTemp2 = std::max<float>(0.0f, std::min<float>(1.0f, 0.01f * fRec65[0]));
			fRec66[0] = ((iTemp1) ? fSlow4 : fSlow5 + fConst2 * fRec66[1]);
			float fTemp3 = std::max<float>(0.0f, std::min<float>(1.0f, 0.01f * fRec66[0])) * (1.0f + 0.75f * fTemp2);
			float fTemp4 = 0.00135f * fTemp3 * fTemp0 * (1.5f - 0.5f * CathedralTankDsp_faustpower2_f(fTemp0));
			fRec67[0] = ((iTemp1) ? fSlow6 : fSlow7 + fConst2 * fRec67[1]);
			float fTemp5 = std::max<float>(1.0f, std::min<float>(65534.0f, fConst0 * (0.0977f * fRec67[0] - fTemp4)));
			int iTemp6 = static_cast<int>(fTemp5);
			float fTemp7 = static_cast<float>(iTemp6);
			float fTemp8 = fRec54[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, iTemp6))))) & 131071] * (1.0f - fTemp5 + fTemp7) + (fTemp5 - fTemp7) * fRec54[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, faust_wrap_add(1, iTemp6)))))) & 131071];
			fRec0[0] = fConst5 * fRec0[1] + fConst6 * fTemp8;
			fRec68[0] = fSlow8 - static_cast<float>((fSlow8 + fRec68[1]) >= 1.0f) + fRec68[1];
			float fTemp9 = 1.0f - 4.0f * std::fabs(-0.375f - static_cast<float>((0.125f + fRec68[0]) >= 1.0f) + fRec68[0]);
			float fTemp10 = 0.00135f * fTemp3 * fTemp9 * (1.5f - 0.5f * CathedralTankDsp_faustpower2_f(fTemp9));
			float fTemp11 = std::max<float>(1.0f, std::min<float>(65534.0f, fConst0 * (0.1049f * fRec67[0] - fTemp10)));
			int iTemp12 = static_cast<int>(fTemp11);
			float fTemp13 = static_cast<float>(iTemp12);
			float fTemp14 = fRec55[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, iTemp12))))) & 131071] * (1.0f - fTemp11 + fTemp13) + (fTemp11 - fTemp13) * fRec55[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, faust_wrap_add(1, iTemp12)))))) & 131071];
			fRec1[0] = fConst5 * fRec1[1] + fConst6 * fTemp14;
			fRec69[0] = fSlow9 - static_cast<float>((fSlow9 + fRec69[1]) >= 1.0f) + fRec69[1];
			float fTemp15 = 1.0f - 4.0f * std::fabs(-0.125f - static_cast<float>((0.375f + fRec69[0]) >= 1.0f) + fRec69[0]);
			float fTemp16 = 0.00135f * fTemp3 * fTemp15 * (1.5f - 0.5f * CathedralTankDsp_faustpower2_f(fTemp15));
			float fTemp17 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (0.0641f * fRec67[0] + fTemp16)));
			int iTemp18 = static_cast<int>(fTemp17);
			float fTemp19 = static_cast<float>(iTemp18);
			float fTemp20 = fRec51[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, iTemp18))))) & 65535] * (1.0f - fTemp17 + fTemp19) + (fTemp17 - fTemp19) * fRec51[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp18)))))) & 65535];
			fRec2[0] = fConst5 * fRec2[1] + fConst6 * fTemp20;
			fRec70[0] = fSlow10 - static_cast<float>((fSlow10 + fRec70[1]) >= 1.0f) + fRec70[1];
			float fTemp21 = 1.0f - 4.0f * std::fabs(0.375f - static_cast<float>((0.875f + fRec70[0]) >= 1.0f) + fRec70[0]);
			float fTemp22 = 0.00135f * fTemp3 * fTemp21 * (1.5f - 0.5f * CathedralTankDsp_faustpower2_f(fTemp21));
			float fTemp23 = std::max<float>(1.0f, std::min<float>(65534.0f, fConst0 * (0.1567f * fRec67[0] - fTemp22)));
			int iTemp24 = static_cast<int>(fTemp23);
			float fTemp25 = static_cast<float>(iTemp24);
			float fTemp26 = fRec48[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, iTemp24))))) & 131071] * (1.0f - fTemp23 + fTemp25) + (fTemp23 - fTemp25) * fRec48[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, faust_wrap_add(1, iTemp24)))))) & 131071];
			fRec3[0] = fConst5 * fRec3[1] + fConst6 * fTemp26;
			float fTemp27 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (fTemp10 + 0.0523f * fRec67[0])));
			int iTemp28 = static_cast<int>(fTemp27);
			float fTemp29 = static_cast<float>(iTemp28);
			float fTemp30 = fRec53[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, iTemp28))))) & 65535] * (1.0f - fTemp27 + fTemp29) + (fTemp27 - fTemp29) * fRec53[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp28)))))) & 65535];
			fRec4[0] = fConst5 * fRec4[1] + fConst6 * fTemp30;
			fRec71[0] = fSlow11 - static_cast<float>((fSlow11 + fRec71[1]) >= 1.0f) + fRec71[1];
			float fTemp31 = 1.0f - 4.0f * std::fabs(-0.25f - static_cast<float>((0.25f + fRec71[0]) >= 1.0f) + fRec71[0]);
			float fTemp32 = 0.00135f * fTemp3 * fTemp31 * (1.5f - 0.5f * CathedralTankDsp_faustpower2_f(fTemp31));
			float fTemp33 = std::max<float>(1.0f, std::min<float>(65534.0f, fConst0 * (0.1129f * fRec67[0] - fTemp32)));
			int iTemp34 = static_cast<int>(fTemp33);
			float fTemp35 = static_cast<float>(iTemp34);
			float fTemp36 = fRec62[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, iTemp34))))) & 131071] * (1.0f - fTemp33 + fTemp35) + (fTemp33 - fTemp35) * fRec62[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, faust_wrap_add(1, iTemp34)))))) & 131071];
			fRec5[0] = fConst5 * fRec5[1] + fConst6 * fTemp36;
			fRec72[0] = fSlow12 - static_cast<float>((fSlow12 + fRec72[1]) >= 1.0f) + fRec72[1];
			float fTemp37 = 1.0f - 4.0f * std::fabs(0.125f - static_cast<float>((0.625f + fRec72[0]) >= 1.0f) + fRec72[0]);
			float fTemp38 = 0.00135f * fTemp3 * fTemp37 * (1.5f - 0.5f * CathedralTankDsp_faustpower2_f(fTemp37));
			float fTemp39 = std::max<float>(1.0f, std::min<float>(65534.0f, fConst0 * (0.1381f * fRec67[0] - fTemp38)));
			int iTemp40 = static_cast<int>(fTemp39);
			float fTemp41 = static_cast<float>(iTemp40);
			float fTemp42 = fRec56[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, iTemp40))))) & 131071] * (1.0f - fTemp39 + fTemp41) + (fTemp39 - fTemp41) * fRec56[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, faust_wrap_add(1, iTemp40)))))) & 131071];
			fRec6[0] = fConst5 * fRec6[1] + fConst6 * fTemp42;
			fRec7[0] = fConst12 * fRec7[1] + fConst13 * (fTemp14 - fRec1[0]);
			float fTemp43 = std::max<float>(1.0f, std::min<float>(65534.0f, fConst0 * (fTemp22 + 0.0907f * fRec67[0])));
			int iTemp44 = static_cast<int>(fTemp43);
			float fTemp45 = static_cast<float>(iTemp44);
			float fTemp46 = fRec63[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, iTemp44))))) & 131071] * (1.0f - fTemp43 + fTemp45) + (fTemp43 - fTemp45) * fRec63[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, faust_wrap_add(1, iTemp44)))))) & 131071];
			fRec8[0] = fConst5 * fRec8[1] + fConst6 * fTemp46;
			fRec9[0] = fConst12 * fRec9[1] + fConst13 * (fTemp30 - fRec4[0]);
			float fTemp47 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (fTemp38 + 0.0773f * fRec67[0])));
			int iTemp48 = static_cast<int>(fTemp47);
			float fTemp49 = static_cast<float>(iTemp48);
			float fTemp50 = fRec61[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, iTemp48))))) & 65535] * (1.0f - fTemp47 + fTemp49) + (fTemp47 - fTemp49) * fRec61[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp48)))))) & 65535];
			fRec10[0] = fConst5 * fRec10[1] + fConst6 * fTemp50;
			fRec11[0] = fConst12 * fRec11[1] + fConst13 * (fTemp8 - fRec0[0]);
			fRec73[0] = fSlow13 - static_cast<float>((fSlow13 + fRec73[1]) >= 1.0f) + fRec73[1];
			float fTemp51 = 1.0f - 4.0f * std::fabs(fRec73[0] - static_cast<float>((0.5f + fRec73[0]) >= 1.0f));
			float fTemp52 = 0.00135f * fTemp3 * fTemp51 * (1.5f - 0.5f * CathedralTankDsp_faustpower2_f(fTemp51));
			float fTemp53 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (0.0709f * fRec67[0] + fTemp52)));
			int iTemp54 = static_cast<int>(fTemp53);
			float fTemp55 = static_cast<float>(iTemp54);
			float fTemp56 = fRec60[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, iTemp54))))) & 65535] * (1.0f - fTemp53 + fTemp55) + (fTemp53 - fTemp55) * fRec60[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp54)))))) & 65535];
			fRec12[0] = fConst5 * fRec12[1] + fConst6 * fTemp56;
			float fTemp57 = std::max<float>(1.0f, std::min<float>(65534.0f, fConst0 * (0.1297f * fRec67[0] - fTemp52)));
			int iTemp58 = static_cast<int>(fTemp57);
			float fTemp59 = static_cast<float>(iTemp58);
			float fTemp60 = fRec58[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, iTemp58))))) & 131071] * (1.0f - fTemp57 + fTemp59) + (fTemp57 - fTemp59) * fRec58[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, faust_wrap_add(1, iTemp58)))))) & 131071];
			fRec13[0] = fConst5 * fRec13[1] + fConst6 * fTemp60;
			fRec14[0] = fConst12 * fRec14[1] + fConst13 * (fTemp56 - fRec12[0]);
			fRec74[0] = fSlow14 - static_cast<float>((fSlow14 + fRec74[1]) >= 1.0f) + fRec74[1];
			float fTemp61 = 1.0f - 4.0f * std::fabs(0.25f - static_cast<float>((0.75f + fRec74[0]) >= 1.0f) + fRec74[0]);
			float fTemp62 = 0.00135f * fTemp3 * fTemp61 * (1.5f - 0.5f * CathedralTankDsp_faustpower2_f(fTemp61));
			float fTemp63 = std::max<float>(1.0f, std::min<float>(65534.0f, fConst0 * (0.0839f * fRec67[0] + fTemp62)));
			int iTemp64 = static_cast<int>(fTemp63);
			float fTemp65 = static_cast<float>(iTemp64);
			float fTemp66 = fRec49[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, iTemp64))))) & 131071] * (1.0f - fTemp63 + fTemp65) + (fTemp63 - fTemp65) * fRec49[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, faust_wrap_add(1, iTemp64)))))) & 131071];
			fRec15[0] = fConst5 * fRec15[1] + fConst6 * fTemp66;
			float fTemp67 = std::max<float>(1.0f, std::min<float>(65534.0f, fConst0 * (0.1471f * fRec67[0] - fTemp62)));
			int iTemp68 = static_cast<int>(fTemp67);
			float fTemp69 = static_cast<float>(iTemp68);
			float fTemp70 = fRec57[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, iTemp68))))) & 131071] * (1.0f - fTemp67 + fTemp69) + (fTemp67 - fTemp69) * fRec57[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, faust_wrap_add(1, iTemp68)))))) & 131071];
			fRec16[0] = fConst5 * fRec16[1] + fConst6 * fTemp70;
			float fTemp71 = std::max<float>(1.0f, std::min<float>(65534.0f, fConst0 * (0.1213f * fRec67[0] - fTemp16)));
			int iTemp72 = static_cast<int>(fTemp71);
			float fTemp73 = static_cast<float>(iTemp72);
			float fTemp74 = fRec59[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, iTemp72))))) & 131071] * (1.0f - fTemp71 + fTemp73) + (fTemp71 - fTemp73) * fRec59[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(65535, std::max<int>(0, faust_wrap_add(1, iTemp72)))))) & 131071];
			fRec17[0] = fConst5 * fRec17[1] + fConst6 * fTemp74;
			fRec18[0] = fConst12 * fRec18[1] + fConst13 * (fTemp36 - fRec5[0]);
			float fTemp75 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (fTemp4 + 0.0471f * fRec67[0])));
			int iTemp76 = static_cast<int>(fTemp75);
			float fTemp77 = static_cast<float>(iTemp76);
			float fTemp78 = fRec52[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, iTemp76))))) & 65535] * (1.0f - fTemp75 + fTemp77) + (fTemp75 - fTemp77) * fRec52[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp76)))))) & 65535];
			fRec19[0] = fConst5 * fRec19[1] + fConst6 * fTemp78;
			float fTemp79 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * (fTemp32 + 0.0587f * fRec67[0])));
			int iTemp80 = static_cast<int>(fTemp79);
			float fTemp81 = static_cast<float>(iTemp80);
			float fTemp82 = fRec50[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, iTemp80))))) & 65535] * (1.0f - fTemp79 + fTemp81) + (fTemp79 - fTemp81) * fRec50[(faust_wrap_sub(IOTA0, faust_wrap_add(1, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp80)))))) & 65535];
			fRec20[0] = fConst5 * fRec20[1] + fConst6 * fTemp82;
			fRec21[0] = fConst12 * fRec21[1] + fConst13 * (fTemp46 - fRec8[0]);
			float fTemp83 = fRec1[0] + fRec7[0];
			fRec22[0] = fSlow16 * fRec22[1] + fSlow17 * (fTemp14 - fTemp83);
			float fTemp84 = fRec5[0] + fRec18[0];
			fRec23[0] = fSlow16 * fRec23[1] + fSlow17 * (fTemp36 - fTemp84);
			fRec24[0] = fConst12 * fRec24[1] + fConst13 * (fTemp42 - fRec6[0]);
			float fTemp85 = fRec0[0] + fRec11[0];
			fRec25[0] = fSlow16 * fRec25[1] + fSlow17 * (fTemp8 - fTemp85);
			fRec26[0] = fConst12 * fRec26[1] + fConst13 * (fTemp66 - fRec15[0]);
			fRec27[0] = fConst12 * fRec27[1] + fConst13 * (fTemp20 - fRec2[0]);
			fRec28[0] = fConst12 * fRec28[1] + fConst13 * (fTemp78 - fRec19[0]);
			fRec29[0] = fConst12 * fRec29[1] + fConst13 * (fTemp70 - fRec16[0]);
			fRec30[0] = fConst12 * fRec30[1] + fConst13 * (fTemp60 - fRec13[0]);
			float fTemp86 = fRec19[0] + fRec28[0];
			fRec31[0] = fSlow16 * fRec31[1] + fSlow17 * (fTemp78 - fTemp86);
			fRec32[0] = fConst12 * fRec32[1] + fConst13 * (fTemp82 - fRec20[0]);
			fRec33[0] = fConst12 * fRec33[1] + fConst13 * (fTemp26 - fRec3[0]);
			float fTemp87 = fRec12[0] + fRec14[0];
			fRec34[0] = fSlow16 * fRec34[1] + fSlow17 * (fTemp56 - fTemp87);
			float fTemp88 = fRec13[0] + fRec30[0];
			fRec35[0] = fSlow16 * fRec35[1] + fSlow17 * (fTemp60 - fTemp88);
			float fTemp89 = fRec4[0] + fRec9[0];
			fRec36[0] = fSlow16 * fRec36[1] + fSlow17 * (fTemp30 - fTemp89);
			fRec37[0] = fConst12 * fRec37[1] + fConst13 * (fTemp50 - fRec10[0]);
			float fTemp90 = fRec8[0] + fRec21[0];
			fRec38[0] = fSlow16 * fRec38[1] + fSlow17 * (fTemp46 - fTemp90);
			fRec39[0] = fConst12 * fRec39[1] + fConst13 * (fTemp74 - fRec17[0]);
			float fTemp91 = fRec16[0] + fRec29[0];
			fRec40[0] = fSlow16 * fRec40[1] + fSlow17 * (fTemp70 - fTemp91);
			float fTemp92 = fRec6[0] + fRec24[0];
			fRec41[0] = fSlow16 * fRec41[1] + fSlow17 * (fTemp42 - fTemp92);
			float fTemp93 = fRec2[0] + fRec27[0];
			fRec42[0] = fSlow16 * fRec42[1] + fSlow17 * (fTemp20 - fTemp93);
			float fTemp94 = fRec17[0] + fRec39[0];
			fRec43[0] = fSlow16 * fRec43[1] + fSlow17 * (fTemp74 - fTemp94);
			float fTemp95 = fRec15[0] + fRec26[0];
			fRec44[0] = fSlow16 * fRec44[1] + fSlow17 * (fTemp66 - fTemp95);
			float fTemp96 = fRec20[0] + fRec32[0];
			fRec45[0] = fSlow16 * fRec45[1] + fSlow17 * (fTemp82 - fTemp96);
			float fTemp97 = fRec3[0] + fRec33[0];
			fRec46[0] = fSlow16 * fRec46[1] + fSlow17 * (fTemp26 - fTemp97);
			float fTemp98 = fRec10[0] + fRec37[0];
			fRec47[0] = fSlow16 * fRec47[1] + fSlow17 * (fTemp50 - fTemp98);
			fRec76[0] = fConst18 - static_cast<float>((fConst18 + fRec76[1]) >= 1.0f) + fRec76[1];
			float fTemp99 = static_cast<float>((0.5f + fRec76[0]) >= 1.0f);
			float fTemp100 = 0.5f - fRec76[0] + fTemp99;
			float fTemp101 = (0.5f - fTemp99 + fRec76[0]) * fTemp100;
			float fTemp102 = 0.775f + 0.9f * fTemp101;
			fRec78[0] = ((iTemp1) ? fSlow18 : fSlow19 + fConst2 * fRec78[1]);
			float fTemp103 = std::max<float>(0.0f, std::min<float>(1.0f, fRec78[0]));
			fRec79[0] = ((iTemp1) ? fSlow20 : fSlow21 + fConst2 * fRec79[1]);
			float fTemp104 = std::max<float>(0.0f, std::min<float>(1.0f, fRec79[0]));
			float fTemp105 = std::max<float>(0.0f, std::min<float>(1.0f, 1.0f + fTemp104 * (-1.0f + 0.35f * fTemp103)));
			fRec81[0] = ((iTemp1) ? fSlow22 : fSlow23 + fConst2 * fRec81[1]);
			float fTemp106 = 0.3f + 0.44f * fRec81[0];
			float fTemp107 = fTemp106 * fRec80[1] + static_cast<float>(input0[i0]) * fTemp105;
			fVec1[IOTA0 & 2047] = fTemp107;
			float fTemp108 = std::max<float>(1.0f, std::min<float>(2046.0f, -1.0f + fConst19 * fRec67[0]));
			int iTemp109 = static_cast<int>(fTemp108);
			float fTemp110 = static_cast<float>(iTemp109);
			fRec80[0] = fVec1[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, iTemp109)))) & 2047] * (1.0f - fTemp108 + fTemp110) + (fTemp108 - fTemp110) * fVec1[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, faust_wrap_add(1, iTemp109))))) & 2047];
			float fTemp111 = fRec80[1] + fTemp106 * (0.94f * fRec82[1] - fTemp107);
			fVec2[IOTA0 & 4095] = fTemp111;
			float fTemp112 = std::max<float>(1.0f, std::min<float>(4094.0f, -1.0f + fConst20 * fRec67[0]));
			int iTemp113 = static_cast<int>(fTemp112);
			float fTemp114 = static_cast<float>(iTemp113);
			fRec82[0] = fVec2[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, iTemp113)))) & 4095] * (1.0f - fTemp112 + fTemp114) + (fTemp112 - fTemp114) * fVec2[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, faust_wrap_add(1, iTemp113))))) & 4095];
			float fTemp115 = fRec82[1] + fTemp106 * (0.88f * fRec83[1] - 0.94f * fTemp111);
			fVec3[IOTA0 & 8191] = fTemp115;
			float fTemp116 = std::max<float>(1.0f, std::min<float>(8.19e+03f, -1.0f + fConst21 * fRec67[0]));
			int iTemp117 = static_cast<int>(fTemp116);
			float fTemp118 = static_cast<float>(iTemp117);
			fRec83[0] = fVec3[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, iTemp117)))) & 8191] * (1.0f - fTemp116 + fTemp118) + (fTemp116 - fTemp118) * fVec3[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, faust_wrap_add(1, iTemp117))))) & 8191];
			float fTemp119 = fRec83[1] + fTemp106 * (0.82f * fRec84[1] - 0.88f * fTemp115);
			fVec4[IOTA0 & 16383] = fTemp119;
			float fTemp120 = std::max<float>(1.0f, std::min<float>(16382.0f, -1.0f + fConst22 * fRec67[0]));
			int iTemp121 = static_cast<int>(fTemp120);
			float fTemp122 = static_cast<float>(iTemp121);
			fRec84[0] = fVec4[(faust_wrap_sub(IOTA0, std::min<int>(16383, std::max<int>(0, iTemp121)))) & 16383] * (1.0f - fTemp120 + fTemp122) + (fTemp120 - fTemp122) * fVec4[(faust_wrap_sub(IOTA0, std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp121))))) & 16383];
			float fTemp123 = 0.82f * fTemp106 * fTemp119;
			fRec77[IOTA0 & 16383] = fConst23 * fRec77[(faust_wrap_sub(IOTA0, 1)) & 16383] + fConst24 * (fRec84[1] - fTemp123);
			float fTemp124 = std::max<float>(1.0f, std::min<float>(16382.0f, 2.0f + fConst25 * fTemp100));
			int iTemp125 = static_cast<int>(fTemp124);
			int iTemp126 = std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp125)));
			float fTemp127 = static_cast<float>(iTemp125);
			float fTemp128 = fTemp124 - fTemp127;
			float fTemp129 = 1.0f - fTemp124 + fTemp127;
			int iTemp130 = std::min<int>(16383, std::max<int>(0, iTemp125));
			float fTemp131 = 1.0f - fRec76[0];
			float fTemp132 = fRec76[0] * fTemp131;
			float fTemp133 = 0.775f + 0.9f * fTemp132;
			float fTemp134 = std::max<float>(1.0f, std::min<float>(16382.0f, 2.0f + fConst25 * fTemp131));
			int iTemp135 = static_cast<int>(fTemp134);
			int iTemp136 = std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp135)));
			float fTemp137 = static_cast<float>(iTemp135);
			float fTemp138 = fTemp134 - fTemp137;
			float fTemp139 = 1.0f - fTemp134 + fTemp137;
			int iTemp140 = std::min<int>(16383, std::max<int>(0, iTemp135));
			fRec75[0] = fConst26 * fRec75[1] + fConst27 * (fTemp132 * (fRec77[(faust_wrap_sub(IOTA0, iTemp140)) & 16383] * fTemp139 + fTemp138 * fRec77[(faust_wrap_sub(IOTA0, iTemp136)) & 16383]) * fTemp133 + fTemp101 * (fRec77[(faust_wrap_sub(IOTA0, iTemp130)) & 16383] * fTemp129 + fTemp128 * fRec77[(faust_wrap_sub(IOTA0, iTemp126)) & 16383]) * fTemp102);
			float fTemp141 = std::max<float>(0.0f, 1.4285715f * (-0.3f + fTemp2));
			float fTemp142 = fRec84[1] + 0.16f * fTemp141 * fRec75[0];
			float fTemp143 = fTemp123 - fTemp142;
			float fTemp144 = fSlow33 * fRec3[0] + fSlow31 * fRec33[0] + fSlow29 * fRec46[0] + fSlow27 * (fTemp26 - (fTemp97 + fRec46[0]));
			float fTemp145 = fSlow37 * fRec8[0] + fSlow36 * fRec21[0] + fSlow35 * fRec38[0] + fSlow34 * (fTemp46 - (fTemp90 + fRec38[0]));
			float fTemp146 = fTemp145 - fTemp144;
			float fTemp147 = fSlow41 * fRec17[0] + fSlow40 * fRec39[0] + fSlow39 * fRec43[0] + fSlow38 * (fTemp74 - (fTemp94 + fRec43[0]));
			float fTemp148 = fSlow45 * fRec2[0] + fSlow44 * fRec27[0] + fSlow43 * fRec42[0] + fSlow42 * (fTemp20 - (fTemp93 + fRec42[0]));
			float fTemp149 = fTemp148 - fTemp147;
			float fTemp150 = fTemp149 - fTemp146;
			float fTemp151 = fSlow49 * fRec6[0] + fSlow48 * fRec24[0] + fSlow47 * fRec41[0] + fSlow46 * (fTemp42 - (fTemp92 + fRec41[0]));
			float fTemp152 = fSlow53 * fRec10[0] + fSlow52 * fRec37[0] + fSlow51 * fRec47[0] + fSlow50 * (fTemp50 - (fTemp98 + fRec47[0]));
			float fTemp153 = fTemp152 - fTemp151;
			float fTemp154 = fSlow57 * fRec1[0] + fSlow56 * fRec7[0] + fSlow55 * fRec22[0] + fSlow54 * (fTemp14 - (fTemp83 + fRec22[0]));
			float fTemp155 = fSlow61 * fRec4[0] + fSlow60 * fRec9[0] + fSlow59 * fRec36[0] + fSlow58 * (fTemp30 - (fTemp89 + fRec36[0]));
			float fTemp156 = fTemp155 - fTemp154;
			float fTemp157 = fTemp156 - fTemp153;
			float fTemp158 = fTemp157 - fTemp150;
			float fTemp159 = fSlow65 * fRec16[0] + fSlow64 * fRec29[0] + fSlow63 * fRec40[0] + fSlow62 * (fTemp70 - (fTemp91 + fRec40[0]));
			float fTemp160 = fSlow69 * fRec15[0] + fSlow68 * fRec26[0] + fSlow67 * fRec44[0] + fSlow66 * (fTemp66 - (fTemp95 + fRec44[0]));
			float fTemp161 = fTemp160 - fTemp159;
			float fTemp162 = fSlow73 * fRec5[0] + fSlow72 * fRec18[0] + fSlow71 * fRec23[0] + fSlow70 * (fTemp36 - (fTemp84 + fRec23[0]));
			float fTemp163 = fSlow77 * fRec20[0] + fSlow76 * fRec32[0] + fSlow75 * fRec45[0] + fSlow74 * (fTemp82 - (fTemp96 + fRec45[0]));
			float fTemp164 = fTemp163 - fTemp162;
			float fTemp165 = fTemp164 - fTemp161;
			float fTemp166 = fSlow81 * fRec13[0] + fSlow80 * fRec30[0] + fSlow79 * fRec35[0] + fSlow78 * (fTemp60 - (fTemp88 + fRec35[0]));
			float fTemp167 = fSlow85 * fRec12[0] + fSlow84 * fRec14[0] + fSlow83 * fRec34[0] + fSlow82 * (fTemp56 - (fTemp87 + fRec34[0]));
			float fTemp168 = fTemp167 - fTemp166;
			float fTemp169 = fSlow89 * fRec0[0] + fSlow88 * fRec11[0] + fSlow87 * fRec25[0] + fSlow86 * (fTemp8 - (fTemp85 + fRec25[0]));
			float fTemp170 = fSlow93 * fRec19[0] + fSlow92 * fRec28[0] + fSlow91 * fRec31[0] + fSlow90 * (fTemp78 - (fTemp86 + fRec31[0]));
			float fTemp171 = fTemp170 - fTemp169;
			float fTemp172 = fTemp171 - fTemp168;
			float fTemp173 = fTemp172 - fTemp165;
			float fTemp174 = fTemp104 * (1.0f - 0.025f * fTemp103);
			float fTemp175 = 1.0f - fTemp174;
			float fTemp176 = fTemp46 - fTemp26;
			float fTemp177 = fTemp20 - fTemp74;
			float fTemp178 = fTemp177 - fTemp176;
			float fTemp179 = fTemp50 - fTemp42;
			float fTemp180 = fTemp30 - fTemp14;
			float fTemp181 = fTemp180 - fTemp179;
			float fTemp182 = fTemp181 - fTemp178;
			float fTemp183 = fTemp66 - fTemp70;
			float fTemp184 = fTemp82 - fTemp36;
			float fTemp185 = fTemp184 - fTemp183;
			float fTemp186 = fTemp56 - fTemp60;
			float fTemp187 = fTemp78 - fTemp8;
			float fTemp188 = fTemp187 - fTemp186;
			float fTemp189 = fTemp188 - fTemp185;
			fVec5[IOTA0 & 1023] = fTemp174 * (fTemp189 - fTemp182) + fTemp175 * (fTemp173 - fTemp158);
			float fTemp190 = fVec5[(faust_wrap_sub(IOTA0, iConst28)) & 1023];
			fVec6[IOTA0 & 1023] = fTemp174 * (fTemp189 + fTemp182) + fTemp175 * (fTemp173 + fTemp158);
			float fTemp191 = fVec6[(faust_wrap_sub(IOTA0, iConst29)) & 1023];
			float fTemp192 = fSlow97 * fTemp191 + fSlow96 * fTemp190;
			float fTemp193 = fTemp145 + fTemp144;
			float fTemp194 = fTemp148 + fTemp147;
			float fTemp195 = fTemp194 - fTemp193;
			float fTemp196 = fTemp152 + fTemp151;
			float fTemp197 = fTemp155 + fTemp154;
			float fTemp198 = fTemp197 - fTemp196;
			float fTemp199 = fTemp198 - fTemp195;
			float fTemp200 = fTemp160 + fTemp159;
			float fTemp201 = fTemp163 + fTemp162;
			float fTemp202 = fTemp201 - fTemp200;
			float fTemp203 = fTemp167 + fTemp166;
			float fTemp204 = fTemp170 + fTemp169;
			float fTemp205 = fTemp204 - fTemp203;
			float fTemp206 = fTemp205 - fTemp202;
			float fTemp207 = fTemp26 + fTemp46;
			float fTemp208 = fTemp20 + fTemp74;
			float fTemp209 = fTemp208 - fTemp207;
			float fTemp210 = fTemp42 + fTemp50;
			float fTemp211 = fTemp14 + fTemp30;
			float fTemp212 = fTemp211 - fTemp210;
			float fTemp213 = fTemp212 - fTemp209;
			float fTemp214 = fTemp66 + fTemp70;
			float fTemp215 = fTemp36 + fTemp82;
			float fTemp216 = fTemp215 - fTemp214;
			float fTemp217 = fTemp56 + fTemp60;
			float fTemp218 = fTemp8 + fTemp78;
			float fTemp219 = fTemp218 - fTemp217;
			float fTemp220 = fTemp219 - fTemp216;
			fVec7[IOTA0 & 511] = fTemp174 * (fTemp220 - fTemp213) + fTemp175 * (fTemp206 - fTemp199);
			float fTemp221 = fVec7[(faust_wrap_sub(IOTA0, iConst30)) & 511];
			fVec8[IOTA0 & 511] = fTemp174 * (fTemp220 + fTemp213) + fTemp175 * (fTemp206 + fTemp199);
			float fTemp222 = fVec8[(faust_wrap_sub(IOTA0, iConst31)) & 511];
			float fTemp223 = fSlow102 * fTemp222 + fSlow101 * fTemp221;
			float fTemp224 = fTemp106 * fRec87[1] + static_cast<float>(input1[i0]) * fTemp105;
			fVec9[IOTA0 & 2047] = fTemp224;
			float fTemp225 = std::max<float>(1.0f, std::min<float>(2046.0f, -1.0f + fConst32 * fRec67[0]));
			int iTemp226 = static_cast<int>(fTemp225);
			float fTemp227 = static_cast<float>(iTemp226);
			fRec87[0] = fVec9[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, iTemp226)))) & 2047] * (1.0f - fTemp225 + fTemp227) + (fTemp225 - fTemp227) * fVec9[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, faust_wrap_add(1, iTemp226))))) & 2047];
			float fTemp228 = fRec87[1] + fTemp106 * (0.94f * fRec88[1] - fTemp224);
			fVec10[IOTA0 & 4095] = fTemp228;
			float fTemp229 = std::max<float>(1.0f, std::min<float>(4094.0f, -1.0f + fConst33 * fRec67[0]));
			int iTemp230 = static_cast<int>(fTemp229);
			float fTemp231 = static_cast<float>(iTemp230);
			fRec88[0] = fVec10[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, iTemp230)))) & 4095] * (1.0f - fTemp229 + fTemp231) + (fTemp229 - fTemp231) * fVec10[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, faust_wrap_add(1, iTemp230))))) & 4095];
			float fTemp232 = fRec88[1] + fTemp106 * (0.88f * fRec89[1] - 0.94f * fTemp228);
			fVec11[IOTA0 & 8191] = fTemp232;
			float fTemp233 = std::max<float>(1.0f, std::min<float>(8.19e+03f, -1.0f + fConst34 * fRec67[0]));
			int iTemp234 = static_cast<int>(fTemp233);
			float fTemp235 = static_cast<float>(iTemp234);
			fRec89[0] = fVec11[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, iTemp234)))) & 8191] * (1.0f - fTemp233 + fTemp235) + (fTemp233 - fTemp235) * fVec11[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, faust_wrap_add(1, iTemp234))))) & 8191];
			float fTemp236 = fRec89[1] + fTemp106 * (0.82f * fRec90[1] - 0.88f * fTemp232);
			fVec12[IOTA0 & 16383] = fTemp236;
			float fTemp237 = std::max<float>(1.0f, std::min<float>(16382.0f, -1.0f + fConst35 * fRec67[0]));
			int iTemp238 = static_cast<int>(fTemp237);
			float fTemp239 = static_cast<float>(iTemp238);
			fRec90[0] = fVec12[(faust_wrap_sub(IOTA0, std::min<int>(16383, std::max<int>(0, iTemp238)))) & 16383] * (1.0f - fTemp237 + fTemp239) + (fTemp237 - fTemp239) * fVec12[(faust_wrap_sub(IOTA0, std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp238))))) & 16383];
			float fTemp240 = 0.82f * fTemp106 * fTemp236;
			fRec86[IOTA0 & 16383] = fConst23 * fRec86[(faust_wrap_sub(IOTA0, 1)) & 16383] + fConst24 * (fRec90[1] - fTemp240);
			fRec85[0] = fConst26 * fRec85[1] + fConst27 * (fTemp132 * fTemp133 * (fTemp139 * fRec86[(faust_wrap_sub(IOTA0, iTemp140)) & 16383] + fTemp138 * fRec86[(faust_wrap_sub(IOTA0, iTemp136)) & 16383]) + fTemp101 * fTemp102 * (fTemp129 * fRec86[(faust_wrap_sub(IOTA0, iTemp130)) & 16383] + fTemp128 * fRec86[(faust_wrap_sub(IOTA0, iTemp126)) & 16383]));
			float fTemp241 = fRec90[1] + 0.16f * fTemp141 * fRec85[0];
			float fTemp242 = fTemp240 - fTemp241;
			fRec48[IOTA0 & 131071] = 0.31f * fTemp242 + 0.25f * (fSlow103 * fTemp223 + fSlow99 * fTemp192) + 0.12f * fTemp143;
			float fTemp243 = fTemp149 + fTemp146;
			float fTemp244 = fTemp156 + fTemp153;
			float fTemp245 = fTemp244 - fTemp243;
			float fTemp246 = fTemp164 + fTemp161;
			float fTemp247 = fTemp171 + fTemp168;
			float fTemp248 = fTemp247 - fTemp246;
			float fTemp249 = fTemp177 + fTemp176;
			float fTemp250 = fTemp180 + fTemp179;
			float fTemp251 = fTemp250 - fTemp249;
			float fTemp252 = fTemp184 + fTemp183;
			float fTemp253 = fTemp187 + fTemp186;
			float fTemp254 = fTemp253 - fTemp252;
			fVec13[IOTA0 & 1023] = fTemp174 * (fTemp254 - fTemp251) + fTemp175 * (fTemp248 - fTemp245);
			float fTemp255 = fVec13[(faust_wrap_sub(IOTA0, iConst36)) & 1023];
			fVec14[IOTA0 & 1023] = fTemp174 * (fTemp254 + fTemp251) + fTemp175 * (fTemp248 + fTemp245);
			float fTemp256 = fVec14[(faust_wrap_sub(IOTA0, iConst37)) & 1023];
			float fTemp257 = fSlow106 * fTemp256 + fSlow105 * fTemp255;
			float fTemp258 = fTemp194 + fTemp193;
			float fTemp259 = fTemp197 + fTemp196;
			float fTemp260 = fTemp259 - fTemp258;
			float fTemp261 = fTemp201 + fTemp200;
			float fTemp262 = fTemp204 + fTemp203;
			float fTemp263 = fTemp262 - fTemp261;
			float fTemp264 = fTemp208 + fTemp207;
			float fTemp265 = fTemp211 + fTemp210;
			float fTemp266 = fTemp265 - fTemp264;
			float fTemp267 = fTemp215 + fTemp214;
			float fTemp268 = fTemp218 + fTemp217;
			float fTemp269 = fTemp268 - fTemp267;
			fVec15[IOTA0 & 255] = fTemp174 * (fTemp269 - fTemp266) + fTemp175 * (fTemp263 - fTemp260);
			float fTemp270 = fVec15[(faust_wrap_sub(IOTA0, iConst38)) & 255];
			fVec16[IOTA0 & 127] = fTemp174 * (fTemp269 + fTemp266) + fTemp175 * (fTemp263 + fTemp260);
			float fTemp271 = fVec16[(faust_wrap_sub(IOTA0, iConst39)) & 127];
			float fTemp272 = fSlow111 * fTemp271 + fSlow110 * fTemp270;
			fRec49[IOTA0 & 131071] = 0.25f * (fSlow112 * fTemp272 - fSlow108 * fTemp257) + 0.32f * fTemp143 + 0.09f * fTemp242;
			float fTemp273 = fTemp244 + fTemp243;
			float fTemp274 = fTemp247 + fTemp246;
			float fTemp275 = fTemp250 + fTemp249;
			float fTemp276 = fTemp253 + fTemp252;
			fVec17[IOTA0 & 511] = fTemp174 * (fTemp276 - fTemp275) + fTemp175 * (fTemp274 - fTemp273);
			float fTemp277 = fVec17[(faust_wrap_sub(IOTA0, iConst40)) & 511];
			fVec18[IOTA0 & 511] = fTemp174 * (fTemp276 + fTemp275) + fTemp175 * (fTemp274 + fTemp273);
			float fTemp278 = fVec18[(faust_wrap_sub(IOTA0, iConst41)) & 511];
			float fTemp279 = fSlow115 * fTemp278 + fSlow114 * fTemp277;
			float fTemp280 = fTemp259 + fTemp258;
			float fTemp281 = fTemp262 + fTemp261;
			float fTemp282 = fTemp265 + fTemp264;
			float fTemp283 = fTemp268 + fTemp267;
			fVec19[IOTA0 & 127] = fTemp174 * (fTemp283 - fTemp282) + fTemp175 * (fTemp281 - fTemp280);
			float fTemp284 = fVec19[(faust_wrap_sub(IOTA0, iConst42)) & 127];
			fVec20[IOTA0 & 63] = fTemp174 * (fTemp283 + fTemp282) + fTemp175 * (fTemp281 + fTemp280);
			float fTemp285 = fVec20[(faust_wrap_sub(IOTA0, iConst43)) & 63];
			float fTemp286 = fSlow120 * fTemp285 + fSlow119 * fTemp284;
			fRec50[IOTA0 & 65535] = 0.25f * (fSlow121 * fTemp286 - fSlow117 * fTemp279) + 0.34f * fTemp143 + 0.1f * fTemp242;
			fRec51[IOTA0 & 65535] = 0.25f * (fSlow117 * fTemp286 + fSlow121 * fTemp279) + 0.1f * fTemp143 + 0.34f * fTemp242;
			float fTemp287 = fTemp241 - fTemp240;
			float fTemp288 = fTemp142 - fTemp123;
			float fTemp289 = fSlow114 * fTemp278 - fSlow115 * fTemp277;
			float fTemp290 = fSlow119 * fTemp285 - fSlow120 * fTemp284;
			fRec52[IOTA0 & 65535] = 0.25f * (fSlow124 * fTemp290 - fSlow123 * fTemp289) + 0.35f * fTemp288 + 0.11f * fTemp287;
			fRec53[IOTA0 & 65535] = 0.25f * (fSlow123 * fTemp290 + fSlow124 * fTemp289) + 0.11f * fTemp288 + 0.35f * fTemp287;
			float fTemp291 = fTemp157 + fTemp150;
			float fTemp292 = fTemp172 + fTemp165;
			float fTemp293 = fTemp181 + fTemp178;
			float fTemp294 = fTemp188 + fTemp185;
			fVec21[IOTA0 & 1023] = fTemp174 * (fTemp294 - fTemp293) + fTemp175 * (fTemp292 - fTemp291);
			float fTemp295 = fVec21[(faust_wrap_sub(IOTA0, iConst44)) & 1023];
			fVec22[IOTA0 & 1023] = fTemp174 * (fTemp294 + fTemp293) + fTemp175 * (fTemp292 + fTemp291);
			float fTemp296 = fVec22[(faust_wrap_sub(IOTA0, iConst45)) & 1023];
			float fTemp297 = fSlow127 * fTemp296 - fSlow126 * fTemp295;
			float fTemp298 = fTemp198 + fTemp195;
			float fTemp299 = fTemp205 + fTemp202;
			float fTemp300 = fTemp212 + fTemp209;
			float fTemp301 = fTemp219 + fTemp216;
			fVec23[IOTA0 & 255] = fTemp174 * (fTemp301 - fTemp300) + fTemp175 * (fTemp299 - fTemp298);
			float fTemp302 = fVec23[(faust_wrap_sub(IOTA0, iConst46)) & 255];
			fVec24[IOTA0 & 255] = fTemp174 * (fTemp301 + fTemp300) + fTemp175 * (fTemp299 + fTemp298);
			float fTemp303 = fVec24[(faust_wrap_sub(IOTA0, iConst47)) & 255];
			float fTemp304 = fSlow132 * fTemp303 - fSlow131 * fTemp302;
			fRec54[IOTA0 & 131071] = 0.25f * (fSlow133 * fTemp304 - fSlow129 * fTemp297) + 0.34f * fTemp288 + 0.1f * fTemp287;
			fRec55[IOTA0 & 131071] = 0.25f * (fSlow129 * fTemp304 + fSlow133 * fTemp297) + 0.1f * fTemp288 + 0.34f * fTemp287;
			float fTemp305 = fSlow96 * fTemp191 - fSlow97 * fTemp190;
			float fTemp306 = fSlow101 * fTemp222 - fSlow102 * fTemp221;
			fRec56[IOTA0 & 131071] = 0.25f * (fSlow136 * fTemp306 + fSlow135 * fTemp305) + 0.09f * fTemp288 + 0.32f * fTemp287;
			fRec57[IOTA0 & 131071] = 0.25f * (fSlow99 * fTemp223 - fSlow103 * fTemp192) + 0.31f * fTemp143 + 0.12f * fTemp242;
			fRec58[IOTA0 & 131071] = 0.25f * (fSlow135 * fTemp306 - fSlow136 * fTemp305) + 0.32f * fTemp288 + 0.09f * fTemp287;
			float fTemp307 = fSlow126 * fTemp296 + fSlow127 * fTemp295;
			float fTemp308 = fSlow131 * fTemp303 + fSlow132 * fTemp302;
			fRec59[IOTA0 & 131071] = 0.25f * (fSlow139 * fTemp308 + fSlow138 * fTemp307) + 0.11f * fTemp143 + 0.33f * fTemp242;
			float fTemp309 = fSlow105 * fTemp256 - fSlow106 * fTemp255;
			float fTemp310 = fSlow110 * fTemp271 - fSlow111 * fTemp270;
			fRec60[IOTA0 & 65535] = 0.25f * (fSlow142 * fTemp310 - fSlow141 * fTemp309) + 0.33f * fTemp288 + 0.12f * fTemp287;
			fRec61[IOTA0 & 65535] = 0.25f * (fSlow141 * fTemp310 + fSlow142 * fTemp309) + 0.12f * fTemp288 + 0.33f * fTemp287;
			fRec62[IOTA0 & 131071] = 0.25f * (fSlow138 * fTemp308 - fSlow139 * fTemp307) + 0.33f * fTemp143 + 0.11f * fTemp242;
			fRec63[IOTA0 & 131071] = 0.25f * (fSlow108 * fTemp272 + fSlow112 * fTemp257) + 0.09f * fTemp143 + 0.32f * fTemp242;
			output0[i0] = static_cast<FAUSTFLOAT>(0.259f * (fRec52[IOTA0 & 65535] - fRec50[IOTA0 & 65535] + fRec60[IOTA0 & 65535] - fRec49[IOTA0 & 131071] + fRec54[IOTA0 & 131071] - fRec62[IOTA0 & 131071] + fRec58[IOTA0 & 131071] - fRec57[IOTA0 & 131071]));
			output1[i0] = static_cast<FAUSTFLOAT>(-(0.259f * (fRec48[IOTA0 & 131071] - (fRec56[IOTA0 & 131071] - (fRec59[IOTA0 & 131071] - (fRec55[IOTA0 & 131071] - (fRec63[IOTA0 & 131071] - (fRec61[IOTA0 & 65535] + (fRec53[IOTA0 & 65535] - fRec51[IOTA0 & 65535])))))))));
			IOTA0 = faust_wrap_add(IOTA0, 1);
			iVec0[1] = iVec0[0];
			fRec64[1] = fRec64[0];
			fRec65[1] = fRec65[0];
			fRec66[1] = fRec66[0];
			fRec67[1] = fRec67[0];
			fRec0[1] = fRec0[0];
			fRec68[1] = fRec68[0];
			fRec1[1] = fRec1[0];
			fRec69[1] = fRec69[0];
			fRec2[1] = fRec2[0];
			fRec70[1] = fRec70[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec71[1] = fRec71[0];
			fRec5[1] = fRec5[0];
			fRec72[1] = fRec72[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fRec73[1] = fRec73[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
			fRec14[1] = fRec14[0];
			fRec74[1] = fRec74[0];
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
			fRec76[1] = fRec76[0];
			fRec78[1] = fRec78[0];
			fRec79[1] = fRec79[0];
			fRec81[1] = fRec81[0];
			fRec80[1] = fRec80[0];
			fRec82[1] = fRec82[0];
			fRec83[1] = fRec83[0];
			fRec84[1] = fRec84[0];
			fRec75[1] = fRec75[0];
			fRec87[1] = fRec87[0];
			fRec88[1] = fRec88[0];
			fRec89[1] = fRec89[0];
			fRec90[1] = fRec90[0];
			fRec85[1] = fRec85[0];
		}
	}

};

#endif
