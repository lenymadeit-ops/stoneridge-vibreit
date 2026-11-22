/* ------------------------------------------------------------
name: "spring_tank"
Code generated with Faust 2.88.0 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 1 -cn SpringTankDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0
------------------------------------------------------------ */

#ifndef  __SpringTankDsp_H__
#define  __SpringTankDsp_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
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
#define FAUSTCLASS SpringTankDsp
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

static float SpringTankDsp_faustpower2_f(float value) {
	return value * value;
}

class SpringTankDsp : public dsp {
	
 private:
	
	int iVec0[2];
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider0;
	float fConst2;
	float fRec214[2];
	FAUSTFLOAT fHslider1;
	float fRec215[2];
	FAUSTFLOAT fHslider2;
	float fVec1[2];
	float fRec213[2];
	float fVec2[2];
	float fRec216[2];
	float fConst3;
	float fConst4;
	float fConst5;
	float fRec0[2];
	float fRec1[2];
	float fVec3[2];
	float fRec2[2];
	float fRec3[2];
	float fRec4[2];
	float fRec5[2];
	float fRec6[2];
	float fRec7[2];
	float fRec8[2];
	float fRec9[2];
	float fVec4[2];
	float fRec10[2];
	float fRec11[2];
	float fVec5[2];
	float fRec12[2];
	float fRec13[2];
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
	float fRec48[2];
	float fRec49[2];
	float fRec50[2];
	float fRec51[2];
	float fRec52[2];
	float fRec53[2];
	float fRec54[2];
	float fRec55[2];
	float fRec56[2];
	float fRec57[2];
	float fRec58[2];
	float fRec59[2];
	float fRec60[2];
	float fRec61[2];
	float fRec62[2];
	float fRec63[2];
	float fRec64[2];
	float fRec65[2];
	float fRec66[2];
	float fRec67[2];
	float fRec68[2];
	float fRec69[2];
	float fRec70[2];
	float fRec71[2];
	float fRec72[2];
	float fRec73[2];
	float fRec74[2];
	float fRec75[2];
	float fRec76[2];
	float fRec77[2];
	float fRec78[2];
	float fRec79[2];
	float fRec80[2];
	float fRec81[2];
	float fRec82[2];
	float fRec83[2];
	float fRec84[2];
	float fRec85[2];
	float fRec86[2];
	float fRec87[2];
	float fRec88[2];
	float fRec89[2];
	float fRec90[2];
	float fRec91[2];
	float fRec92[2];
	float fRec93[2];
	float fRec94[2];
	float fRec95[2];
	float fRec96[2];
	float fRec97[2];
	float fRec98[2];
	float fRec99[2];
	float fRec100[2];
	float fRec101[2];
	float fRec102[2];
	float fRec103[2];
	float fRec104[2];
	float fRec105[2];
	float fRec106[2];
	float fRec107[2];
	float fRec108[2];
	float fRec109[2];
	float fRec110[2];
	float fRec111[2];
	float fRec112[2];
	float fRec113[2];
	float fRec114[2];
	float fRec115[2];
	float fRec116[2];
	float fRec117[2];
	float fRec118[2];
	float fRec119[2];
	float fRec120[2];
	float fRec121[2];
	float fRec122[2];
	float fRec123[2];
	float fRec124[2];
	float fRec125[2];
	float fRec126[2];
	float fRec127[2];
	float fRec128[2];
	float fRec129[2];
	float fRec130[2];
	float fRec131[2];
	float fRec132[2];
	float fRec133[2];
	float fRec134[2];
	float fRec135[2];
	float fRec136[2];
	float fRec137[2];
	float fRec138[2];
	float fRec139[2];
	float fRec140[2];
	float fRec141[2];
	float fRec142[2];
	float fRec143[2];
	float fRec144[2];
	float fRec145[2];
	float fRec146[2];
	float fRec147[2];
	float fRec148[2];
	float fRec149[2];
	float fRec150[2];
	float fRec151[2];
	float fRec152[2];
	float fRec153[2];
	float fRec154[2];
	float fRec155[2];
	float fRec156[2];
	float fRec157[2];
	float fRec158[2];
	float fRec159[2];
	float fRec160[2];
	float fRec161[2];
	float fRec162[2];
	float fRec163[2];
	float fRec164[2];
	float fRec165[2];
	float fRec166[2];
	float fRec167[2];
	float fRec168[2];
	float fRec169[2];
	float fRec170[2];
	float fRec171[2];
	float fRec172[2];
	float fRec173[2];
	float fRec174[2];
	float fRec175[2];
	float fRec176[2];
	float fRec177[2];
	float fRec178[2];
	float fRec179[2];
	float fRec180[2];
	float fRec181[2];
	float fRec182[2];
	float fRec183[2];
	float fRec184[2];
	float fRec185[2];
	float fRec186[2];
	float fRec187[2];
	float fRec188[2];
	float fRec189[2];
	float fRec190[2];
	float fRec191[2];
	float fRec192[2];
	float fRec193[2];
	int IOTA0;
	float fRec194[16384];
	float fVec6[4096];
	FAUSTFLOAT fHslider3;
	float fConst6;
	float fRec217[2];
	FAUSTFLOAT fHslider4;
	float fRec218[2];
	FAUSTFLOAT fHslider5;
	float fRec219[2];
	float fConst7;
	float fConst8;
	float fConst9;
	float fRec195[2];
	float fRec196[2];
	float fRec197[2];
	float fRec198[2];
	float fConst10;
	float fConst11;
	float fRec199[2];
	float fRec200[2];
	float fRec201[32768];
	float fVec7[8192];
	float fConst12;
	float fRec220[2];
	float fRec202[2];
	float fConst13;
	FAUSTFLOAT fHslider6;
	float fRec203[2];
	float fRec204[2];
	float fRec205[2];
	float fRec206[16384];
	float fVec8[8192];
	float fConst14;
	float fRec221[2];
	float fRec207[2];
	float fRec208[2];
	float fRec209[2];
	FAUSTFLOAT fHslider7;
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT fHslider9;
	FAUSTFLOAT fHslider10;
	float fRec210[2];
	float fRec211[2];
	float fRec212[2];
	FAUSTFLOAT fHslider11;
	float fRec222[2];
	float fVec9[2048];
	float fConst15;
	float fRec223[2];
	float fVec10[2048];
	float fConst16;
	float fRec224[2];
	
 public:
	SpringTankDsp() {
	}
	
	SpringTankDsp(const SpringTankDsp&) = default;
	
	virtual ~SpringTankDsp() = default;
	
