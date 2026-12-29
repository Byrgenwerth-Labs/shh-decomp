#include "Style.h"
#include "StdDynArray.hpp"
#include "StdMathTrig.h"
#include "StdAssert.h"
#include "../../Slayer/StdGlobal/EGInterface.h"
// GLOBAL: SHH 0x11eb3ae8
float scripting::TStyle::x_2Anim;

// GLOBAL: SHH 0x11eb3ae0
float scripting::TStyle::x_3Anim;

// GLOBAL: SHH 0x11eb3ae4
float scripting::TStyle::angle_4Anim;

// GLOBAL: SHH 0x11eb36d0
float scripting::TStyle::x_4AnimAndCenter;

// GLOBAL: SHH 0x11eb3adc
float scripting::TStyle::y_4AnimAndCenter;

// GLOBAL: SHH 0x11eb3ad8
float scripting::TStyle::x_5Anim;

// GLOBAL: SHH 0x11eb36d4
float scripting::TStyle::y_5Anim;
#include "StdMathInclude.h"
#include "../GMesh/GMAnimMesh.h"
#include "StdTime.h"

#ifdef _XBOX
#define FULL_WEIGHT 1.0f
#else
#define FULL_WEIGHT 1.0
#endif


void scripting::TStyle::Reset(bool clearrefs) // FUNCTION: SHH 0x111ad720 // FUNCTION: SHH360 0x82805a88
{
	for (int i = 0; i < m_children.Length(); ++i)
		m_children.At(i).Reset(true);

	m_children.Reset();
	m_initialized = false;
	m_additive = false;
	m_animIndex = -1;

	if (clearrefs)
	{
		m_animRef.Clear();
		m_type = 0;
	}
}


static char s_missingAnims[1024];
static int s_numMissingAnims;

void scripting::TStyle::AddMissingAnim(const char* missing) // FUNCTION: SHH 0x111ad7b0 // FUNCTION: SHH360 0x82805170
{
	TArray<const char*> arrayOfOne;
	arrayOfOne.Add(missing);
	AddMissingAnims(arrayOfOne);
}

void scripting::TStyle::AddMissingAnims(TArray<char const *>& dMissing) // FUNCTION: SHH 0x111ad810 // STUB: SHH360 0x82804bf8
{
	if (dMissing.Length() == 0)
		return;

	for (int i = 0; i < dMissing.Length(); ++i)
	{






		TArray<TString> tokenizedMissingAnims;
		TString missing(s_missingAnims);
		missing.GetDelimited(tokenizedMissingAnims, '\n', false);

		bool unique = true;
		for (int j = 0; unique && j < tokenizedMissingAnims.Length(); ++j)
			if (StrCmp(*tokenizedMissingAnims[j], dMissing[i]) == 0)
				unique = false;

		if (unique)
		{
			StrCat(s_missingAnims, TString("\n%s", dMissing[i]).GetBufPtr());
			++s_numMissingAnims;
		}
	}
}

void scripting::TStyle::ClearMissingAnims() // FUNCTION: SHH 0x111ad9b0 // STUB: SHH360 0x82800428
{
	s_missingAnims[0] = 0;
	s_numMissingAnims = 0;
}


void scripting::TStyle::ReportMissingAnims() // FUNCTION: SHH 0x111ad9d0 // STUB: SHH360 0x82800440
{
	if (s_numMissingAnims == 0)
		return;

	TString message("You are missing %d required animations:", s_numMissingAnims);
	message.Append(TString(s_missingAnims));
	Abort(message);
}

scripting::TStyle::~TStyle() // FUNCTION: SHH 0x111adac0 // FUNCTION: SHH360 0x82804ea8
{
	FreeAnimations(false);
}

void scripting::TStyle::FreeAnimations(bool Force) // FUNCTION: SHH 0x111adb20 // FUNCTION: SHH360 0x82803bb8
{
	for (unsigned int i = 0; i < m_animRef.Length(); ++i)
	{
		TAnimRef& animRef = m_animRef.At(i);
		TResource_Base* pResource = animRef.hAnim.GetResourceBase();
		IStandard->base.pIF->Res()->Unlock(pResource, Force, false);
	}

	m_animRef.Clear();
}


void scripting::TStyle::LoadAnimations(const char* names) // FUNCTION: SHH 0x111adba0 // FUNCTION: SHH360 0x82805448
{
	TArray<TString> animNames;
	TArray<const char*> packages;
	TArray<bool> animNamesInUse;
	TArray<const char*> noMatchesOut;
	TArray<TResource<HavokAnimationAPI::THavokAnimData> > handles;

	GenerateNames(names, animNames);




	TArray<const char*> animNamePtrs;

	for (int i = 0; i < animNames.Length(); ++i)
	{
		animNamePtrs.Add(animNames[i].GetBufPtr());
	}

	if (animNames.Length() > 0)
	{
		TAnimationAPI::LoadAnimations(packages, animNamePtrs, &animNamesInUse, handles, noMatchesOut, false);
		AddMissingAnims(noMatchesOut);
	}


	m_animRef.Clear();




	for (int j = 0; j < handles.Length(); ++j)
	{
		TAnimRef newref;
		newref.hAnim = handles[j];
		newref.startTime = 0.0f;
		newref.endTime = -1.0f;

		AddAnimRef(newref);
	}

}

void scripting::TStyle::AddAnimRef(const TAnimRef& animref) // FUNCTION: SHH 0x111adec0 // FUNCTION: SHH360 0x82805330
{
	m_animRef.Add(animref);
}






void scripting::TStyle::SetSpeed(TAnimPlayState* playstate, float speed) // FUNCTION: SHH 0x111adee0 // FUNCTION: SHH360 0x828010c8
{
	if (m_animIndex >= 0)
	{
		playstate->m_entries[m_animIndex].m_speed = speed;
	}
	switch (m_type)
	{
	case SEQ_STYLE_5ANIM:
	case SEQ_STYLE_N_ANIM:
#ifdef _XBOX
		m_children[0].SetSpeed(playstate, speed);
#else
		m_children.At(0).SetSpeed(playstate, speed);
#endif
		break;
	default:
		for (int i = 0; i < m_children.Length(); ++i)
			m_children.At(i).SetSpeed(playstate, speed);
		break;
	}
}

void scripting::TStyle::SetSyncToDriver(TAnimPlayState* playstate, bool sync) // FUNCTION: SHH 0x111adf90 // FUNCTION: SHH360 0x82801228
{
	if (m_animIndex >= 0)
	{
		playstate->m_entries[m_animIndex].m_syncToDriver = sync;
	}
	switch (m_type)
	{
	case SEQ_STYLE_1ANIM_AND_1ADDITIVE:
	case SEQ_STYLE_5ANIM:
	case SEQ_STYLE_N_ANIM:
#ifdef _XBOX
		m_children[0].SetSyncToDriver(playstate, sync);
#else
		m_children.At(0).SetSyncToDriver(playstate, sync);
#endif
		break;
	case SEQ_STYLE_4ANIM_AND_CENTER:
	case SEQ_STYLE_20ANIM_AND_CENTER:
		for (int i = 0; i < m_children.Length() - 1; ++i)
			m_children.At(i).SetSyncToDriver(playstate, sync);

		m_children.At(m_children.Length() - 1).SetSyncToDriver(playstate, false);
		break;
	default:
		for (int i = 0; i < m_children.Length(); ++i)

			m_children.At(i).SetSyncToDriver(playstate, sync);
		break;
	}

}




float scripting::TStyle::GetLength() // FUNCTION: SHH 0x111ae0e0 // FUNCTION: SHH360 0x82801430
{
	if (m_animIndex >= 0)
		return TAnimationAPI::Anim_GetLength(m_animRef[0].hAnim);
	else if (m_children.Length() > 0)
		return m_children[0].GetLength();

	return -1.0f;
}



void scripting::TStyle::SetTime(TAnimPlayState* playstate, float time) // FUNCTION: SHH 0x111ae150 // FUNCTION: SHH360 0x82801548
{
	if (m_animIndex >= 0)
	{
		ASSERT(time >= 0.0f && time <= GetLength());
		float clampedTime = MathRange(time, 0.0f, GetLength());
		playstate->m_entries[m_animIndex].m_time = clampedTime;
	}

	for (int i = 0; i < m_children.Length(); ++i)

		m_children.At(i).SetTime(playstate, time);

}


float scripting::TStyle::GetTime(TAnimPlayState* playstate) // FUNCTION: SHH 0x111ae280 // FUNCTION: SHH360 0x82801690
{
	if (m_animIndex >= 0)
		return playstate->m_entries[m_animIndex].m_time;

	return m_children[0].GetTime(playstate);
}






TResource<HavokAnimationAPI::THavokAnimData> scripting::TStyle::GetMainAnimHandle() // FUNCTION: SHH 0x111ae2d0 // FUNCTION: SHH360 0x82801730
{
	if (m_animRef.Length() >= 0) // NOTE: always true as written; the original tests >= 0.
		return m_animRef[0].hAnim;
	else if (m_children.Length() > 0)
#ifdef _XBOX
		return m_children[0].GetMainAnimHandle();
#else
		return m_children.At(0).GetMainAnimHandle();
#endif
	return TResource<HavokAnimationAPI::THavokAnimData>();
}


void scripting::TStyle::GenerateNames(const char* name, TArray<TString>& outnames) // FUNCTION: SHH 0x111ae350 // FUNCTION: SHH360 0x828004f8
{
	TString stringNames(name);

	stringNames.GetMultiDelimited(outnames, 3, ", \t", false);
}





void scripting::TStyle::InitializeStyle() // FUNCTION: SHH 0x111ae3b0 // FUNCTION: SHH360 0x828085c8
{

	if (m_initialized)
		return;

	switch (m_type)
	{
	case SEQ_STYLE_NONE:
	case SEQ_STYLE_1ADDITIVE:
	case SEQ_STYLE_2POSE:
		break;




	case SEQ_STYLE_1ANIM_AND_1ADDITIVE:
		InitializeStyle1AnimAnd1Additive();
		break;
	case SEQ_STYLE_2ANIM:
		InitializeStyle2Anim();
		break;
	case SEQ_STYLE_3ANIM:
		InitializeStyle3Anim();
		break;
	case SEQ_STYLE_4ANIM:
		InitializeStyle4Anim();
		break;
	case SEQ_STYLE_4ANIM_AND_CENTER:
		InitializeStyle4AnimAndCenter();
		break;
	case SEQ_STYLE_4ANIM_AND_CENTER_ADDITIVE:
		InitializeStyle4AnimAndCenterAdditive();
		break;
	case SEQ_STYLE_5ANIM:
		InitializeStyle5Anim();
		break;
	case SEQ_STYLE_N_ANIM:
		InitializeStyleNAnim();
		break;


	case SEQ_STYLE_8ANIM:
		InitializeStyle8Anim();
		break;
	case SEQ_STYLE_8ANIM_AND_CENTER:
		InitializeStyle8AnimAndCenter();
		break;
	case SEQ_STYLE_8ANIM_AND_CENTER_ADDITIVE:
		InitializeStyle8AnimAndCenterAdditive();
		break;
	case SEQ_STYLE_15ANIM:
		InitializeStyle15Anim();
		break;
	case SEQ_STYLE_20ANIM:
		InitializeStyle20Anim();
		break;
	case SEQ_STYLE_20ANIM_AND_CENTER:
		InitializeStyle20AnimAndCenter();
		break;
	case SEQ_STYLE_40ANIM_AND_CENTER:
		InitializeStyle40AnimAndCenter();
		break;
	default:

		ASSERTMSG(0, "Unknown style type");
		break;
	}

	m_initialized = true;
}


void scripting::TStyle::InitializeStyle1AnimAnd1Additive() // FUNCTION: SHH 0x111ae590 // FUNCTION: SHH360 0x82805ed8
{
	ASSERT(m_animRef.Length() == 2);
	m_children.Reserve(2);

	m_children.Add(TStyle());
	m_children[m_children.Length() - 1].AddAnimRef(m_animRef[0]);
	m_children[m_children.Length() - 1].SetType(SEQ_STYLE_1ADDITIVE);
	m_children[m_children.Length() - 1].InitializeStyle();

	m_children.Add(TStyle());
	m_children[m_children.Length() - 1].AddAnimRef(m_animRef[1]);
	m_children[m_children.Length() - 1].SetType(SEQ_STYLE_NONE);
	m_children[m_children.Length() - 1].InitializeStyle();

}


void scripting::TStyle::InitializeStyle2Anim() // FUNCTION: SHH 0x111ae840 // FUNCTION: SHH360 0x828060d0
{
	ASSERT(m_animRef.Length() == 2);
	m_children.Reserve(2);

	for (int i = 0; i < 2; ++i)
	{
		m_children.Add(TStyle());
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i]);
		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_NONE);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}
}

void scripting::TStyle::InitializeStyle3Anim() // FUNCTION: SHH 0x111ae9f0 // FUNCTION: SHH360 0x828063b8
{
	ASSERT(m_animRef.Length() == 3);
	m_children.Reserve(3);

	for (int i = 0; i < 3; ++i)
	{
		m_children.Add(TStyle());
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i]);
		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_NONE);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}
}