	SpringTankDsp& operator=(const SpringTankDsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.23.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 1 -cn SpringTankDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0");
		m->declare("delays.lib/name", "Faust Delay Library");
		m->declare("delays.lib/version", "1.2.0");
		m->declare("filename", "spring_tank.dsp");
		m->declare("filters.lib/dcblocker:author", "Julius O. Smith III");
		m->declare("filters.lib/dcblocker:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/dcblocker:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/name", "Faust Filters Library");
		m->declare("filters.lib/pole:author", "Julius O. Smith III");
		m->declare("filters.lib/pole:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/pole:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf1:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/version", "1.9.0");
		m->declare("filters.lib/zero:author", "Julius O. Smith III");
		m->declare("filters.lib/zero:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/zero:license", "LicenseRef-STK-4.3");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("name", "spring_tank");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.0");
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
		fConst3 = 0.47f * fConst0;
		fConst4 = 0.42f * fConst0;
		fConst5 = 6.2831855f / fConst0;
		fConst6 = 1.0f / fConst0;
		fConst7 = 0.34f * fConst0;
		fConst8 = std::exp(-(6.2831855f * (std::max<float>(2e+01f, std::min<float>(fConst3, 165.0f)) / fConst0)));
		fConst9 = 1.0f - fConst8;
		fConst10 = std::exp(-(6.2831855f * (std::max<float>(2e+01f, std::min<float>(fConst3, 7.2e+02f)) / fConst0)));
		fConst11 = 1.0f - fConst10;
		fConst12 = 0.93f / fConst0;
		fConst13 = 0.48f * fConst0;
		fConst14 = 1.07f / fConst0;
		fConst15 = 0.0037f * fConst0;
		fConst16 = 0.0043f * fConst0;
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider1 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider2 = static_cast<FAUSTFLOAT>(45.0f);
		fHslider3 = static_cast<FAUSTFLOAT>(0.4f);
		fHslider4 = static_cast<FAUSTFLOAT>(18.0f);
		fHslider5 = static_cast<FAUSTFLOAT>(1e+02f);
		fHslider6 = static_cast<FAUSTFLOAT>(7.5e+03f);
		fHslider7 = static_cast<FAUSTFLOAT>(0.85f);
		fHslider8 = static_cast<FAUSTFLOAT>(2.2f);
		fHslider9 = static_cast<FAUSTFLOAT>(1.05f);
		fHslider10 = static_cast<FAUSTFLOAT>(1.1f);
		fHslider11 = static_cast<FAUSTFLOAT>(8e+01f);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			iVec0[l0] = 0;
		}
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			fRec214[l1] = 0.0f;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			fRec215[l2] = 0.0f;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fVec1[l3] = 0.0f;
		}
		for (int l4 = 0; l4 < 2; l4 = faust_wrap_add(l4, 1)) {
			fRec213[l4] = 0.0f;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fVec2[l5] = 0.0f;
		}
		for (int l6 = 0; l6 < 2; l6 = faust_wrap_add(l6, 1)) {
			fRec216[l6] = 0.0f;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fRec0[l7] = 0.0f;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fRec1[l8] = 0.0f;
		}
		for (int l9 = 0; l9 < 2; l9 = faust_wrap_add(l9, 1)) {
			fVec3[l9] = 0.0f;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fRec2[l10] = 0.0f;
		}
		for (int l11 = 0; l11 < 2; l11 = faust_wrap_add(l11, 1)) {
			fRec3[l11] = 0.0f;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fRec4[l12] = 0.0f;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec5[l13] = 0.0f;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fRec6[l14] = 0.0f;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec7[l15] = 0.0f;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec8[l16] = 0.0f;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fRec9[l17] = 0.0f;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fVec4[l18] = 0.0f;
		}
		for (int l19 = 0; l19 < 2; l19 = faust_wrap_add(l19, 1)) {
			fRec10[l19] = 0.0f;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fRec11[l20] = 0.0f;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fVec5[l21] = 0.0f;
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
			fRec19[l29] = 0.0f;
		}
		for (int l30 = 0; l30 < 2; l30 = faust_wrap_add(l30, 1)) {
			fRec20[l30] = 0.0f;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			fRec21[l31] = 0.0f;
		}
		for (int l32 = 0; l32 < 2; l32 = faust_wrap_add(l32, 1)) {
			fRec22[l32] = 0.0f;
		}
		for (int l33 = 0; l33 < 2; l33 = faust_wrap_add(l33, 1)) {
			fRec23[l33] = 0.0f;
		}
		for (int l34 = 0; l34 < 2; l34 = faust_wrap_add(l34, 1)) {
			fRec24[l34] = 0.0f;
		}
		for (int l35 = 0; l35 < 2; l35 = faust_wrap_add(l35, 1)) {
			fRec25[l35] = 0.0f;
		}
		for (int l36 = 0; l36 < 2; l36 = faust_wrap_add(l36, 1)) {
			fRec26[l36] = 0.0f;
		}
		for (int l37 = 0; l37 < 2; l37 = faust_wrap_add(l37, 1)) {
			fRec27[l37] = 0.0f;
		}
		for (int l38 = 0; l38 < 2; l38 = faust_wrap_add(l38, 1)) {
			fRec28[l38] = 0.0f;
		}
		for (int l39 = 0; l39 < 2; l39 = faust_wrap_add(l39, 1)) {
			fRec29[l39] = 0.0f;
		}
		for (int l40 = 0; l40 < 2; l40 = faust_wrap_add(l40, 1)) {
			fRec30[l40] = 0.0f;
		}
		for (int l41 = 0; l41 < 2; l41 = faust_wrap_add(l41, 1)) {
			fRec31[l41] = 0.0f;
		}
		for (int l42 = 0; l42 < 2; l42 = faust_wrap_add(l42, 1)) {
			fRec32[l42] = 0.0f;
		}
		for (int l43 = 0; l43 < 2; l43 = faust_wrap_add(l43, 1)) {
			fRec33[l43] = 0.0f;
		}
		for (int l44 = 0; l44 < 2; l44 = faust_wrap_add(l44, 1)) {
			fRec34[l44] = 0.0f;
		}
		for (int l45 = 0; l45 < 2; l45 = faust_wrap_add(l45, 1)) {
			fRec35[l45] = 0.0f;
		}
		for (int l46 = 0; l46 < 2; l46 = faust_wrap_add(l46, 1)) {
			fRec36[l46] = 0.0f;
		}
		for (int l47 = 0; l47 < 2; l47 = faust_wrap_add(l47, 1)) {
			fRec37[l47] = 0.0f;
		}
		for (int l48 = 0; l48 < 2; l48 = faust_wrap_add(l48, 1)) {
			fRec38[l48] = 0.0f;
		}
		for (int l49 = 0; l49 < 2; l49 = faust_wrap_add(l49, 1)) {
			fRec39[l49] = 0.0f;
		}
		for (int l50 = 0; l50 < 2; l50 = faust_wrap_add(l50, 1)) {
			fRec40[l50] = 0.0f;
		}
		for (int l51 = 0; l51 < 2; l51 = faust_wrap_add(l51, 1)) {
			fRec41[l51] = 0.0f;
		}
		for (int l52 = 0; l52 < 2; l52 = faust_wrap_add(l52, 1)) {
			fRec42[l52] = 0.0f;
		}
		for (int l53 = 0; l53 < 2; l53 = faust_wrap_add(l53, 1)) {
			fRec43[l53] = 0.0f;
		}
		for (int l54 = 0; l54 < 2; l54 = faust_wrap_add(l54, 1)) {
			fRec44[l54] = 0.0f;
		}
		for (int l55 = 0; l55 < 2; l55 = faust_wrap_add(l55, 1)) {
			fRec45[l55] = 0.0f;
		}
		for (int l56 = 0; l56 < 2; l56 = faust_wrap_add(l56, 1)) {
			fRec46[l56] = 0.0f;
		}
		for (int l57 = 0; l57 < 2; l57 = faust_wrap_add(l57, 1)) {
			fRec47[l57] = 0.0f;
		}
		for (int l58 = 0; l58 < 2; l58 = faust_wrap_add(l58, 1)) {
			fRec48[l58] = 0.0f;
		}
		for (int l59 = 0; l59 < 2; l59 = faust_wrap_add(l59, 1)) {
			fRec49[l59] = 0.0f;
		}
		for (int l60 = 0; l60 < 2; l60 = faust_wrap_add(l60, 1)) {
			fRec50[l60] = 0.0f;
		}
		for (int l61 = 0; l61 < 2; l61 = faust_wrap_add(l61, 1)) {
			fRec51[l61] = 0.0f;
		}
		for (int l62 = 0; l62 < 2; l62 = faust_wrap_add(l62, 1)) {
			fRec52[l62] = 0.0f;
		}
		for (int l63 = 0; l63 < 2; l63 = faust_wrap_add(l63, 1)) {
			fRec53[l63] = 0.0f;
		}
		for (int l64 = 0; l64 < 2; l64 = faust_wrap_add(l64, 1)) {
			fRec54[l64] = 0.0f;
		}
		for (int l65 = 0; l65 < 2; l65 = faust_wrap_add(l65, 1)) {
			fRec55[l65] = 0.0f;
		}
		for (int l66 = 0; l66 < 2; l66 = faust_wrap_add(l66, 1)) {
			fRec56[l66] = 0.0f;
		}
		for (int l67 = 0; l67 < 2; l67 = faust_wrap_add(l67, 1)) {
			fRec57[l67] = 0.0f;
		}
		for (int l68 = 0; l68 < 2; l68 = faust_wrap_add(l68, 1)) {
			fRec58[l68] = 0.0f;
		}
		for (int l69 = 0; l69 < 2; l69 = faust_wrap_add(l69, 1)) {
			fRec59[l69] = 0.0f;
		}
		for (int l70 = 0; l70 < 2; l70 = faust_wrap_add(l70, 1)) {
			fRec60[l70] = 0.0f;
		}
		for (int l71 = 0; l71 < 2; l71 = faust_wrap_add(l71, 1)) {
			fRec61[l71] = 0.0f;
		}
		for (int l72 = 0; l72 < 2; l72 = faust_wrap_add(l72, 1)) {
			fRec62[l72] = 0.0f;
		}
		for (int l73 = 0; l73 < 2; l73 = faust_wrap_add(l73, 1)) {
			fRec63[l73] = 0.0f;
		}
		for (int l74 = 0; l74 < 2; l74 = faust_wrap_add(l74, 1)) {
			fRec64[l74] = 0.0f;
		}
		for (int l75 = 0; l75 < 2; l75 = faust_wrap_add(l75, 1)) {
			fRec65[l75] = 0.0f;
		}
		for (int l76 = 0; l76 < 2; l76 = faust_wrap_add(l76, 1)) {
			fRec66[l76] = 0.0f;
		}
		for (int l77 = 0; l77 < 2; l77 = faust_wrap_add(l77, 1)) {
			fRec67[l77] = 0.0f;
		}
		for (int l78 = 0; l78 < 2; l78 = faust_wrap_add(l78, 1)) {
			fRec68[l78] = 0.0f;
		}
		for (int l79 = 0; l79 < 2; l79 = faust_wrap_add(l79, 1)) {
			fRec69[l79] = 0.0f;
		}
		for (int l80 = 0; l80 < 2; l80 = faust_wrap_add(l80, 1)) {
			fRec70[l80] = 0.0f;
		}
		for (int l81 = 0; l81 < 2; l81 = faust_wrap_add(l81, 1)) {
			fRec71[l81] = 0.0f;
		}
		for (int l82 = 0; l82 < 2; l82 = faust_wrap_add(l82, 1)) {
			fRec72[l82] = 0.0f;
		}
		for (int l83 = 0; l83 < 2; l83 = faust_wrap_add(l83, 1)) {
			fRec73[l83] = 0.0f;
		}
		for (int l84 = 0; l84 < 2; l84 = faust_wrap_add(l84, 1)) {
			fRec74[l84] = 0.0f;
		}
		for (int l85 = 0; l85 < 2; l85 = faust_wrap_add(l85, 1)) {
			fRec75[l85] = 0.0f;
		}
		for (int l86 = 0; l86 < 2; l86 = faust_wrap_add(l86, 1)) {
			fRec76[l86] = 0.0f;
		}
		for (int l87 = 0; l87 < 2; l87 = faust_wrap_add(l87, 1)) {
			fRec77[l87] = 0.0f;
		}
		for (int l88 = 0; l88 < 2; l88 = faust_wrap_add(l88, 1)) {
			fRec78[l88] = 0.0f;
		}
		for (int l89 = 0; l89 < 2; l89 = faust_wrap_add(l89, 1)) {
			fRec79[l89] = 0.0f;
		}
		for (int l90 = 0; l90 < 2; l90 = faust_wrap_add(l90, 1)) {
			fRec80[l90] = 0.0f;
		}
		for (int l91 = 0; l91 < 2; l91 = faust_wrap_add(l91, 1)) {
			fRec81[l91] = 0.0f;
		}
		for (int l92 = 0; l92 < 2; l92 = faust_wrap_add(l92, 1)) {
			fRec82[l92] = 0.0f;
		}
		for (int l93 = 0; l93 < 2; l93 = faust_wrap_add(l93, 1)) {
			fRec83[l93] = 0.0f;
		}
		for (int l94 = 0; l94 < 2; l94 = faust_wrap_add(l94, 1)) {
			fRec84[l94] = 0.0f;
		}
		for (int l95 = 0; l95 < 2; l95 = faust_wrap_add(l95, 1)) {
			fRec85[l95] = 0.0f;
		}
		for (int l96 = 0; l96 < 2; l96 = faust_wrap_add(l96, 1)) {
			fRec86[l96] = 0.0f;
		}
		for (int l97 = 0; l97 < 2; l97 = faust_wrap_add(l97, 1)) {
			fRec87[l97] = 0.0f;
		}
		for (int l98 = 0; l98 < 2; l98 = faust_wrap_add(l98, 1)) {
			fRec88[l98] = 0.0f;
		}
		for (int l99 = 0; l99 < 2; l99 = faust_wrap_add(l99, 1)) {
			fRec89[l99] = 0.0f;
		}
		for (int l100 = 0; l100 < 2; l100 = faust_wrap_add(l100, 1)) {
			fRec90[l100] = 0.0f;
		}
		for (int l101 = 0; l101 < 2; l101 = faust_wrap_add(l101, 1)) {
			fRec91[l101] = 0.0f;
		}
		for (int l102 = 0; l102 < 2; l102 = faust_wrap_add(l102, 1)) {
			fRec92[l102] = 0.0f;
		}
		for (int l103 = 0; l103 < 2; l103 = faust_wrap_add(l103, 1)) {
			fRec93[l103] = 0.0f;
		}
		for (int l104 = 0; l104 < 2; l104 = faust_wrap_add(l104, 1)) {
			fRec94[l104] = 0.0f;
		}
		for (int l105 = 0; l105 < 2; l105 = faust_wrap_add(l105, 1)) {
			fRec95[l105] = 0.0f;
		}
		for (int l106 = 0; l106 < 2; l106 = faust_wrap_add(l106, 1)) {
			fRec96[l106] = 0.0f;
		}
		for (int l107 = 0; l107 < 2; l107 = faust_wrap_add(l107, 1)) {
			fRec97[l107] = 0.0f;
		}
		for (int l108 = 0; l108 < 2; l108 = faust_wrap_add(l108, 1)) {
			fRec98[l108] = 0.0f;
		}
		for (int l109 = 0; l109 < 2; l109 = faust_wrap_add(l109, 1)) {
			fRec99[l109] = 0.0f;
		}
		for (int l110 = 0; l110 < 2; l110 = faust_wrap_add(l110, 1)) {
			fRec100[l110] = 0.0f;
		}
		for (int l111 = 0; l111 < 2; l111 = faust_wrap_add(l111, 1)) {
			fRec101[l111] = 0.0f;
		}
		for (int l112 = 0; l112 < 2; l112 = faust_wrap_add(l112, 1)) {
			fRec102[l112] = 0.0f;
		}
		for (int l113 = 0; l113 < 2; l113 = faust_wrap_add(l113, 1)) {
			fRec103[l113] = 0.0f;
		}
		for (int l114 = 0; l114 < 2; l114 = faust_wrap_add(l114, 1)) {
			fRec104[l114] = 0.0f;
		}
		for (int l115 = 0; l115 < 2; l115 = faust_wrap_add(l115, 1)) {
			fRec105[l115] = 0.0f;
		}
		for (int l116 = 0; l116 < 2; l116 = faust_wrap_add(l116, 1)) {
			fRec106[l116] = 0.0f;
		}
		for (int l117 = 0; l117 < 2; l117 = faust_wrap_add(l117, 1)) {
			fRec107[l117] = 0.0f;
		}
		for (int l118 = 0; l118 < 2; l118 = faust_wrap_add(l118, 1)) {
			fRec108[l118] = 0.0f;
		}
		for (int l119 = 0; l119 < 2; l119 = faust_wrap_add(l119, 1)) {
			fRec109[l119] = 0.0f;
		}
		for (int l120 = 0; l120 < 2; l120 = faust_wrap_add(l120, 1)) {
			fRec110[l120] = 0.0f;
		}
		for (int l121 = 0; l121 < 2; l121 = faust_wrap_add(l121, 1)) {
			fRec111[l121] = 0.0f;
		}
		for (int l122 = 0; l122 < 2; l122 = faust_wrap_add(l122, 1)) {
			fRec112[l122] = 0.0f;
		}
		for (int l123 = 0; l123 < 2; l123 = faust_wrap_add(l123, 1)) {
			fRec113[l123] = 0.0f;
		}
		for (int l124 = 0; l124 < 2; l124 = faust_wrap_add(l124, 1)) {
			fRec114[l124] = 0.0f;
		}
		for (int l125 = 0; l125 < 2; l125 = faust_wrap_add(l125, 1)) {
			fRec115[l125] = 0.0f;
		}
		for (int l126 = 0; l126 < 2; l126 = faust_wrap_add(l126, 1)) {
			fRec116[l126] = 0.0f;
		}
		for (int l127 = 0; l127 < 2; l127 = faust_wrap_add(l127, 1)) {
			fRec117[l127] = 0.0f;
		}
		for (int l128 = 0; l128 < 2; l128 = faust_wrap_add(l128, 1)) {
			fRec118[l128] = 0.0f;
		}
		for (int l129 = 0; l129 < 2; l129 = faust_wrap_add(l129, 1)) {
			fRec119[l129] = 0.0f;
		}
		for (int l130 = 0; l130 < 2; l130 = faust_wrap_add(l130, 1)) {
			fRec120[l130] = 0.0f;
		}
		for (int l131 = 0; l131 < 2; l131 = faust_wrap_add(l131, 1)) {
			fRec121[l131] = 0.0f;
		}
		for (int l132 = 0; l132 < 2; l132 = faust_wrap_add(l132, 1)) {
			fRec122[l132] = 0.0f;
		}
		for (int l133 = 0; l133 < 2; l133 = faust_wrap_add(l133, 1)) {
			fRec123[l133] = 0.0f;
		}
		for (int l134 = 0; l134 < 2; l134 = faust_wrap_add(l134, 1)) {
			fRec124[l134] = 0.0f;
		}
		for (int l135 = 0; l135 < 2; l135 = faust_wrap_add(l135, 1)) {
			fRec125[l135] = 0.0f;
		}
		for (int l136 = 0; l136 < 2; l136 = faust_wrap_add(l136, 1)) {
			fRec126[l136] = 0.0f;
		}
		for (int l137 = 0; l137 < 2; l137 = faust_wrap_add(l137, 1)) {
			fRec127[l137] = 0.0f;
		}
		for (int l138 = 0; l138 < 2; l138 = faust_wrap_add(l138, 1)) {
			fRec128[l138] = 0.0f;
		}
		for (int l139 = 0; l139 < 2; l139 = faust_wrap_add(l139, 1)) {
			fRec129[l139] = 0.0f;
		}
		for (int l140 = 0; l140 < 2; l140 = faust_wrap_add(l140, 1)) {
			fRec130[l140] = 0.0f;
		}
		for (int l141 = 0; l141 < 2; l141 = faust_wrap_add(l141, 1)) {
			fRec131[l141] = 0.0f;
		}
		for (int l142 = 0; l142 < 2; l142 = faust_wrap_add(l142, 1)) {
			fRec132[l142] = 0.0f;
		}
		for (int l143 = 0; l143 < 2; l143 = faust_wrap_add(l143, 1)) {
			fRec133[l143] = 0.0f;
		}
		for (int l144 = 0; l144 < 2; l144 = faust_wrap_add(l144, 1)) {
			fRec134[l144] = 0.0f;
		}
		for (int l145 = 0; l145 < 2; l145 = faust_wrap_add(l145, 1)) {
			fRec135[l145] = 0.0f;
		}
		for (int l146 = 0; l146 < 2; l146 = faust_wrap_add(l146, 1)) {
			fRec136[l146] = 0.0f;
		}
		for (int l147 = 0; l147 < 2; l147 = faust_wrap_add(l147, 1)) {
			fRec137[l147] = 0.0f;
		}
		for (int l148 = 0; l148 < 2; l148 = faust_wrap_add(l148, 1)) {
			fRec138[l148] = 0.0f;
		}
		for (int l149 = 0; l149 < 2; l149 = faust_wrap_add(l149, 1)) {
			fRec139[l149] = 0.0f;
		}
		for (int l150 = 0; l150 < 2; l150 = faust_wrap_add(l150, 1)) {
			fRec140[l150] = 0.0f;
		}
		for (int l151 = 0; l151 < 2; l151 = faust_wrap_add(l151, 1)) {
			fRec141[l151] = 0.0f;
		}
		for (int l152 = 0; l152 < 2; l152 = faust_wrap_add(l152, 1)) {
			fRec142[l152] = 0.0f;
		}
		for (int l153 = 0; l153 < 2; l153 = faust_wrap_add(l153, 1)) {
			fRec143[l153] = 0.0f;
		}
		for (int l154 = 0; l154 < 2; l154 = faust_wrap_add(l154, 1)) {
			fRec144[l154] = 0.0f;
		}
		for (int l155 = 0; l155 < 2; l155 = faust_wrap_add(l155, 1)) {
			fRec145[l155] = 0.0f;
		}
		for (int l156 = 0; l156 < 2; l156 = faust_wrap_add(l156, 1)) {
			fRec146[l156] = 0.0f;
		}
		for (int l157 = 0; l157 < 2; l157 = faust_wrap_add(l157, 1)) {
			fRec147[l157] = 0.0f;
		}
		for (int l158 = 0; l158 < 2; l158 = faust_wrap_add(l158, 1)) {
			fRec148[l158] = 0.0f;
		}
		for (int l159 = 0; l159 < 2; l159 = faust_wrap_add(l159, 1)) {
			fRec149[l159] = 0.0f;
		}
		for (int l160 = 0; l160 < 2; l160 = faust_wrap_add(l160, 1)) {
			fRec150[l160] = 0.0f;
		}
		for (int l161 = 0; l161 < 2; l161 = faust_wrap_add(l161, 1)) {
			fRec151[l161] = 0.0f;
		}
		for (int l162 = 0; l162 < 2; l162 = faust_wrap_add(l162, 1)) {
			fRec152[l162] = 0.0f;
		}
		for (int l163 = 0; l163 < 2; l163 = faust_wrap_add(l163, 1)) {
			fRec153[l163] = 0.0f;
		}
		for (int l164 = 0; l164 < 2; l164 = faust_wrap_add(l164, 1)) {
			fRec154[l164] = 0.0f;
		}
		for (int l165 = 0; l165 < 2; l165 = faust_wrap_add(l165, 1)) {
			fRec155[l165] = 0.0f;
		}
		for (int l166 = 0; l166 < 2; l166 = faust_wrap_add(l166, 1)) {
			fRec156[l166] = 0.0f;
		}
		for (int l167 = 0; l167 < 2; l167 = faust_wrap_add(l167, 1)) {
			fRec157[l167] = 0.0f;
		}
		for (int l168 = 0; l168 < 2; l168 = faust_wrap_add(l168, 1)) {
			fRec158[l168] = 0.0f;
		}
		for (int l169 = 0; l169 < 2; l169 = faust_wrap_add(l169, 1)) {
			fRec159[l169] = 0.0f;
		}
		for (int l170 = 0; l170 < 2; l170 = faust_wrap_add(l170, 1)) {
			fRec160[l170] = 0.0f;
		}
		for (int l171 = 0; l171 < 2; l171 = faust_wrap_add(l171, 1)) {
			fRec161[l171] = 0.0f;
		}
		for (int l172 = 0; l172 < 2; l172 = faust_wrap_add(l172, 1)) {
			fRec162[l172] = 0.0f;
		}
		for (int l173 = 0; l173 < 2; l173 = faust_wrap_add(l173, 1)) {
			fRec163[l173] = 0.0f;
		}
		for (int l174 = 0; l174 < 2; l174 = faust_wrap_add(l174, 1)) {
			fRec164[l174] = 0.0f;
		}
		for (int l175 = 0; l175 < 2; l175 = faust_wrap_add(l175, 1)) {
			fRec165[l175] = 0.0f;
		}
		for (int l176 = 0; l176 < 2; l176 = faust_wrap_add(l176, 1)) {
			fRec166[l176] = 0.0f;
		}
		for (int l177 = 0; l177 < 2; l177 = faust_wrap_add(l177, 1)) {
			fRec167[l177] = 0.0f;
		}
		for (int l178 = 0; l178 < 2; l178 = faust_wrap_add(l178, 1)) {
			fRec168[l178] = 0.0f;
		}
		for (int l179 = 0; l179 < 2; l179 = faust_wrap_add(l179, 1)) {
			fRec169[l179] = 0.0f;
		}
		for (int l180 = 0; l180 < 2; l180 = faust_wrap_add(l180, 1)) {
			fRec170[l180] = 0.0f;
		}
		for (int l181 = 0; l181 < 2; l181 = faust_wrap_add(l181, 1)) {
			fRec171[l181] = 0.0f;
		}
		for (int l182 = 0; l182 < 2; l182 = faust_wrap_add(l182, 1)) {
			fRec172[l182] = 0.0f;
		}
		for (int l183 = 0; l183 < 2; l183 = faust_wrap_add(l183, 1)) {
			fRec173[l183] = 0.0f;
		}
		for (int l184 = 0; l184 < 2; l184 = faust_wrap_add(l184, 1)) {
			fRec174[l184] = 0.0f;
		}
		for (int l185 = 0; l185 < 2; l185 = faust_wrap_add(l185, 1)) {
			fRec175[l185] = 0.0f;
		}
		for (int l186 = 0; l186 < 2; l186 = faust_wrap_add(l186, 1)) {
			fRec176[l186] = 0.0f;
		}
		for (int l187 = 0; l187 < 2; l187 = faust_wrap_add(l187, 1)) {
			fRec177[l187] = 0.0f;
		}
		for (int l188 = 0; l188 < 2; l188 = faust_wrap_add(l188, 1)) {
			fRec178[l188] = 0.0f;
		}
		for (int l189 = 0; l189 < 2; l189 = faust_wrap_add(l189, 1)) {
			fRec179[l189] = 0.0f;
		}
		for (int l190 = 0; l190 < 2; l190 = faust_wrap_add(l190, 1)) {
			fRec180[l190] = 0.0f;
		}
		for (int l191 = 0; l191 < 2; l191 = faust_wrap_add(l191, 1)) {
			fRec181[l191] = 0.0f;
		}
		for (int l192 = 0; l192 < 2; l192 = faust_wrap_add(l192, 1)) {
			fRec182[l192] = 0.0f;
		}
		for (int l193 = 0; l193 < 2; l193 = faust_wrap_add(l193, 1)) {
			fRec183[l193] = 0.0f;
		}
		for (int l194 = 0; l194 < 2; l194 = faust_wrap_add(l194, 1)) {
			fRec184[l194] = 0.0f;
		}
		for (int l195 = 0; l195 < 2; l195 = faust_wrap_add(l195, 1)) {
			fRec185[l195] = 0.0f;
		}
		for (int l196 = 0; l196 < 2; l196 = faust_wrap_add(l196, 1)) {
			fRec186[l196] = 0.0f;
		}
		for (int l197 = 0; l197 < 2; l197 = faust_wrap_add(l197, 1)) {
			fRec187[l197] = 0.0f;
		}
		for (int l198 = 0; l198 < 2; l198 = faust_wrap_add(l198, 1)) {
			fRec188[l198] = 0.0f;
		}
		for (int l199 = 0; l199 < 2; l199 = faust_wrap_add(l199, 1)) {
			fRec189[l199] = 0.0f;
		}
		for (int l200 = 0; l200 < 2; l200 = faust_wrap_add(l200, 1)) {
			fRec190[l200] = 0.0f;
		}
		for (int l201 = 0; l201 < 2; l201 = faust_wrap_add(l201, 1)) {
			fRec191[l201] = 0.0f;
		}
		for (int l202 = 0; l202 < 2; l202 = faust_wrap_add(l202, 1)) {
			fRec192[l202] = 0.0f;
		}
		for (int l203 = 0; l203 < 2; l203 = faust_wrap_add(l203, 1)) {
			fRec193[l203] = 0.0f;
		}
		IOTA0 = 0;
		for (int l204 = 0; l204 < 16384; l204 = faust_wrap_add(l204, 1)) {
			fRec194[l204] = 0.0f;
		}
		for (int l205 = 0; l205 < 4096; l205 = faust_wrap_add(l205, 1)) {
			fVec6[l205] = 0.0f;
		}
		for (int l206 = 0; l206 < 2; l206 = faust_wrap_add(l206, 1)) {
			fRec217[l206] = 0.0f;
		}
		for (int l207 = 0; l207 < 2; l207 = faust_wrap_add(l207, 1)) {
			fRec218[l207] = 0.0f;
		}
		for (int l208 = 0; l208 < 2; l208 = faust_wrap_add(l208, 1)) {
			fRec219[l208] = 0.0f;
		}
		for (int l209 = 0; l209 < 2; l209 = faust_wrap_add(l209, 1)) {
			fRec195[l209] = 0.0f;
		}
		for (int l210 = 0; l210 < 2; l210 = faust_wrap_add(l210, 1)) {
			fRec196[l210] = 0.0f;
		}
		for (int l211 = 0; l211 < 2; l211 = faust_wrap_add(l211, 1)) {
			fRec197[l211] = 0.0f;
		}
		for (int l212 = 0; l212 < 2; l212 = faust_wrap_add(l212, 1)) {
			fRec198[l212] = 0.0f;
		}
		for (int l213 = 0; l213 < 2; l213 = faust_wrap_add(l213, 1)) {
			fRec199[l213] = 0.0f;
		}
		for (int l214 = 0; l214 < 2; l214 = faust_wrap_add(l214, 1)) {
			fRec200[l214] = 0.0f;
		}
		for (int l215 = 0; l215 < 32768; l215 = faust_wrap_add(l215, 1)) {
			fRec201[l215] = 0.0f;
		}
		for (int l216 = 0; l216 < 8192; l216 = faust_wrap_add(l216, 1)) {
			fVec7[l216] = 0.0f;
		}
		for (int l217 = 0; l217 < 2; l217 = faust_wrap_add(l217, 1)) {
			fRec220[l217] = 0.0f;
		}
		for (int l218 = 0; l218 < 2; l218 = faust_wrap_add(l218, 1)) {
			fRec202[l218] = 0.0f;
		}
		for (int l219 = 0; l219 < 2; l219 = faust_wrap_add(l219, 1)) {
			fRec203[l219] = 0.0f;
		}
		for (int l220 = 0; l220 < 2; l220 = faust_wrap_add(l220, 1)) {
			fRec204[l220] = 0.0f;
		}
		for (int l221 = 0; l221 < 2; l221 = faust_wrap_add(l221, 1)) {
			fRec205[l221] = 0.0f;
		}
		for (int l222 = 0; l222 < 16384; l222 = faust_wrap_add(l222, 1)) {
			fRec206[l222] = 0.0f;
		}
		for (int l223 = 0; l223 < 8192; l223 = faust_wrap_add(l223, 1)) {
			fVec8[l223] = 0.0f;
		}
		for (int l224 = 0; l224 < 2; l224 = faust_wrap_add(l224, 1)) {
			fRec221[l224] = 0.0f;
		}
		for (int l225 = 0; l225 < 2; l225 = faust_wrap_add(l225, 1)) {
			fRec207[l225] = 0.0f;
		}
		for (int l226 = 0; l226 < 2; l226 = faust_wrap_add(l226, 1)) {
			fRec208[l226] = 0.0f;
		}
		for (int l227 = 0; l227 < 2; l227 = faust_wrap_add(l227, 1)) {
			fRec209[l227] = 0.0f;
		}
		for (int l228 = 0; l228 < 2; l228 = faust_wrap_add(l228, 1)) {
			fRec210[l228] = 0.0f;
		}
		for (int l229 = 0; l229 < 2; l229 = faust_wrap_add(l229, 1)) {
			fRec211[l229] = 0.0f;
		}
		for (int l230 = 0; l230 < 2; l230 = faust_wrap_add(l230, 1)) {
			fRec212[l230] = 0.0f;
		}
		for (int l231 = 0; l231 < 2; l231 = faust_wrap_add(l231, 1)) {
			fRec222[l231] = 0.0f;
		}
		for (int l232 = 0; l232 < 2048; l232 = faust_wrap_add(l232, 1)) {
			fVec9[l232] = 0.0f;
		}
		for (int l233 = 0; l233 < 2; l233 = faust_wrap_add(l233, 1)) {
			fRec223[l233] = 0.0f;
		}
		for (int l234 = 0; l234 < 2048; l234 = faust_wrap_add(l234, 1)) {
			fVec10[l234] = 0.0f;
		}
		for (int l235 = 0; l235 < 2; l235 = faust_wrap_add(l235, 1)) {
			fRec224[l235] = 0.0f;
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
	
	virtual SpringTankDsp* clone() {
		return new SpringTankDsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("spring_tank");
		ui_interface->addHorizontalSlider("character", &fHslider2, FAUSTFLOAT(45.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("damp_air", &fHslider6, FAUSTFLOAT(7.5e+03f), FAUSTFLOAT(1.2e+03f), FAUSTFLOAT(1.8e+04f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("damp_hmid", &fHslider7, FAUSTFLOAT(0.85f), FAUSTFLOAT(0.3f), FAUSTFLOAT(1.5f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("damp_lmid", &fHslider9, FAUSTFLOAT(1.05f), FAUSTFLOAT(0.4f), FAUSTFLOAT(1.8f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("damp_sub", &fHslider10, FAUSTFLOAT(1.1f), FAUSTFLOAT(0.3f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("decay", &fHslider8, FAUSTFLOAT(2.2f), FAUSTFLOAT(0.15f), FAUSTFLOAT(25.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("diffusion", &fHslider11, FAUSTFLOAT(8e+01f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("freeze", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("mod_depth", &fHslider4, FAUSTFLOAT(18.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+02f), FAUSTFLOAT(0.1f));
		ui_interface->addHorizontalSlider("mod_rate", &fHslider3, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.05f), FAUSTFLOAT(4.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("overdub", &fHslider0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.01f));
		ui_interface->addHorizontalSlider("size", &fHslider5, FAUSTFLOAT(1e+02f), FAUSTFLOAT(25.0f), FAUSTFLOAT(2e+02f), FAUSTFLOAT(0.1f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* input1 = inputs[1];
		FAUSTFLOAT* output0 = outputs[0];
		FAUSTFLOAT* output1 = outputs[1];
		float fSlow0 = static_cast<float>(fHslider0);
		float fSlow1 = fConst2 * fSlow0;
		float fSlow2 = static_cast<float>(fHslider1);
		float fSlow3 = fConst2 * fSlow2;
		float fSlow4 = std::max<float>(0.0f, std::min<float>(1.0f, 0.01f * static_cast<float>(fHslider2)));
		float fSlow5 = 1.45f * fSlow4 + 1.0f;
		float fSlow6 = 1.0f / std::max<float>(0.001f, fSlow5);
		float fSlow7 = 0.72f * fSlow4 + 0.7f;
		float fSlow8 = std::max<float>(6e+02f, std::min<float>(fConst4, 2.58e+03f * fSlow7));
		float fSlow9 = std::exp(-(fConst5 * std::max<float>(2e+01f, std::min<float>(fConst3, fSlow8))));
		float fSlow10 = 1.0f - fSlow9;
		float fSlow11 = std::max<float>(6e+02f, std::min<float>(fConst4, 1.85e+03f * fSlow7));
		float fSlow12 = std::exp(-(fConst5 * std::max<float>(2e+01f, std::min<float>(fConst3, std::min<float>(fConst3, 2.2f * fSlow11)))));
		float fSlow13 = 1.0f - fSlow12;
		float fSlow14 = 0.28f * fSlow4;
		float fSlow15 = std::max<float>(0.35f, std::min<float>(0.8f, fSlow14 + 0.45f));
		float fSlow16 = std::exp(-(fConst5 * std::max<float>(2e+01f, std::min<float>(fConst3, fSlow11))));
		float fSlow17 = 1.0f - fSlow16;
		float fSlow18 = std::max<float>(6e+02f, std::min<float>(fConst4, 3.36e+03f * fSlow7));
		float fSlow19 = std::exp(-(fConst5 * std::max<float>(2e+01f, std::min<float>(fConst3, std::min<float>(fConst3, 2.2f * fSlow18)))));
		float fSlow20 = 1.0f - fSlow19;
		float fSlow21 = std::exp(-(fConst5 * std::max<float>(2e+01f, std::min<float>(fConst3, std::min<float>(fConst3, 2.2f * fSlow8)))));
		float fSlow22 = 1.0f - fSlow21;
		float fSlow23 = std::exp(-(fConst5 * std::max<float>(2e+01f, std::min<float>(fConst3, fSlow18))));
		float fSlow24 = 1.0f - fSlow23;
		float fSlow25 = std::max<float>(0.35f, std::min<float>(0.8f, fSlow14 + 0.48f));
		float fSlow26 = std::max<float>(0.35f, std::min<float>(0.8f, fSlow14 + 0.42f));
		float fSlow27 = static_cast<float>(fHslider3);
		float fSlow28 = std::max<float>(0.0f, std::min<float>(0.25f, fConst6 * fSlow27));
		float fSlow29 = static_cast<float>(fHslider4);
		float fSlow30 = fConst2 * fSlow29;
		float fSlow31 = std::max<float>(0.25f, std::min<float>(2.0f, 0.01f * static_cast<float>(fHslider5)));
		float fSlow32 = fConst2 * fSlow31;
		float fSlow33 = 0.2f * fSlow4 + 0.52f;
		float fSlow34 = std::max<float>(0.0f, std::min<float>(0.25f, fConst12 * fSlow27));
		float fSlow35 = static_cast<float>(fHslider6);
		float fSlow36 = std::exp(-(fConst5 * std::max<float>(2e+01f, std::min<float>(fConst3, std::max<float>(9e+02f, std::min<float>(fConst13, 1.25f * fSlow35))))));
		float fSlow37 = 1.0f - fSlow36;
		float fSlow38 = std::max<float>(0.0f, std::min<float>(0.25f, fConst14 * fSlow27));
		float fSlow39 = static_cast<float>(fHslider8);
		float fSlow40 = std::max<float>(0.04f, fSlow39 * static_cast<float>(fHslider7));
		float fSlow41 = fSlow31 * (2.5f * std::max<float>(0.0f, std::min<float>(1.0f, 5.952381e-05f * (1.8e+04f - fSlow35))) + 1.0f) / fSlow40;
		float fSlow42 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.22726515f * fSlow41))));
		float fSlow43 = fSlow31 / fSlow40;
		float fSlow44 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.22726515f * fSlow43))));
		float fSlow45 = fSlow31 / std::max<float>(0.04f, fSlow39 * static_cast<float>(fHslider9));
		float fSlow46 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.22726515f * fSlow45))));
		float fSlow47 = fSlow31 / std::max<float>(0.04f, fSlow39 * static_cast<float>(fHslider10));
		float fSlow48 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.22726515f * fSlow47))));
		float fSlow49 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.1637138f * fSlow41))));
		float fSlow50 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.1637138f * fSlow43))));
		float fSlow51 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.1637138f * fSlow45))));
		float fSlow52 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.1637138f * fSlow47))));
		float fSlow53 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.2908165f * fSlow41))));
		float fSlow54 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.2908165f * fSlow43))));
		float fSlow55 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.2908165f * fSlow45))));
		float fSlow56 = std::max<float>(0.0f, std::min<float>(0.9997f, std::exp(-(0.2908165f * fSlow47))));
		float fSlow57 = static_cast<float>(fHslider11);
		float fSlow58 = fConst2 * fSlow57;
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			float fTemp0 = static_cast<float>(input1[i0]);
			iVec0[0] = 1;
			int iTemp1 = faust_wrap_sub(1, iVec0[1]);
			fRec214[0] = ((iTemp1) ? fSlow0 : fSlow1 + fConst1 * fRec214[1]);
			float fTemp2 = std::max<float>(0.0f, std::min<float>(1.0f, fRec214[0]));
			fRec215[0] = ((iTemp1) ? fSlow2 : fSlow3 + fConst1 * fRec215[1]);
			float fTemp3 = std::max<float>(0.0f, std::min<float>(1.0f, fRec215[0]));
			float fTemp4 = std::max<float>(0.0f, std::min<float>(1.0f, 1.0f + fTemp3 * (-1.0f + 0.35f * fTemp2)));
			float fTemp5 = fSlow6 * tanhf(fSlow5 * fTemp0 * fTemp4 * (0.05f * fTemp0 + 1.0f));
			fVec1[0] = fTemp5;
			fRec213[0] = 0.995f * fRec213[1] + fTemp5 - fVec1[1];
			float fTemp6 = static_cast<float>(input0[i0]);
			float fTemp7 = fSlow6 * tanhf(fSlow5 * fTemp6 * fTemp4 * (0.05f * fTemp6 + 1.0f));
			fVec2[0] = fTemp7;
			fRec216[0] = 0.995f * fRec216[1] + fTemp7 - fVec2[1];
			float fTemp8 = fRec211[1] + 0.36f * (fRec216[0] + fRec213[0]);
			fRec0[0] = fSlow9 * fRec0[1] + fSlow10 * fTemp8;
			float fTemp9 = fRec212[1] + 0.68f * fRec216[0] + 0.16f * fRec213[0];
			fRec1[0] = fSlow12 * fRec1[1] + fSlow13 * fTemp9;
			float fTemp10 = fRec0[0] + fTemp3 * (fTemp8 - fRec0[0]);
			fVec3[0] = fTemp10;
			fRec2[0] = fVec3[1] + fSlow15 * (fRec2[1] - fTemp10);
			fRec3[0] = fSlow16 * fRec3[1] + fSlow17 * fTemp9;
			float fTemp11 = fRec210[1] + 0.16f * fRec216[0] + 0.68f * fRec213[0];
			fRec4[0] = fSlow19 * fRec4[1] + fSlow20 * fTemp11;
			fRec5[0] = fSlow21 * fRec5[1] + fSlow22 * fTemp8;
			fRec6[0] = fSlow19 * fRec6[1] + fSlow20 * (fTemp11 - fRec4[0]);
			fRec7[0] = fSlow12 * fRec7[1] + fSlow13 * (fTemp9 - fRec1[0]);
			fRec8[0] = fSlow23 * fRec8[1] + fSlow24 * fTemp11;
			fRec9[0] = fRec2[1] + fSlow15 * (fRec9[1] - fRec2[0]);
			float fTemp12 = fRec3[0] + fTemp3 * (fTemp9 - fRec3[0]);
			fVec4[0] = fTemp12;
			fRec10[0] = fVec4[1] + fSlow25 * (fRec10[1] - fTemp12);
			fRec11[0] = fRec9[1] + fSlow15 * (fRec11[1] - fRec9[0]);
			float fTemp13 = fRec8[0] + fTemp3 * (fTemp11 - fRec8[0]);
			fVec5[0] = fTemp13;
			fRec12[0] = fVec5[1] + fSlow26 * (fRec12[1] - fTemp13);
			fRec13[0] = fSlow21 * fRec13[1] + fSlow22 * (fTemp8 - fRec5[0]);
			fRec14[0] = fRec12[1] + fSlow26 * (fRec14[1] - fRec12[0]);
			fRec15[0] = fRec14[1] + fSlow26 * (fRec15[1] - fRec14[0]);
			fRec16[0] = fRec10[1] + fSlow25 * (fRec16[1] - fRec10[0]);
			fRec17[0] = fRec11[1] + fSlow15 * (fRec17[1] - fRec11[0]);
			fRec18[0] = fRec16[1] + fSlow25 * (fRec18[1] - fRec16[0]);
			fRec19[0] = fRec15[1] + fSlow26 * (fRec19[1] - fRec15[0]);
			fRec20[0] = fRec18[1] + fSlow25 * (fRec20[1] - fRec18[0]);
			fRec21[0] = fRec20[1] + fSlow25 * (fRec21[1] - fRec20[0]);
			fRec22[0] = fRec19[1] + fSlow26 * (fRec22[1] - fRec19[0]);
			fRec23[0] = fRec17[1] + fSlow15 * (fRec23[1] - fRec17[0]);
			fRec24[0] = fRec23[1] + fSlow15 * (fRec24[1] - fRec23[0]);
			fRec25[0] = fRec21[1] + fSlow25 * (fRec25[1] - fRec21[0]);
			fRec26[0] = fRec22[1] + fSlow26 * (fRec26[1] - fRec22[0]);
			fRec27[0] = fRec24[1] + fSlow15 * (fRec27[1] - fRec24[0]);
			fRec28[0] = fRec25[1] + fSlow25 * (fRec28[1] - fRec25[0]);
			fRec29[0] = fRec27[1] + fSlow15 * (fRec29[1] - fRec27[0]);
			fRec30[0] = fRec26[1] + fSlow26 * (fRec30[1] - fRec26[0]);
			fRec31[0] = fRec28[1] + fSlow25 * (fRec31[1] - fRec28[0]);
			fRec32[0] = fRec29[1] + fSlow15 * (fRec32[1] - fRec29[0]);
			fRec33[0] = fRec30[1] + fSlow26 * (fRec33[1] - fRec30[0]);
			fRec34[0] = fRec33[1] + fSlow26 * (fRec34[1] - fRec33[0]);
			fRec35[0] = fRec31[1] + fSlow25 * (fRec35[1] - fRec31[0]);
			fRec36[0] = fRec34[1] + fSlow26 * (fRec36[1] - fRec34[0]);
			fRec37[0] = fRec32[1] + fSlow15 * (fRec37[1] - fRec32[0]);
			fRec38[0] = fRec36[1] + fSlow26 * (fRec38[1] - fRec36[0]);
			fRec39[0] = fRec35[1] + fSlow25 * (fRec39[1] - fRec35[0]);
			fRec40[0] = fRec37[1] + fSlow15 * (fRec40[1] - fRec37[0]);
			fRec41[0] = fRec40[1] + fSlow15 * (fRec41[1] - fRec40[0]);
			fRec42[0] = fRec38[1] + fSlow26 * (fRec42[1] - fRec38[0]);
			fRec43[0] = fRec42[1] + fSlow26 * (fRec43[1] - fRec42[0]);
			fRec44[0] = fRec39[1] + fSlow25 * (fRec44[1] - fRec39[0]);
			fRec45[0] = fRec41[1] + fSlow15 * (fRec45[1] - fRec41[0]);
			fRec46[0] = fRec43[1] + fSlow26 * (fRec46[1] - fRec43[0]);
			fRec47[0] = fRec44[1] + fSlow25 * (fRec47[1] - fRec44[0]);
			fRec48[0] = fRec45[1] + fSlow15 * (fRec48[1] - fRec45[0]);
			fRec49[0] = fRec46[1] + fSlow26 * (fRec49[1] - fRec46[0]);
			fRec50[0] = fRec47[1] + fSlow25 * (fRec50[1] - fRec47[0]);
			fRec51[0] = fRec49[1] + fSlow26 * (fRec51[1] - fRec49[0]);
			fRec52[0] = fRec48[1] + fSlow15 * (fRec52[1] - fRec48[0]);
			fRec53[0] = fRec52[1] + fSlow15 * (fRec53[1] - fRec52[0]);
			fRec54[0] = fRec51[1] + fSlow26 * (fRec54[1] - fRec51[0]);
			fRec55[0] = fRec50[1] + fSlow25 * (fRec55[1] - fRec50[0]);
			fRec56[0] = fRec53[1] + fSlow15 * (fRec56[1] - fRec53[0]);
			fRec57[0] = fRec54[1] + fSlow26 * (fRec57[1] - fRec54[0]);
			fRec58[0] = fRec55[1] + fSlow25 * (fRec58[1] - fRec55[0]);
			fRec59[0] = fRec58[1] + fSlow25 * (fRec59[1] - fRec58[0]);
			fRec60[0] = fRec56[1] + fSlow15 * (fRec60[1] - fRec56[0]);
			fRec61[0] = fRec57[1] + fSlow26 * (fRec61[1] - fRec57[0]);
			fRec62[0] = fRec60[1] + fSlow15 * (fRec62[1] - fRec60[0]);
			fRec63[0] = fRec59[1] + fSlow25 * (fRec63[1] - fRec59[0]);
			fRec64[0] = fRec61[1] + fSlow26 * (fRec64[1] - fRec61[0]);
			fRec65[0] = fRec62[1] + fSlow15 * (fRec65[1] - fRec62[0]);
			fRec66[0] = fRec63[1] + fSlow25 * (fRec66[1] - fRec63[0]);
			fRec67[0] = fRec64[1] + fSlow26 * (fRec67[1] - fRec64[0]);
			fRec68[0] = fRec66[1] + fSlow25 * (fRec68[1] - fRec66[0]);
			fRec69[0] = fRec68[1] + fSlow25 * (fRec69[1] - fRec68[0]);
			fRec70[0] = fRec67[1] + fSlow26 * (fRec70[1] - fRec67[0]);
			fRec71[0] = fRec65[1] + fSlow15 * (fRec71[1] - fRec65[0]);
			fRec72[0] = fRec69[1] + fSlow25 * (fRec72[1] - fRec69[0]);
			fRec73[0] = fRec71[1] + fSlow15 * (fRec73[1] - fRec71[0]);
			fRec74[0] = fRec70[1] + fSlow26 * (fRec74[1] - fRec70[0]);
			fRec75[0] = fRec72[1] + fSlow25 * (fRec75[1] - fRec72[0]);
			fRec76[0] = fRec73[1] + fSlow15 * (fRec76[1] - fRec73[0]);
			fRec77[0] = fRec74[1] + fSlow26 * (fRec77[1] - fRec74[0]);
			fRec78[0] = fRec77[1] + fSlow26 * (fRec78[1] - fRec77[0]);
			fRec79[0] = fRec78[1] + fSlow26 * (fRec79[1] - fRec78[0]);
			fRec80[0] = fRec75[1] + fSlow25 * (fRec80[1] - fRec75[0]);
			fRec81[0] = fRec76[1] + fSlow15 * (fRec81[1] - fRec76[0]);
			fRec82[0] = fRec80[1] + fSlow25 * (fRec82[1] - fRec80[0]);
			fRec83[0] = fRec82[1] + fSlow25 * (fRec83[1] - fRec82[0]);
			fRec84[0] = fRec81[1] + fSlow15 * (fRec84[1] - fRec81[0]);
			fRec85[0] = fRec79[1] + fSlow26 * (fRec85[1] - fRec79[0]);
			fRec86[0] = fRec85[1] + fSlow26 * (fRec86[1] - fRec85[0]);
			fRec87[0] = fRec83[1] + fSlow25 * (fRec87[1] - fRec83[0]);
			fRec88[0] = fRec84[1] + fSlow15 * (fRec88[1] - fRec84[0]);
			fRec89[0] = fRec88[1] + fSlow15 * (fRec89[1] - fRec88[0]);
			fRec90[0] = fRec87[1] + fSlow25 * (fRec90[1] - fRec87[0]);
			fRec91[0] = fRec86[1] + fSlow26 * (fRec91[1] - fRec86[0]);
			fRec92[0] = fRec89[1] + fSlow15 * (fRec92[1] - fRec89[0]);
			fRec93[0] = fRec90[1] + fSlow25 * (fRec93[1] - fRec90[0]);
			fRec94[0] = fRec92[1] + fSlow15 * (fRec94[1] - fRec92[0]);
			fRec95[0] = fRec91[1] + fSlow26 * (fRec95[1] - fRec91[0]);
			fRec96[0] = fRec94[1] + fSlow15 * (fRec96[1] - fRec94[0]);
			fRec97[0] = fRec96[1] + fSlow15 * (fRec97[1] - fRec96[0]);
			fRec98[0] = fRec93[1] + fSlow25 * (fRec98[1] - fRec93[0]);
			fRec99[0] = fRec95[1] + fSlow26 * (fRec99[1] - fRec95[0]);
			fRec100[0] = fRec98[1] + fSlow25 * (fRec100[1] - fRec98[0]);
			fRec101[0] = fRec97[1] + fSlow15 * (fRec101[1] - fRec97[0]);
			fRec102[0] = fRec99[1] + fSlow26 * (fRec102[1] - fRec99[0]);
			fRec103[0] = fRec100[1] + fSlow25 * (fRec103[1] - fRec100[0]);
			fRec104[0] = fRec102[1] + fSlow26 * (fRec104[1] - fRec102[0]);
			fRec105[0] = fRec101[1] + fSlow15 * (fRec105[1] - fRec101[0]);
			fRec106[0] = fRec103[1] + fSlow25 * (fRec106[1] - fRec103[0]);
			fRec107[0] = fRec104[1] + fSlow26 * (fRec107[1] - fRec104[0]);
			fRec108[0] = fRec106[1] + fSlow25 * (fRec108[1] - fRec106[0]);
			fRec109[0] = fRec105[1] + fSlow15 * (fRec109[1] - fRec105[0]);
			fRec110[0] = fRec108[1] + fSlow25 * (fRec110[1] - fRec108[0]);
			fRec111[0] = fRec110[1] + fSlow25 * (fRec111[1] - fRec110[0]);
			fRec112[0] = fRec109[1] + fSlow15 * (fRec112[1] - fRec109[0]);
			fRec113[0] = fRec111[1] + fSlow25 * (fRec113[1] - fRec111[0]);
			fRec114[0] = fRec107[1] + fSlow26 * (fRec114[1] - fRec107[0]);
			fRec115[0] = fRec112[1] + fSlow15 * (fRec115[1] - fRec112[0]);
			fRec116[0] = fRec113[1] + fSlow25 * (fRec116[1] - fRec113[0]);
			fRec117[0] = fRec116[1] + fSlow25 * (fRec117[1] - fRec116[0]);
			fRec118[0] = fRec114[1] + fSlow26 * (fRec118[1] - fRec114[0]);
			fRec119[0] = fRec115[1] + fSlow15 * (fRec119[1] - fRec115[0]);
			fRec120[0] = fRec119[1] + fSlow15 * (fRec120[1] - fRec119[0]);
			fRec121[0] = fRec117[1] + fSlow25 * (fRec121[1] - fRec117[0]);
			fRec122[0] = fRec120[1] + fSlow15 * (fRec122[1] - fRec120[0]);
			fRec123[0] = fRec118[1] + fSlow26 * (fRec123[1] - fRec118[0]);
			fRec124[0] = fRec123[1] + fSlow26 * (fRec124[1] - fRec123[0]);
			fRec125[0] = fRec121[1] + fSlow25 * (fRec125[1] - fRec121[0]);
			fRec126[0] = fRec122[1] + fSlow15 * (fRec126[1] - fRec122[0]);
			fRec127[0] = fRec125[1] + fSlow25 * (fRec127[1] - fRec125[0]);
			fRec128[0] = fRec126[1] + fSlow15 * (fRec128[1] - fRec126[0]);
			fRec129[0] = fRec124[1] + fSlow26 * (fRec129[1] - fRec124[0]);
			fRec130[0] = fRec127[1] + fSlow25 * (fRec130[1] - fRec127[0]);
			fRec131[0] = fRec129[1] + fSlow26 * (fRec131[1] - fRec129[0]);
			fRec132[0] = fRec128[1] + fSlow15 * (fRec132[1] - fRec128[0]);
			fRec133[0] = fRec131[1] + fSlow26 * (fRec133[1] - fRec131[0]);
			fRec134[0] = fRec130[1] + fSlow25 * (fRec134[1] - fRec130[0]);
			fRec135[0] = fRec133[1] + fSlow26 * (fRec135[1] - fRec133[0]);
			fRec136[0] = fRec135[1] + fSlow26 * (fRec136[1] - fRec135[0]);
			fRec137[0] = fRec132[1] + fSlow15 * (fRec137[1] - fRec132[0]);
			fRec138[0] = fRec136[1] + fSlow26 * (fRec138[1] - fRec136[0]);
			fRec139[0] = fRec137[1] + fSlow15 * (fRec139[1] - fRec137[0]);
			fRec140[0] = fRec134[1] + fSlow25 * (fRec140[1] - fRec134[0]);
			fRec141[0] = fRec140[1] + fSlow25 * (fRec141[1] - fRec140[0]);
			fRec142[0] = fRec138[1] + fSlow26 * (fRec142[1] - fRec138[0]);
			fRec143[0] = fRec139[1] + fSlow15 * (fRec143[1] - fRec139[0]);
			fRec144[0] = fRec141[1] + fSlow25 * (fRec144[1] - fRec141[0]);
			fRec145[0] = fRec143[1] + fSlow15 * (fRec145[1] - fRec143[0]);
			fRec146[0] = fRec142[1] + fSlow26 * (fRec146[1] - fRec142[0]);
			fRec147[0] = fRec144[1] + fSlow25 * (fRec147[1] - fRec144[0]);
			fRec148[0] = fRec145[1] + fSlow15 * (fRec148[1] - fRec145[0]);
			fRec149[0] = fRec146[1] + fSlow26 * (fRec149[1] - fRec146[0]);
			fRec150[0] = fRec149[1] + fSlow26 * (fRec150[1] - fRec149[0]);
			fRec151[0] = fRec147[1] + fSlow25 * (fRec151[1] - fRec147[0]);
			fRec152[0] = fRec148[1] + fSlow15 * (fRec152[1] - fRec148[0]);
			fRec153[0] = fRec150[1] + fSlow26 * (fRec153[1] - fRec150[0]);
			fRec154[0] = fRec152[1] + fSlow15 * (fRec154[1] - fRec152[0]);
			fRec155[0] = fRec151[1] + fSlow25 * (fRec155[1] - fRec151[0]);
			fRec156[0] = fRec153[1] + fSlow26 * (fRec156[1] - fRec153[0]);
			fRec157[0] = fRec155[1] + fSlow25 * (fRec157[1] - fRec155[0]);
			fRec158[0] = fRec154[1] + fSlow15 * (fRec158[1] - fRec154[0]);
			fRec159[0] = fRec158[1] + fSlow15 * (fRec159[1] - fRec158[0]);
			fRec160[0] = fRec156[1] + fSlow26 * (fRec160[1] - fRec156[0]);
			fRec161[0] = fRec159[1] + fSlow15 * (fRec161[1] - fRec159[0]);
			fRec162[0] = fRec157[1] + fSlow25 * (fRec162[1] - fRec157[0]);
			fRec163[0] = fRec161[1] + fSlow15 * (fRec163[1] - fRec161[0]);
			fRec164[0] = fRec160[1] + fSlow26 * (fRec164[1] - fRec160[0]);
			fRec165[0] = fRec163[1] + fSlow15 * (fRec165[1] - fRec163[0]);
			fRec166[0] = fRec162[1] + fSlow25 * (fRec166[1] - fRec162[0]);
			fRec167[0] = fRec164[1] + fSlow26 * (fRec167[1] - fRec164[0]);
			fRec168[0] = fRec166[1] + fSlow25 * (fRec168[1] - fRec166[0]);
			fRec169[0] = fRec167[1] + fSlow26 * (fRec169[1] - fRec167[0]);
			fRec170[0] = fRec168[1] + fSlow25 * (fRec170[1] - fRec168[0]);
			fRec171[0] = fRec165[1] + fSlow15 * (fRec171[1] - fRec165[0]);
			fRec172[0] = fRec169[1] + fSlow26 * (fRec172[1] - fRec169[0]);
			fRec173[0] = fRec171[1] + fSlow15 * (fRec173[1] - fRec171[0]);
			fRec174[0] = fRec170[1] + fSlow25 * (fRec174[1] - fRec170[0]);
			fRec175[0] = fRec172[1] + fSlow26 * (fRec175[1] - fRec172[0]);
			fRec176[0] = fRec173[1] + fSlow15 * (fRec176[1] - fRec173[0]);
			fRec177[0] = fRec174[1] + fSlow25 * (fRec177[1] - fRec174[0]);
			fRec178[0] = fRec176[1] + fSlow15 * (fRec178[1] - fRec176[0]);
			fRec179[0] = fRec175[1] + fSlow26 * (fRec179[1] - fRec175[0]);
			fRec180[0] = fRec177[1] + fSlow25 * (fRec180[1] - fRec177[0]);
			fRec181[0] = fRec180[1] + fSlow25 * (fRec181[1] - fRec180[0]);
			fRec182[0] = fRec179[1] + fSlow26 * (fRec182[1] - fRec179[0]);
			fRec183[0] = fRec178[1] + fSlow15 * (fRec183[1] - fRec178[0]);
			fRec184[0] = fRec182[1] + fSlow26 * (fRec184[1] - fRec182[0]);
			fRec185[0] = fRec181[1] + fSlow25 * (fRec185[1] - fRec181[0]);
			fRec186[0] = fRec185[1] + fSlow25 * (fRec186[1] - fRec185[0]);
			fRec187[0] = fRec183[1] + fSlow15 * (fRec187[1] - fRec183[0]);
			fRec188[0] = fRec184[1] + fSlow26 * (fRec188[1] - fRec184[0]);
			fRec189[0] = fRec186[1] + fSlow25 * (fRec189[1] - fRec186[0]);
			fRec190[0] = fRec188[1] + fSlow26 * (fRec190[1] - fRec188[0]);
			fRec191[0] = fRec189[1] + fSlow25 * (fRec191[1] - fRec189[0]);
			fRec192[0] = fRec187[1] + fSlow15 * (fRec192[1] - fRec187[0]);
			fRec193[0] = fRec191[1] + fSlow25 * (fRec193[1] - fRec191[0]);
			fRec194[IOTA0 & 16383] = fRec193[1] + fSlow25 * (fRec194[(faust_wrap_sub(IOTA0, 1)) & 16383] - fRec193[0]);
			float fTemp14 = fTemp9 - (fRec1[0] + fRec7[0]);
			fVec6[IOTA0 & 4095] = fTemp14;
			fRec217[0] = fSlow28 - static_cast<float>((fSlow28 + fRec217[1]) >= 1.0f) + fRec217[1];
			float fTemp15 = 1.0f - 4.0f * std::fabs(-0.5f - static_cast<float>(fRec217[0] >= 1.0f) + fRec217[0]);
			fRec218[0] = ((iTemp1) ? fSlow29 : fSlow30 + fConst1 * fRec218[1]);
			float fTemp16 = std::max<float>(0.0f, std::min<float>(1.0f, 0.01f * fRec218[0]));
			fRec219[0] = ((iTemp1) ? fSlow31 : fSlow32 + fConst1 * fRec219[1]);
			float fTemp17 = 0.0237f * fRec219[0] + 0.00025f * fTemp16 * fTemp15 * (1.5f - 0.5f * SpringTankDsp_faustpower2_f(fTemp15));
			float fTemp18 = std::max<float>(1.0f, std::min<float>(4094.0f, fConst7 * fTemp17));
			int iTemp19 = static_cast<int>(fTemp18);
			float fTemp20 = static_cast<float>(iTemp19);
			float fTemp21 = 1.0f - fTemp3;
			float fTemp22 = std::max<float>(1.0f, std::min<float>(16382.0f, fConst0 * fTemp17));
			int iTemp23 = static_cast<int>(fTemp22);
			float fTemp24 = static_cast<float>(iTemp23);
			float fTemp25 = fRec194[(faust_wrap_sub(IOTA0, std::min<int>(16383, std::max<int>(0, iTemp23)))) & 16383] * (1.0f - fTemp22 + fTemp24) + (fTemp22 - fTemp24) * fRec194[(faust_wrap_sub(IOTA0, std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp23))))) & 16383] + fSlow33 * fTemp21 * (fVec6[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, iTemp19)))) & 4095] * (1.0f - fTemp18 + fTemp20) + (fTemp18 - fTemp20) * fVec6[(faust_wrap_sub(IOTA0, std::min<int>(4095, std::max<int>(0, faust_wrap_add(1, iTemp19))))) & 4095]);
			fRec195[0] = fConst8 * fRec195[1] + fConst9 * fTemp25;
			fRec196[0] = fRec190[1] + fSlow26 * (fRec196[1] - fRec190[0]);
			fRec197[0] = fRec192[1] + fSlow15 * (fRec197[1] - fRec192[0]);
			fRec198[0] = fRec197[1] + fSlow15 * (fRec198[1] - fRec197[0]);
			fRec199[0] = fConst10 * fRec199[1] + fConst11 * (fTemp25 - fRec195[0]);
			fRec200[0] = fRec196[1] + fSlow26 * (fRec200[1] - fRec196[0]);
			fRec201[IOTA0 & 32767] = fRec200[1] + fSlow26 * (fRec201[(faust_wrap_sub(IOTA0, 1)) & 32767] - fRec200[0]);
			float fTemp26 = fTemp11 - (fRec4[0] + fRec6[0]);
			fVec7[IOTA0 & 8191] = fTemp26;
			fRec220[0] = fSlow34 - static_cast<float>((fSlow34 + fRec220[1]) >= 1.0f) + fRec220[1];
			float fTemp27 = 1.0f - 4.0f * std::fabs(-0.25f - static_cast<float>((0.25f + fRec220[0]) >= 1.0f) + fRec220[0]);
			float fTemp28 = 0.0421f * fRec219[0] + 0.00025f * fTemp16 * fTemp27 * (1.5f - 0.5f * SpringTankDsp_faustpower2_f(fTemp27));
			float fTemp29 = std::max<float>(1.0f, std::min<float>(8.19e+03f, fConst7 * fTemp28));
			int iTemp30 = static_cast<int>(fTemp29);
			float fTemp31 = static_cast<float>(iTemp30);
			float fTemp32 = std::max<float>(1.0f, std::min<float>(32766.0f, fConst0 * fTemp28));
			int iTemp33 = static_cast<int>(fTemp32);
			float fTemp34 = static_cast<float>(iTemp33);
			float fTemp35 = fRec201[(faust_wrap_sub(IOTA0, std::min<int>(32767, std::max<int>(0, iTemp33)))) & 32767] * (1.0f - fTemp32 + fTemp34) + (fTemp32 - fTemp34) * fRec201[(faust_wrap_sub(IOTA0, std::min<int>(32767, std::max<int>(0, faust_wrap_add(1, iTemp33))))) & 32767] + fSlow33 * fTemp21 * (fVec7[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, iTemp30)))) & 8191] * (1.0f - fTemp29 + fTemp31) + (fTemp29 - fTemp31) * fVec7[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, faust_wrap_add(1, iTemp30))))) & 8191]);
			fRec202[0] = fConst8 * fRec202[1] + fConst9 * fTemp35;
			float fTemp36 = fRec195[0] + fRec199[0];
			fRec203[0] = fSlow36 * fRec203[1] + fSlow37 * (fTemp25 - fTemp36);
			fRec204[0] = fConst10 * fRec204[1] + fConst11 * (fTemp35 - fRec202[0]);
			float fTemp37 = fRec202[0] + fRec204[0];
			fRec205[0] = fSlow36 * fRec205[1] + fSlow37 * (fTemp35 - fTemp37);
			fRec206[IOTA0 & 16383] = fRec198[1] + fSlow15 * (fRec206[(faust_wrap_sub(IOTA0, 1)) & 16383] - fRec198[0]);
			float fTemp38 = fTemp8 - (fRec5[0] + fRec13[0]);
			fVec8[IOTA0 & 8191] = fTemp38;
			fRec221[0] = fSlow38 - static_cast<float>((fSlow38 + fRec221[1]) >= 1.0f) + fRec221[1];
			float fTemp39 = 1.0f - 4.0f * std::fabs(-0.375f - static_cast<float>((0.125f + fRec221[0]) >= 1.0f) + fRec221[0]);
			float fTemp40 = 0.0329f * fRec219[0] + 0.00025f * fTemp16 * fTemp39 * (1.5f - 0.5f * SpringTankDsp_faustpower2_f(fTemp39));
			float fTemp41 = std::max<float>(1.0f, std::min<float>(8.19e+03f, fConst7 * fTemp40));
			int iTemp42 = static_cast<int>(fTemp41);
			float fTemp43 = static_cast<float>(iTemp42);
			float fTemp44 = std::max<float>(1.0f, std::min<float>(16382.0f, fConst0 * fTemp40));
			int iTemp45 = static_cast<int>(fTemp44);
			float fTemp46 = static_cast<float>(iTemp45);
			float fTemp47 = fRec206[(faust_wrap_sub(IOTA0, std::min<int>(16383, std::max<int>(0, iTemp45)))) & 16383] * (1.0f - fTemp44 + fTemp46) + (fTemp44 - fTemp46) * fRec206[(faust_wrap_sub(IOTA0, std::min<int>(16383, std::max<int>(0, faust_wrap_add(1, iTemp45))))) & 16383] + fSlow33 * fTemp21 * (fVec8[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, iTemp42)))) & 8191] * (1.0f - fTemp41 + fTemp43) + (fTemp41 - fTemp43) * fVec8[(faust_wrap_sub(IOTA0, std::min<int>(8191, std::max<int>(0, faust_wrap_add(1, iTemp42))))) & 8191]);
			fRec207[0] = fConst8 * fRec207[1] + fConst9 * fTemp47;
			fRec208[0] = fConst10 * fRec208[1] + fConst11 * (fTemp47 - fRec207[0]);
			float fTemp48 = fRec207[0] + fRec208[0];
			fRec209[0] = fSlow36 * fRec209[1] + fSlow37 * (fTemp47 - fTemp48);
			float fTemp49 = fSlow48 * fRec207[0] + fSlow46 * fRec208[0] + fSlow44 * fRec209[0] + fSlow42 * (fTemp47 - (fTemp48 + fRec209[0]));
			float fTemp50 = fSlow52 * fRec195[0] + fSlow51 * fRec199[0] + fSlow50 * fRec203[0] + fSlow49 * (fTemp25 - (fTemp36 + fRec203[0]));
			float fTemp51 = fSlow56 * fRec202[0] + fSlow55 * fRec204[0] + fSlow54 * fRec205[0] + fSlow53 * (fTemp35 - (fTemp37 + fRec205[0]));
			float fTemp52 = 1.0f - 0.025f * fTemp2;
			float fTemp53 = fTemp3 * fTemp52;
			float fTemp54 = 1.0f - fTemp53;
			float fTemp55 = 0.6666667f * (fTemp53 * (fTemp35 + fTemp25 + fTemp47) + fTemp54 * (fTemp51 + fTemp50 + fTemp49));
			fRec210[0] = fTemp51 * fTemp54 + fTemp3 * fTemp35 * fTemp52 - fTemp55;
			fRec211[0] = fTemp54 * fTemp49 + fTemp3 * fTemp47 * fTemp52 - fTemp55;
			fRec212[0] = fTemp54 * fTemp50 + fTemp3 * fTemp25 * fTemp52 - fTemp55;
			fRec222[0] = ((iTemp1) ? fSlow57 : fSlow58 + fConst1 * fRec222[1]);
			float fTemp56 = 0.25f + 0.42f * std::max<float>(0.0f, std::min<float>(1.0f, 0.01f * fRec222[0]));
			float fTemp57 = 0.34f * fRec211[0];
			float fTemp58 = fTemp57 + fRec223[1] * fTemp56 + 0.56f * fRec212[0] - 0.22f * fRec210[0];
			fVec9[IOTA0 & 2047] = fTemp58;
			float fTemp59 = std::max<float>(1.0f, std::min<float>(2046.0f, -1.0f + fConst15 * fRec219[0]));
			int iTemp60 = static_cast<int>(fTemp59);
			float fTemp61 = static_cast<float>(iTemp60);
			fRec223[0] = fVec9[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, iTemp60)))) & 2047] * (1.0f - fTemp59 + fTemp61) + (fTemp59 - fTemp61) * fVec9[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, faust_wrap_add(1, iTemp60))))) & 2047];
			output0[i0] = static_cast<FAUSTFLOAT>(0.85f * (fRec223[1] - fTemp56 * fTemp58));
			float fTemp62 = fTemp56 * fRec224[1] + fTemp57 + 0.56f * fRec210[0] - 0.22f * fRec212[0];
			fVec10[IOTA0 & 2047] = fTemp62;
			float fTemp63 = std::max<float>(1.0f, std::min<float>(2046.0f, -1.0f + fConst16 * fRec219[0]));
			int iTemp64 = static_cast<int>(fTemp63);
			float fTemp65 = static_cast<float>(iTemp64);
			fRec224[0] = fVec10[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, iTemp64)))) & 2047] * (1.0f - fTemp63 + fTemp65) + (fTemp63 - fTemp65) * fVec10[(faust_wrap_sub(IOTA0, std::min<int>(2047, std::max<int>(0, faust_wrap_add(1, iTemp64))))) & 2047];
			output1[i0] = static_cast<FAUSTFLOAT>(0.85f * (fRec224[1] - fTemp56 * fTemp62));
			iVec0[1] = iVec0[0];
			fRec214[1] = fRec214[0];
			fRec215[1] = fRec215[0];
			fVec1[1] = fVec1[0];
			fRec213[1] = fRec213[0];
			fVec2[1] = fVec2[0];
			fRec216[1] = fRec216[0];
			fRec0[1] = fRec0[0];
			fRec1[1] = fRec1[0];
			fVec3[1] = fVec3[0];
			fRec2[1] = fRec2[0];
			fRec3[1] = fRec3[0];
			fRec4[1] = fRec4[0];
			fRec5[1] = fRec5[0];
			fRec6[1] = fRec6[0];
			fRec7[1] = fRec7[0];
			fRec8[1] = fRec8[0];
			fRec9[1] = fRec9[0];
			fVec4[1] = fVec4[0];
			fRec10[1] = fRec10[0];
			fRec11[1] = fRec11[0];
			fVec5[1] = fVec5[0];
			fRec12[1] = fRec12[0];
			fRec13[1] = fRec13[0];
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
			fRec48[1] = fRec48[0];
			fRec49[1] = fRec49[0];
			fRec50[1] = fRec50[0];
			fRec51[1] = fRec51[0];
			fRec52[1] = fRec52[0];
			fRec53[1] = fRec53[0];
			fRec54[1] = fRec54[0];
			fRec55[1] = fRec55[0];
			fRec56[1] = fRec56[0];
			fRec57[1] = fRec57[0];
			fRec58[1] = fRec58[0];
			fRec59[1] = fRec59[0];
			fRec60[1] = fRec60[0];
			fRec61[1] = fRec61[0];
			fRec62[1] = fRec62[0];
			fRec63[1] = fRec63[0];
			fRec64[1] = fRec64[0];
			fRec65[1] = fRec65[0];
			fRec66[1] = fRec66[0];
			fRec67[1] = fRec67[0];
			fRec68[1] = fRec68[0];
			fRec69[1] = fRec69[0];
			fRec70[1] = fRec70[0];
			fRec71[1] = fRec71[0];
			fRec72[1] = fRec72[0];
			fRec73[1] = fRec73[0];
			fRec74[1] = fRec74[0];
			fRec75[1] = fRec75[0];
			fRec76[1] = fRec76[0];
			fRec77[1] = fRec77[0];
			fRec78[1] = fRec78[0];
			fRec79[1] = fRec79[0];
			fRec80[1] = fRec80[0];
			fRec81[1] = fRec81[0];
			fRec82[1] = fRec82[0];
			fRec83[1] = fRec83[0];
			fRec84[1] = fRec84[0];
			fRec85[1] = fRec85[0];
			fRec86[1] = fRec86[0];
			fRec87[1] = fRec87[0];
			fRec88[1] = fRec88[0];
			fRec89[1] = fRec89[0];
			fRec90[1] = fRec90[0];
			fRec91[1] = fRec91[0];
			fRec92[1] = fRec92[0];
			fRec93[1] = fRec93[0];
			fRec94[1] = fRec94[0];
			fRec95[1] = fRec95[0];
			fRec96[1] = fRec96[0];
			fRec97[1] = fRec97[0];
			fRec98[1] = fRec98[0];
			fRec99[1] = fRec99[0];
			fRec100[1] = fRec100[0];
			fRec101[1] = fRec101[0];
			fRec102[1] = fRec102[0];
			fRec103[1] = fRec103[0];
			fRec104[1] = fRec104[0];
			fRec105[1] = fRec105[0];
			fRec106[1] = fRec106[0];
			fRec107[1] = fRec107[0];
			fRec108[1] = fRec108[0];
			fRec109[1] = fRec109[0];
			fRec110[1] = fRec110[0];
			fRec111[1] = fRec111[0];
			fRec112[1] = fRec112[0];
			fRec113[1] = fRec113[0];
			fRec114[1] = fRec114[0];
			fRec115[1] = fRec115[0];
			fRec116[1] = fRec116[0];
			fRec117[1] = fRec117[0];
			fRec118[1] = fRec118[0];
			fRec119[1] = fRec119[0];
			fRec120[1] = fRec120[0];
			fRec121[1] = fRec121[0];
			fRec122[1] = fRec122[0];
			fRec123[1] = fRec123[0];
			fRec124[1] = fRec124[0];
			fRec125[1] = fRec125[0];
			fRec126[1] = fRec126[0];
			fRec127[1] = fRec127[0];
			fRec128[1] = fRec128[0];
			fRec129[1] = fRec129[0];
			fRec130[1] = fRec130[0];
			fRec131[1] = fRec131[0];
			fRec132[1] = fRec132[0];
			fRec133[1] = fRec133[0];
			fRec134[1] = fRec134[0];
			fRec135[1] = fRec135[0];
			fRec136[1] = fRec136[0];
			fRec137[1] = fRec137[0];
			fRec138[1] = fRec138[0];
			fRec139[1] = fRec139[0];
			fRec140[1] = fRec140[0];
			fRec141[1] = fRec141[0];
			fRec142[1] = fRec142[0];
			fRec143[1] = fRec143[0];
			fRec144[1] = fRec144[0];
			fRec145[1] = fRec145[0];
			fRec146[1] = fRec146[0];
			fRec147[1] = fRec147[0];
			fRec148[1] = fRec148[0];
			fRec149[1] = fRec149[0];
			fRec150[1] = fRec150[0];
			fRec151[1] = fRec151[0];
			fRec152[1] = fRec152[0];
			fRec153[1] = fRec153[0];
			fRec154[1] = fRec154[0];
			fRec155[1] = fRec155[0];
			fRec156[1] = fRec156[0];
			fRec157[1] = fRec157[0];
			fRec158[1] = fRec158[0];
			fRec159[1] = fRec159[0];
			fRec160[1] = fRec160[0];
			fRec161[1] = fRec161[0];
			fRec162[1] = fRec162[0];
			fRec163[1] = fRec163[0];
			fRec164[1] = fRec164[0];
			fRec165[1] = fRec165[0];
			fRec166[1] = fRec166[0];
			fRec167[1] = fRec167[0];
			fRec168[1] = fRec168[0];
			fRec169[1] = fRec169[0];
			fRec170[1] = fRec170[0];
			fRec171[1] = fRec171[0];
			fRec172[1] = fRec172[0];
			fRec173[1] = fRec173[0];
			fRec174[1] = fRec174[0];
			fRec175[1] = fRec175[0];
			fRec176[1] = fRec176[0];
			fRec177[1] = fRec177[0];
			fRec178[1] = fRec178[0];
			fRec179[1] = fRec179[0];
			fRec180[1] = fRec180[0];
			fRec181[1] = fRec181[0];
			fRec182[1] = fRec182[0];
			fRec183[1] = fRec183[0];
			fRec184[1] = fRec184[0];
			fRec185[1] = fRec185[0];
			fRec186[1] = fRec186[0];
			fRec187[1] = fRec187[0];
			fRec188[1] = fRec188[0];
			fRec189[1] = fRec189[0];
			fRec190[1] = fRec190[0];
			fRec191[1] = fRec191[0];
			fRec192[1] = fRec192[0];
			fRec193[1] = fRec193[0];
			IOTA0 = faust_wrap_add(IOTA0, 1);
			fRec217[1] = fRec217[0];
			fRec218[1] = fRec218[0];
			fRec219[1] = fRec219[0];
			fRec195[1] = fRec195[0];
			fRec196[1] = fRec196[0];
			fRec197[1] = fRec197[0];
			fRec198[1] = fRec198[0];
			fRec199[1] = fRec199[0];
			fRec200[1] = fRec200[0];
			fRec220[1] = fRec220[0];
			fRec202[1] = fRec202[0];
			fRec203[1] = fRec203[0];
			fRec204[1] = fRec204[0];
			fRec205[1] = fRec205[0];
			fRec221[1] = fRec221[0];
			fRec207[1] = fRec207[0];
			fRec208[1] = fRec208[0];
			fRec209[1] = fRec209[0];
			fRec210[1] = fRec210[0];
			fRec211[1] = fRec211[0];
			fRec212[1] = fRec212[0];
			fRec222[1] = fRec222[0];
			fRec223[1] = fRec223[0];
			fRec224[1] = fRec224[0];
		}
	}

};

#endif