void scripting::TStyle::InitializeStyle4Anim() // FUNCTION: SHH 0x111aeba0 // FUNCTION: SHH360 0x828066a0
{
	ASSERT(m_animRef.Length() == 4);
	m_children.Reserve(4);

	for (int i = 0; i < 4; ++i)
	{
		m_children.Add(TStyle());
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i]);
		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_NONE);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}
}


void scripting::TStyle::InitializeStyle4AnimAndCenter() // FUNCTION: SHH 0x111aed50 // FUNCTION: SHH360 0x82806988
{
	ASSERT(m_animRef.Length() == 5);
	m_children.Reserve(5);

	for (int i = 0; i < 5; ++i)
	{
		m_children.Add(TStyle());
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i]);
		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_NONE);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}
}


void scripting::TStyle::InitializeStyle4AnimAndCenterAdditive() // FUNCTION: SHH 0x111aef00 // FUNCTION: SHH360 0x82806c70
{
	ASSERT(m_animRef.Length() == 5);
	m_children.Reserve(5);

	for (int i = 0; i < 5; ++i)
	{
		m_children.Add(TStyle());
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i]);
		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_1ADDITIVE);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}
}


void scripting::TStyle::InitializeStyle5Anim() // FUNCTION: SHH 0x111af0b0 // FUNCTION: SHH360 0x82806f58
{
	ASSERT(m_animRef.Length() == 2);
	m_children.Reserve(2);


	m_children.Add(TStyle());
	m_children[m_children.Length() - 1].AddAnimRef(m_animRef[0]);
	m_children[m_children.Length() - 1].SetType(SEQ_STYLE_NONE);
	m_children[m_children.Length() - 1].InitializeStyle();

	m_children.Add(TStyle());
	m_children[m_children.Length() - 1].AddAnimRef(m_animRef[1]);
	m_children[m_children.Length() - 1].SetType(SEQ_STYLE_1ADDITIVE);
	m_children[m_children.Length() - 1].InitializeStyle();

	ASSERT(m_children.Length() == 2);
}


void scripting::TStyle::InitializeStyleNAnim() // FUNCTION: SHH 0x111af3a0 // FUNCTION: SHH360 0x82807170
{
	InitializeStyle5Anim();
}



void scripting::TStyle::InitializeStyle8Anim() // FUNCTION: SHH 0x111af3c0 // FUNCTION: SHH360 0x82807178
{
	ASSERT(m_animRef.Length() == 8);
	m_children.Reserve(2);

	for (int i = 0; i < 2; ++i)
	{
		m_children.Add(TStyle());

		for (int j = 0; j < 4; ++j)
			m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i * 4 + j]);

		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_4ANIM);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}

}



void scripting::TStyle::InitializeStyle8AnimAndCenter() // FUNCTION: SHH 0x111af590 // FUNCTION: SHH360 0x82807470
{
	ASSERT(m_animRef.Length() == 10);
	m_children.Reserve(2);

	for (int i = 0; i < 2; ++i)
	{
		m_children.Add(TStyle());

		for (int j = 0; j < 5; ++j)
			m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i * 5 + j]);

		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_4ANIM_AND_CENTER);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}
}



void scripting::TStyle::InitializeStyle8AnimAndCenterAdditive() // FUNCTION: SHH 0x111af760 // FUNCTION: SHH360 0x82807768
{
	ASSERT(m_animRef.Length() == 10);
	m_children.Reserve(2);

	for (int i = 0; i < 2; ++i)
	{
		m_children.Add(TStyle());

		for (int j = 0; j < 5; ++j)
			m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i * 5 + j]);

		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_4ANIM_AND_CENTER_ADDITIVE);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}
}



void scripting::TStyle::InitializeStyle15Anim() // FUNCTION: SHH 0x111af930 // FUNCTION: SHH360 0x82807a60
{
	ASSERT(m_animRef.Length() == 6);
	m_children.Reserve(3);

	for (int i = 0; i < 3; ++i)
	{
		m_children.Add(TStyle());
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i]);
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i + 3]);
		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_5ANIM);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}

}



void scripting::TStyle::InitializeStyle20Anim() // FUNCTION: SHH 0x111afb20 // FUNCTION: SHH360 0x82807e08
{
	ASSERT(m_animRef.Length() == 8);
	m_children.Reserve(4);

	for (int i = 0; i < 4; ++i)
	{
		m_children.Add(TStyle());
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i]);
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i + 4]);
		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_5ANIM);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}

}



void scripting::TStyle::InitializeStyle20AnimAndCenter() // FUNCTION: SHH 0x111afd10 // FUNCTION: SHH360 0x828081b0
{
	ASSERT(m_animRef.Length() == 10);
	m_children.Reserve(5);


	for (int i = 0; i < 5; ++i)
	{
		m_children.Add(TStyle());
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i]);
		m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i + 5]);
		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_5ANIM);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}
}



void scripting::TStyle::InitializeStyle40AnimAndCenter() // FUNCTION: SHH 0x111aff00 // FUNCTION: SHH360 0x82808750
{
	ASSERT(m_animRef.Length() == 20);
	m_children.Reserve(2);

	for (int i = 0; i < 2; ++i)
	{
		m_children.Add(TStyle());
		for (int j = 0; j < 10; ++j)
			m_children.At(m_children.Length() - 1).AddAnimRef(m_animRef[i * 10 + j]);
		m_children.At(m_children.Length() - 1).SetType(SEQ_STYLE_20ANIM_AND_CENTER);
		m_children.At(m_children.Length() - 1).InitializeStyle();
	}
}




void scripting::TStyle::InitializeMesh(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b00d0 // FUNCTION: SHH360 0x82803ca8
{
	ASSERT(playstate->m_numAnimations < MAX_SLOT_ANIM);
	ASSERT(playstate->m_numAnimations >= 0);

	switch (m_type)
	{

	case SEQ_STYLE_NONE:
		InitializeMesh1Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;



	case SEQ_STYLE_1ADDITIVE:
		InitializeMesh1Additive(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_2POSE:
		InitializeMesh2Pose(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;


	case SEQ_STYLE_1ANIM_AND_1ADDITIVE:
		InitializeMesh2Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;



	case SEQ_STYLE_2ANIM:
		InitializeMesh2Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_3ANIM:
		InitializeMesh3Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_4ANIM:
		InitializeMesh4Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_4ANIM_AND_CENTER:
	case SEQ_STYLE_4ANIM_AND_CENTER_ADDITIVE:
		InitializeMesh4AnimAndCenter(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_5ANIM:
		InitializeMesh5Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_N_ANIM:
		InitializeMeshNAnim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_8ANIM:
		InitializeMesh8Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_8ANIM_AND_CENTER:
	case SEQ_STYLE_8ANIM_AND_CENTER_ADDITIVE:
		InitializeMesh8AnimAndCenter(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_15ANIM:
		InitializeMesh15Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_20ANIM:
		InitializeMesh20Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_20ANIM_AND_CENTER:
		InitializeMesh20AnimAndCenter(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	case SEQ_STYLE_40ANIM_AND_CENTER:
		InitializeMesh40AnimAndCenter(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
		break;
	default:
		ASSERTMSG(0, "Unknown style type");
		break;
	}

	ASSERT(playstate->m_numAnimations < MAX_SLOT_ANIM);
	ASSERT(playstate->m_numAnimations >= 0);
}


void scripting::TStyle::InitializeMesh1Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b05a0 // FUNCTION: SHH360 0x82801848
{
	ASSERT(m_animRef.Length() == 1);

	m_animIndex = TGMAnimMesh::AddAnimation(*playstate, m_animRef[0].hAnim, 1.0f, skipTicks, startTime, endTime, 1.0f);

	ASSERT(m_animIndex >= 0);
	ASSERT(m_animIndex < MAX_SLOT_ANIM);
}


void scripting::TStyle::InitializeMesh1Additive(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b06a0 // FUNCTION: SHH360 0x82801970
{
	InitializeMesh1Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
	playstate->m_entries[m_animIndex].m_additive = true;
}


void scripting::TStyle::InitializeMesh2Pose(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b06f0 // FUNCTION: SHH360 0x828019c0
{
	InitializeMesh1Anim(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
	playstate->m_entries[m_animIndex].m_additive = true;
	playstate->m_entries[m_animIndex].m_speed = 0.0f;
}



void scripting::TStyle::InitializeMesh1AnimAnd1Additive(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b0760 // FUNCTION: SHH360 0x82804040
{
	ASSERT(m_animRef.Length() == 2);

	m_children.At(0).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);

	startTime = 0.0f;
	endTime = -1.0f;


	m_children.At(1).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
}


void scripting::TStyle::InitializeMesh2Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b0840 // FUNCTION: SHH360 0x82801a28
{
	ASSERT(m_animRef.Length() == 2);

	startTime = 0.0f;
	endTime = -1.0f;




	for (int i = 0; i < 2; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);



	float mainLength = m_children[0].GetLength();
	float syncLength = m_children[1].GetLength();
	ASSERT(playstate->m_entries[0].m_speed == 1.0f);
	m_children.At(1).SetSpeed(playstate, syncLength / mainLength);
	m_children.At(1).SetSyncToDriver(playstate, true);

}

void scripting::TStyle::InitializeMesh3Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b09c0 // FUNCTION: SHH360 0x82801ca8
{
	ASSERT(m_animRef.Length() == 3);



	for (int i = 0; i < 3; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
	m_children.At(1).SetSyncToDriver(playstate, true);
	m_children.At(2).SetSyncToDriver(playstate, true);
	ASSERT(m_children.Length() == 3);
}


void scripting::TStyle::InitializeMesh4Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b0ad0 // FUNCTION: SHH360 0x82801e78
{
	ASSERT(m_animRef.Length() == 4);

	startTime = 0.0f;
	endTime = -1.0f;




	for (int i = 0; i < 4; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
	m_children.At(1).SetSyncToDriver(playstate, true);
	m_children.At(2).SetSyncToDriver(playstate, true);
	m_children.At(3).SetSyncToDriver(playstate, true);
	ASSERT(m_children.Length() == 4);
}


void scripting::TStyle::InitializeMesh4AnimAndCenter(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b0c10 // FUNCTION: SHH360 0x828020a8
{
	ASSERT(m_animRef.Length() == 5);

	startTime = 0.0f;
	endTime = -1.0f;




	for (int i = 0; i < 5; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
	m_children.At(1).SetSyncToDriver(playstate, true);
	m_children.At(2).SetSyncToDriver(playstate, true);
	m_children.At(3).SetSyncToDriver(playstate, true);



	ASSERT(m_children.Length() == 5);
}


void scripting::TStyle::InitializeMesh5Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b0d50 // FUNCTION: SHH360 0x828022d8
{

	ASSERT(m_animRef.Length() == 2);


	m_children.At(0).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);

	m_children.At(1).InitializeMesh(playstate, tweenTicks, skipTicks, 0.0f, -1.0f, looping);
	m_children.At(1).SetSpeed(playstate, 0.0f);

	ASSERT(m_children.Length() == 2);

}


void scripting::TStyle::InitializeMeshNAnim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b0e60 // FUNCTION: SHH360 0x828024a0
{

	ASSERT(m_animRef.Length() == 2);


	m_children.At(0).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);

	m_children.At(1).InitializeMesh(playstate, tweenTicks, skipTicks, 0.0f, -1.0f, looping);
	m_children.At(1).SetSpeed(playstate, 0.0f);

	ASSERT(m_children.Length() == 2);

}



void scripting::TStyle::InitializeMesh8Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b0f70 // FUNCTION: SHH360 0x82802668
{
	ASSERT(m_animRef.Length() == 8);

	startTime = 0.0f;
	endTime = -1.0f;




	for (int i = 0; i < 2; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
	m_children.At(1).SetSyncToDriver(playstate, true);

}



void scripting::TStyle::InitializeMesh8AnimAndCenter(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b1040 // FUNCTION: SHH360 0x828027c8
{
	ASSERT(m_animRef.Length() == 10);

	startTime = 0.0f;
	endTime = -1.0f;




	for (int i = 0; i < 2; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
	m_children.At(1).SetSyncToDriver(playstate, true);

}



void scripting::TStyle::InitializeMesh15Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b1110 // FUNCTION: SHH360 0x82802928
{
	ASSERT(m_animRef.Length() == 6);

	startTime = 0.0f;
	endTime = -1.0f;




	for (int i = 0; i < 3; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
	m_children.At(1).SetSyncToDriver(playstate, true);
	m_children.At(2).SetSyncToDriver(playstate, true);

}



void scripting::TStyle::InitializeMesh20Anim(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b1200 // FUNCTION: SHH360 0x82802ae0
{
	ASSERT(m_animRef.Length() == 8);

	startTime = 0.0f;
	endTime = -1.0f;




	for (int i = 0; i < 4; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);
	m_children.At(1).SetSyncToDriver(playstate, true);
	m_children.At(2).SetSyncToDriver(playstate, true);
	m_children.At(3).SetSyncToDriver(playstate, true);

}



void scripting::TStyle::InitializeMesh20AnimAndCenter(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b1310 // FUNCTION: SHH360 0x82802ce8
{

	ASSERT(m_animRef.Length() == 10);

	startTime = 0.0f;
	endTime = -1.0f;





	for (int i = 0; i < 5; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);

	m_children.At(1).SetSyncToDriver(playstate, true);
	m_children.At(2).SetSyncToDriver(playstate, true);
	m_children.At(3).SetSyncToDriver(playstate, true);



}



void scripting::TStyle::InitializeMesh40AnimAndCenter(TAnimPlayState* playstate, float tweenTicks, float skipTicks, float startTime, float endTime, bool looping) // FUNCTION: SHH 0x111b1420 // FUNCTION: SHH360 0x82804188
{

	ASSERT(m_animRef.Length() == 20);

	startTime = 0.0f;
	endTime = -1.0f;




	for (int i = 0; i < 2; ++i)
		m_children.At(i).InitializeMesh(playstate, tweenTicks, skipTicks, startTime, endTime, looping);

	m_children.At(1).SetSyncToDriver(playstate, true);



	float mainLength = m_children[0].GetLength();
	float syncLength = m_children[1].GetLength();
	ASSERT(playstate->m_entries[0].m_speed == 1.0f);
	m_children.At(1).SetSpeed(playstate, syncLength / mainLength);
}


void scripting::TStyle::UpdateWeight(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b15a0 // FUNCTION: SHH360 0x82804408
{
	switch (m_type)
	{
	case SEQ_STYLE_NONE:
	case SEQ_STYLE_1ADDITIVE:
		UpdateWeight1Anim(playstate, styleweight);
		break;
	case SEQ_STYLE_2POSE:
		UpdateWeight2Pose(playstate, styleweight);
		break;
	case SEQ_STYLE_2ANIM:
	case SEQ_STYLE_8ANIM:
	case SEQ_STYLE_8ANIM_AND_CENTER:
	case SEQ_STYLE_8ANIM_AND_CENTER_ADDITIVE:
	case SEQ_STYLE_40ANIM_AND_CENTER:
		UpdateWeight2Anim(playstate, styleweight);
		break;
	case SEQ_STYLE_3ANIM:
	case SEQ_STYLE_15ANIM:
		UpdateWeight3Anim(playstate, styleweight);
		break;
	case SEQ_STYLE_4ANIM:
	case SEQ_STYLE_20ANIM:
		UpdateWeight4Anim(playstate, styleweight);
		break;
	case SEQ_STYLE_4ANIM_AND_CENTER:
	case SEQ_STYLE_4ANIM_AND_CENTER_ADDITIVE:
	case SEQ_STYLE_20ANIM_AND_CENTER:
		UpdateWeight4AnimAndCenter(playstate, styleweight);
		break;
	case SEQ_STYLE_5ANIM:
		UpdateWeight5Anim(playstate, styleweight);
		break;
	case SEQ_STYLE_N_ANIM:
		UpdateWeightNAnim(playstate, styleweight);
		break;
	}
}

void scripting::TStyle::UpdateWeight1Anim(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b16c0 // FUNCTION: SHH360 0x82800550
{
	ASSERT(m_animIndex < MAX_SLOT_ANIM);
	ASSERT(m_animIndex >= 0);

	playstate->m_entries[m_animIndex].m_weight = styleweight;
}

void scripting::TStyle::SetParams2Anim(float x) // FUNCTION: SHH 0x111b1750 // FUNCTION: SHH360 0x828005d0
{
	x_2Anim = MClamp(x, 0.0, 1.0);
}


void scripting::TStyle::SetParams1AnimAnd1Additive(float x) // FUNCTION: SHH 0x111b17c0 // FUNCTION: SHH360 0x82800610
{
	SetParams2Anim(x);
}

void scripting::TStyle::UpdateWeight1AnimAnd1Additive(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b17e0 // FUNCTION: SHH360 0x82804498
{
	ASSERT(m_type == SEQ_STYLE_1ANIM_AND_1ADDITIVE);

	m_children[0].UpdateWeight(playstate, x_2Anim);
	m_children.At(1).UpdateWeight(playstate, 1.0f);
}

void scripting::TStyle::UpdateWeight2Pose(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b1870 // FUNCTION: SHH360 0x82802ef0
{
	ASSERT(m_type == SEQ_STYLE_2POSE);
	if (x_3Anim < 0.0f)
	{
#ifdef _XBOX
		SetTime(playstate, TTickTime::m_tickTime * 2.0f);
#else
		SetTime(playstate, TTickTime::m_tickTime * 2.0);
#endif
	}
	else
	{
		SetTime(playstate, TTickTime::m_tickTime * 1.0);
	}

	playstate->m_entries[m_animIndex].m_weight = MAbs(x_3Anim);


}

void scripting::TStyle::UpdateWeight2Anim(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b1970 // FUNCTION: SHH360 0x82802f90
{
	ASSERT(m_type == SEQ_STYLE_2ANIM || m_type == SEQ_STYLE_8ANIM || m_type == SEQ_STYLE_8ANIM_AND_CENTER || m_type == SEQ_STYLE_8ANIM_AND_CENTER_ADDITIVE || m_type == SEQ_STYLE_40ANIM_AND_CENTER);

	float x = x_2Anim;
	float invX = FULL_WEIGHT - x;


	m_children.At(0).UpdateWeight(playstate, styleweight * invX);
	m_children.At(1).UpdateWeight(playstate, styleweight * x);

}

void scripting::TStyle::SetParams3Anim(float x) // FUNCTION: SHH 0x111b1a60 // FUNCTION: SHH360 0x82800650
{
	x_3Anim = MClamp(x, -1.0, 1.0);
}


void scripting::TStyle::SetParams2Pose(float x) // FUNCTION: SHH 0x111b1ad0 // FUNCTION: SHH360 0x82800690
{
	SetParams3Anim(x);
}

void scripting::TStyle::UpdateWeight3Anim(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b1af0 // FUNCTION: SHH360 0x828030e0
{
	ASSERT(m_type == SEQ_STYLE_3ANIM || m_type == SEQ_STYLE_15ANIM);

	float weightRight = x_3Anim;
	float weightLeft = -weightRight;
	float weightCenter;



	if (weightRight < 0.0f)
	{

		weightRight = 0.0f;


		weightCenter = FULL_WEIGHT - weightLeft;
	}
	else
	{
		weightLeft = 0.0f;
		weightCenter = FULL_WEIGHT - weightRight;
	}

	m_children.At(0).UpdateWeight(playstate, styleweight * weightCenter);
	m_children.At(1).UpdateWeight(playstate, styleweight * weightLeft);
	m_children.At(2).UpdateWeight(playstate, styleweight * weightRight);
}

void scripting::TStyle::SetParams4Anim(float angle) // FUNCTION: SHH 0x111b1c50 // FUNCTION: SHH360 0x828006d0
{
	ASSERT(-180.0f <= angle);
	ASSERT(angle <= 180.0f);
	angle_4Anim = angle;
}


void scripting::TStyle::UpdateWeight4Anim(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b1ce0 // FUNCTION: SHH360 0x82803288
{
	ASSERT(m_type == SEQ_STYLE_4ANIM || m_type == SEQ_STYLE_20ANIM);







	float A = 0.0f, B = 0.0f, C = 0.0f, D = 0.0f;




	if (angle_4Anim < -90.0f)
	{
		D = (angle_4Anim + 180.0f) / 90.0f;
		C = FULL_WEIGHT - D;
	}
	else if (angle_4Anim < 0.0f)
	{
		A = (angle_4Anim + 90.0f) / 90.0f;
		D = FULL_WEIGHT - A;
	}
	else if (angle_4Anim < 90.0f)
	{
		B = angle_4Anim / 90.0f;
		A = FULL_WEIGHT - B;
	}
	else
	{
		C = (angle_4Anim - 90.0f) / 90.0f;
		B = FULL_WEIGHT - C;
	}

	ASSERT(A + B + C + D == 1.0f);

	m_children.At(0).UpdateWeight(playstate, styleweight * A);
	m_children.At(1).UpdateWeight(playstate, styleweight * B);
	m_children.At(2).UpdateWeight(playstate, styleweight * C);
	m_children.At(3).UpdateWeight(playstate, styleweight * D);
}

void scripting::TStyle::SetParams4AnimAndCenter(float x, float y) // FUNCTION: SHH 0x111b1fb0 // FUNCTION: SHH360 0x82800758
{
	x_4AnimAndCenter = MClamp(x, -1.0, 1.0);
	y_4AnimAndCenter = MClamp(y, -1.0, 1.0);
}

void scripting::TStyle::UpdateWeight4AnimAndCenter(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b2090 // FUNCTION: SHH360 0x82803540
{
	ASSERT(m_type == SEQ_STYLE_4ANIM_AND_CENTER || m_type == SEQ_STYLE_20ANIM_AND_CENTER || m_type == SEQ_STYLE_4ANIM_AND_CENTER_ADDITIVE);







	float yPos = y_4AnimAndCenter;
	float xPos = x_4AnimAndCenter;
	float yNeg = -y_4AnimAndCenter;
	float xNeg = -x_4AnimAndCenter;

	if (yPos < 0.0f)
		yPos = 0.0f;
	else
		yNeg = 0.0f;

	if (xPos < 0.0f)
		xPos = 0.0f;
	else
		xNeg = 0.0f;

	float center = FULL_WEIGHT - (yPos + xPos + yNeg + xNeg);

	m_children.At(0).UpdateWeight(playstate, styleweight * yPos);
	m_children.At(1).UpdateWeight(playstate, styleweight * xPos);
	m_children.At(2).UpdateWeight(playstate, styleweight * yNeg);
	m_children.At(3).UpdateWeight(playstate, styleweight * xNeg);
	m_children.At(4).UpdateWeight(playstate, styleweight * center);
}


void scripting::TStyle::SetParams5Anim(float x, float y) // FUNCTION: SHH 0x111b22b0 // FUNCTION: SHH360 0x828007c0
{
	x_5Anim = MClamp(x, -1.0, 1.0);
	y_5Anim = MClamp(y, -1.0, 1.0);
}

void scripting::TStyle::UpdateWeight5Anim(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b2390 // FUNCTION: SHH360 0x828037c0
{
	ASSERT(m_type == SEQ_STYLE_5ANIM);





	// The neutral pose is frame zero. Xbox interpolates in single precision.
#ifdef _XBOX
#define HALF_FRAME 0.5f
#define TOP_FRAME 1.0f
#define RIGHT_FRAME 2.0f
#define BOTTOM_FRAME 3.0f
#define LEFT_FRAME 4.0f
#else
#define HALF_FRAME 0.5
#define TOP_FRAME 1.0
#define RIGHT_FRAME 2.0
#define BOTTOM_FRAME 3.0
#define LEFT_FRAME 4.0
#endif

	float w = 0.0f;
	float t = 0.0f;


	float ax = MAbs(x_5Anim);
	float ay = MAbs(y_5Anim);



	if (ax == 0.0f && ay == 0.0f)
	{
	}
	else if (x_5Anim >= ay)
	{
		t = HALF_FRAME - y_5Anim * HALF_FRAME / ax;
		t += RIGHT_FRAME;
		w = ax;
	}
	else if (y_5Anim <= -ax)
	{
		t = HALF_FRAME - x_5Anim * HALF_FRAME / ay;
		t += BOTTOM_FRAME;
		w = ay;
	}
	else if (x_5Anim <= -ay)
	{
		t = y_5Anim * HALF_FRAME / ax + HALF_FRAME;
		t += LEFT_FRAME;
		w = ax;
	}
	else if (y_5Anim >= ax)
	{
		t = x_5Anim * HALF_FRAME / ay + HALF_FRAME;
		t += TOP_FRAME;
		w = ay;
	}
	// statement
	else
	{
		ASSERT(0);
	}



	t *= TTickTime::m_tickTime;
	m_children.At(0).UpdateWeight(playstate, styleweight);
	m_children.At(1).UpdateWeight(playstate, styleweight * w);
	m_children.At(1).SetTime(playstate, t);
}

void scripting::TStyle::SetNumberOfPoseFrames(int top, int right, int bottom, int left) // FUNCTION: SHH 0x111b2700 // FUNCTION: SHH360 0x82800828
{
	PosesCounts[0] = top; PosesCounts[1] = right;
	PosesCounts[2] = bottom; PosesCounts[3] = left;
}
void scripting::TStyle::SetParamsNAnim(float x, float y) // FUNCTION: SHH 0x111b2730 // FUNCTION: SHH360 0x82800840
{
	SetParams5Anim(x, y);
}

void scripting::TStyle::UpdateWeightNAnim(TAnimPlayState* playstate, float styleweight) // FUNCTION: SHH 0x111b2750 // STUB: SHH360 0x828045a0
{
	ASSERT(m_type == SEQ_STYLE_N_ANIM);




















	float w = 0.0f;
	float t = 0.0f;


	float ax = MAbs(x_5Anim);
	float ay = MAbs(y_5Anim);



	if (ax == 0.0f && ay == 0.0f)
	{
	}









	else if (x_5Anim >= ay)
	{

		t = (PosesCounts[1] - 1) * 0.5f * (2.0f - (y_5Anim / ax + 1.0f));

		t += PosesCounts[0];


		w = ax;
	}
	else if (y_5Anim <= -ax)
	{

		t = (PosesCounts[2] - 1) * 0.5f * (2.0f - (x_5Anim / ay + 1.0f));

		t += PosesCounts[0] + PosesCounts[1] - 1;


		w = ay;
	}



	else if (x_5Anim <= -ay)
	{

		t = (PosesCounts[3] - 1) * 0.5f * (y_5Anim / ax + 1.0f);

		t += PosesCounts[0] + PosesCounts[2] + PosesCounts[1] - 2;


		w = ax;
	}



	else if (y_5Anim >= ax)
	{



		t = (PosesCounts[0] - 1) * 0.5f * (x_5Anim / ay + 1.0f);
		t += 1.0f;
		w = ay;
	}
	else
		ASSERT(0);






























	t *= TTickTime::m_tickTime;
	t = MClamp(t, 0.0, MMin(GetLength(), m_children[1].GetLength()));
	m_children.At(0).UpdateWeight(playstate, styleweight);
	m_children.At(1).UpdateWeight(playstate, styleweight * w);

	m_children.At(1).SetTime(playstate, t);
}

void scripting::TStyle::SetParams8Anim(float angle, float throttle) // FUNCTION: SHH 0x111b2c00 // FUNCTION: SHH360 0x828008a8
{
	SetParams2Anim(throttle);
	SetParams4Anim(angle);
}

void scripting::TStyle::SetParams8AnimAndCenter(float x, float y, float throttle) // FUNCTION: SHH 0x111b2c20 // FUNCTION: SHH360 0x828008e0
{
	SetParams2Anim(throttle);
	SetParams4AnimAndCenter(x, y);
}

void scripting::TStyle::SetParams15Anim(float x, float aimX, float aimY) // FUNCTION: SHH 0x111b2c50 // FUNCTION: SHH360 0x82800970
{
	SetParams3Anim(x);
	SetParams5Anim(aimX, aimY);
}


void scripting::TStyle::SetParams20Anim(float angle, float x, float y) // FUNCTION: SHH 0x111b2c80 // FUNCTION: SHH360 0x82800a00
{
	SetParams4Anim(angle);
	SetParams5Anim(x, y);
}


void scripting::TStyle::SetParams20AnimAndCenter(float movex, float movey, float aimx, float aimy) // FUNCTION: SHH 0x111b2cb0 // FUNCTION: SHH360 0x82800a98
{
	SetParams4AnimAndCenter(movex, movey);
	SetParams5Anim(aimx, aimy);
}


void scripting::TStyle::SetParams40AnimAndCenter(float throttle, float movex, float movey, float aimx, float aimy) // FUNCTION: SHH 0x111b2ce0 // FUNCTION: SHH360 0x82800b50
{
	SetParams2Anim(throttle);
	SetParams4AnimAndCenter(movex, movey);
	SetParams5Anim(aimx, aimy);
}




// FUNCTION: SHH 0x111b4820 ??0TStyle@scripting@@QAE@ABU01@@Z // FUNCTION: SHH360 0x82808a48
// FUNCTION: SHH 0x111b5550 ??4TStyle@scripting@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x82805be0

// Explicit instantiations emitted by this unit.
// FUNCTION: SHH 0x111b4320 ?Clear@?$TArray@UTAnimRef@TStyle@scripting@@@@QAEXXZ // FUNCTION: SHH360 0x82803a50
template void TArray<scripting::TStyle::TAnimRef>::Clear();
// FUNCTION: SHH 0x111b43c0 ?Add@?$TArray@UTAnimRef@TStyle@scripting@@@@QAEHABUTAnimRef@TStyle@scripting@@@Z // FUNCTION: SHH360 0x828051e0
template int TArray<scripting::TStyle::TAnimRef>::Add(scripting::TStyle::TAnimRef const&);
// FUNCTION: SHH 0x111b4530 ?Reset@?$TArray@UTStyle@scripting@@@@QAEXXZ // FUNCTION: SHH360 0x828058f8
template void TArray<scripting::TStyle>::Reset();
// FUNCTION: SHH 0x111b45f0 ?Add@?$TArray@UTStyle@scripting@@@@QAEHABUTStyle@scripting@@@Z // FUNCTION: SHH360 0x82804ee8
template int TArray<scripting::TStyle>::Add(scripting::TStyle const&);
// FUNCTION: SHH 0x111b4900 ??0?$TArray@UTAnimRef@TStyle@scripting@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82805988
template TArray<scripting::TStyle::TAnimRef>::TArray(TArray<scripting::TStyle::TAnimRef> const&);
// FUNCTION: SHH 0x111b49d0 ?Expand@?$TArray@UTAnimRef@TStyle@scripting@@@@AAEXH@Z // FUNCTION: SHH360 0x82804fc8
template void TArray<scripting::TStyle::TAnimRef>::Expand(int);
// FUNCTION: SHH 0x111b4a70 ?MoveToNewBuffer@?$TArray@UTAnimRef@TStyle@scripting@@@@AAEXXZ // FUNCTION: SHH360 0x828049a8
template void TArray<scripting::TStyle::TAnimRef>::MoveToNewBuffer();
// FUNCTION: SHH 0x111b4b50 ??0?$TArray@UTStyle@scripting@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82808558
template TArray<scripting::TStyle>::TArray(TArray<scripting::TStyle> const&);
// FUNCTION: SHH 0x111b4c20 ?At@?$TArray@UTStyle@scripting@@@@QAEAAUTStyle@scripting@@H@Z // FUNCTION: SHH360 0x82800c60
template scripting::TStyle& TArray<scripting::TStyle>::At(int);
// FUNCTION: SHH 0x111b4d10 ?SetAllocLength@?$TArray@UTStyle@scripting@@@@QAEXH@Z // FUNCTION: SHH360 0x82805d40
template void TArray<scripting::TStyle>::SetAllocLength(int);
// FUNCTION: SHH 0x111b4e80 ?Expand@?$TArray@UTStyle@scripting@@@@AAEXH@Z // FUNCTION: SHH360 0x82800ce8
template void TArray<scripting::TStyle>::Expand(int);
// FUNCTION: SHH 0x111b4f20 ?MoveToNewBuffer@?$TArray@UTStyle@scripting@@@@AAEXXZ // FUNCTION: SHH360 0x82803a98
template void TArray<scripting::TStyle>::MoveToNewBuffer();
// FUNCTION: SHH 0x111b4fa0 ?Add@?$TArray@UTAnimRef@TStyle@scripting@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82805338
template void TArray<scripting::TStyle::TAnimRef>::Add(TArray<scripting::TStyle::TAnimRef> const&);
// FUNCTION: SHH 0x111b5030 ?SetAllocLength@?$TArray@UTAnimRef@TStyle@scripting@@@@QAEXH@Z // FUNCTION: SHH360 0x82804a60
template void TArray<scripting::TStyle::TAnimRef>::SetAllocLength(int);
// FUNCTION: SHH 0x111b5270 ?Allocate@?$TArray@UTAnimRef@TStyle@scripting@@@@CAPAUTAnimRef@TStyle@scripting@@H@Z // FUNCTION: SHH360 0x82800d90
template scripting::TStyle::TAnimRef* TArray<scripting::TStyle::TAnimRef>::Allocate(int);
// FUNCTION: SHH 0x111b52c0 ?Add@?$TArray@UTStyle@scripting@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82805e70
template void TArray<scripting::TStyle>::Add(TArray<scripting::TStyle> const&);
// FUNCTION: SHH 0x111b5350 ?Erase@?$TArray@UTStyle@scripting@@@@QAEXPAUTStyle@scripting@@0@Z // FUNCTION: SHH360 0x82805c70
template void TArray<scripting::TStyle>::Erase(scripting::TStyle*, scripting::TStyle*);
// FUNCTION: SHH 0x111b5440 ?Allocate@?$TArray@UTStyle@scripting@@@@CAPAUTStyle@scripting@@H@Z // FUNCTION: SHH360 0x82800dc0
template scripting::TStyle* TArray<scripting::TStyle>::Allocate(int);
// FUNCTION: SHH 0x111b5610 ??4?$TArray@UTAnimRef@TStyle@scripting@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x828053a8
template TArray<scripting::TStyle::TAnimRef>& TArray<scripting::TStyle::TAnimRef>::operator=(TArray<scripting::TStyle::TAnimRef> const&);
// FUNCTION: SHH 0x111b56f0 ?Erase@?$TArray@UTAnimRef@TStyle@scripting@@@@QAEXPAUTAnimRef@TStyle@scripting@@0@Z // FUNCTION: SHH360 0x82800f18
template void TArray<scripting::TStyle::TAnimRef>::Erase(scripting::TStyle::TAnimRef*, scripting::TStyle::TAnimRef*);
// FUNCTION: SHH 0x111b5800 ??$Add@PBUTAnimRef@TStyle@scripting@@@?$TArray@UTAnimRef@TStyle@scripting@@@@QAEXPBUTAnimRef@TStyle@scripting@@0@Z // FUNCTION: SHH360 0x828052f0
template void TArray<scripting::TStyle::TAnimRef>::Add<scripting::TStyle::TAnimRef const*>(scripting::TStyle::TAnimRef const*, scripting::TStyle::TAnimRef const*);
// FUNCTION: SHH 0x111b5840 ??4?$TArray@UTStyle@scripting@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x828059f8
template TArray<scripting::TStyle>& TArray<scripting::TStyle>::operator=(TArray<scripting::TStyle> const&);
// FUNCTION: SHH 0x111b5920 ??$Add@PBUTStyle@scripting@@@?$TArray@UTStyle@scripting@@@@QAEXPBUTStyle@scripting@@0@Z // FUNCTION: SHH360 0x82805070
template void TArray<scripting::TStyle>::Add<scripting::TStyle const*>(scripting::TStyle const*, scripting::TStyle const*);
// FUNCTION: SHH 0x111b5a20 ?Reset@?$TArray@UTAnimRef@TStyle@scripting@@@@QAEXXZ // FUNCTION: SHH360 0x82801020
template void TArray<scripting::TStyle::TAnimRef>::Reset();
// FUNCTION: SHH 0x111b5490 ??$UninitializedCopy@PAUTStyle@scripting@@PAU12@@opt@@YAXPAUTStyle@scripting@@00@Z // FUNCTION: SHH360 0x82800ec8
// FUNCTION: SHH 0x111b5960 ??$MoveOpt@PAUTStyle@scripting@@PAU12@@detail@opt@@YAXPAUTStyle@scripting@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x828050b0

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x82800c40 ?IsPtrType@?$type_utils@UTAnimRef@TStyle@scripting@@@@SA_NXZ
// FUNCTION: SHH360 0x82800c48 ?IsInGlobalHeap@?$type_utils@UTAnimRef@TStyle@scripting@@@@SA_NABUTAnimRef@TStyle@scripting@@@Z
// FUNCTION: SHH360 0x82800c50 ?IsPtrType@?$type_utils@UTStyle@scripting@@@@SA_NXZ
// FUNCTION: SHH360 0x82800c58 ?IsInGlobalHeap@?$type_utils@UTStyle@scripting@@@@SA_NABUTStyle@scripting@@@Z
// FUNCTION: SHH360 0x82800de8 ?Begin@?$TArray@UTAnimRef@TStyle@scripting@@@@QBAPBUTAnimRef@TStyle@scripting@@XZ
// FUNCTION: SHH360 0x82800df0 ?End@?$TArray@UTAnimRef@TStyle@scripting@@@@QBAPBUTAnimRef@TStyle@scripting@@XZ
// FUNCTION: SHH360 0x82800e10 ?Begin@?$TArray@UTStyle@scripting@@@@QBAPBUTStyle@scripting@@XZ
// FUNCTION: SHH360 0x82800e18 ?End@?$TArray@UTStyle@scripting@@@@QBAPBUTStyle@scripting@@XZ
// FUNCTION: SHH360 0x82800e30 ??$UninitializedCopyOpt@PAUTStyle@scripting@@PAU12@@detail@opt@@YAXPAUTStyle@scripting@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82800e80 ??$placement_new@UTAnimRef@TStyle@scripting@@U123@@@YAPAUTAnimRef@TStyle@scripting@@PAXABU012@@Z
// FUNCTION: SHH360 0x82800eb0 ??0TAnimRef@TStyle@scripting@@QAA@XZ
// FUNCTION: SHH360 0x82800ec0 ??A?$TArray@UTStyle@scripting@@@@QAAAAUTStyle@scripting@@H@Z
// FUNCTION: SHH360 0x82800fe0 ??$UninitializedCopyOpt@PAUTAnimRef@TStyle@scripting@@PAU123@@detail@opt@@YAXPAUTAnimRef@TStyle@scripting@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82801088 ??$MoveOpt@PAUTAnimRef@TStyle@scripting@@PAU123@@detail@opt@@YAXPAUTAnimRef@TStyle@scripting@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82803b28 ??$UninitializedCopy@PAUTAnimRef@TStyle@scripting@@PAU123@@opt@@YAXPAUTAnimRef@TStyle@scripting@@00@Z
// FUNCTION: SHH360 0x82803b70 ??$Move@PAUTAnimRef@TStyle@scripting@@PAU123@@opt@@YAXPAUTAnimRef@TStyle@scripting@@00@Z
// FUNCTION: SHH360 0x82804be0 ?Reserve@?$TArray@UTAnimRef@TStyle@scripting@@@@QAAXH@Z
// FUNCTION: SHH360 0x828052c0 ??$Move@PAUTStyle@scripting@@PAU12@@opt@@YAXPAUTStyle@scripting@@00@Z
// FUNCTION: SHH360 0x82805e58 ?Reserve@?$TArray@UTStyle@scripting@@@@QAAXH@Z
// FUNCTION: SHH360 0x82808b28 ??$placement_new@UTStyle@scripting@@U12@@@YAPAUTStyle@scripting@@PAXABU01@@Z
