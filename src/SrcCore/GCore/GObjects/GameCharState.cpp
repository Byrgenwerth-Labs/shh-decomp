// cwd-x360: SrcCore\GCore
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\StdBitField.h>
#else
#include "StdBitField.h"
#endif
#include "GameCharState.h"
#include "StdIDString.hpp"
#include "StdDynArray.hpp"
#include "StdTimer.h"
#include "../../GScriptCore/ScriptCharacter.h"
#ifdef _XBOX
#include "PC/StdMathMatrix_pc.hpp"
#endif
struct TIDString;
struct TProfiler;
// GLOBAL: SHH 0x11a9d1c3
bool g_bSTREAM;
#include "CharScriptImplement.h"
#include "ICharacter.h"
#include "StdSimple.h"
#include "TargetFinder.h"
#include "StdAssert.h"
void TCharState::SetTimerManager(TTimerManagerContext* pManager) // FUNCTION: SHH 0x10585670 // FUNCTION: SHH360 0x82579ba0
{
}



TCharState::~TCharState() // FUNCTION: SHH 0x10585680 // FUNCTION: SHH360 0x8257b990
{
	ClearAndDelete(dProfileScript);
}




int TCharState::Anim_GetFirstFrame(int slot) const // FUNCTION: SHH 0x105857c0 // FUNCTION: SHH360 0x8257a5c8
{
	return m_script->GetAnimFirstFrame(slot);
}

int TCharState::Anim_GetLastFrame(int slot) const // FUNCTION: SHH 0x10585810 // FUNCTION: SHH360 0x8257a620
{
	return m_script->GetAnimLastFrame(slot);
}

void TCharState::ExecuteScript(const TIDString& ScriptName, void* pData) // FUNCTION: SHH 0x10585870 // FUNCTION: SHH360 0x82579bb0
{
	m_script->Script_ExecuteScript(ScriptName, pData);
}


void TCharState::GetAnimTime(float& time) const // FUNCTION: SHH 0x105858a0 // FUNCTION: SHH360 0x8257a688
{
	time = m_script->GetAnimTime(0);
}

void TCharState::GetSequenceTime(float& time) const // FUNCTION: SHH 0x10585900 // FUNCTION: SHH360 0x82579bc8
{

	time = m_script->GetSequenceTime(0);
}

void TCharState::GetSequenceLength(float& time) const // FUNCTION: SHH 0x10585940 // FUNCTION: SHH360 0x82579bd8
{

	time = m_script->GetSequenceLength(0);
}











bool& ScriptFunc_GetStreamMode() // FUNCTION: SHH 0x10585980 // FUNCTION: SHH360 0x82579be8
{
	return g_bSTREAM;
}

void ScriptFunc_SetStreamMode(bool bTrue) // FUNCTION: SHH 0x10585990 // FUNCTION: SHH360 0x82579bf8
{
	g_bSTREAM = bTrue;
}








TCharState::TCharState(scripting::TScriptCharacter* charScript, TGMAnimMesh* pMesh, TCharScriptData* pScriptData, const TFileName& filename) // FUNCTION: SHH 0x105859a0 // FUNCTION: SHH360 0x8257ba10
	: profileSequence("<Sequence>"), profileAnim("<Anims>"), profileInterp("<Interpolate>"), m_idxCinematic(-1)
{
	m_script = charScript;
	pLocals = charScript;
	pInterpreter = charScript;
	m_pMesh = pMesh;
	m_iSeqTick = 0;
	m_iForceSkipTime = -1;
	m_iForceTweenTime = -1;
	m_iForceTweenAnimSpeed = -1.0f;
	pCurrentSequence = 0;
	pTransitioningTo = 0;
	pOldSequence = 0;
	m_pScriptData = pScriptData;
	m_runMode = 1;
	m_previewModeAnim.speed = 1.0f;
	m_previewModeAnim.loop = true;
	m_previewModeAnim.dstTick = 0;
	m_previewModeAnim.tweenTicks = 0.0f;
	m_previewModeAnim.tweenWeight = 0.5f;
	m_isForcedVelocity = false;
	m_bBuddyMode = false;
	m_bClearBuddyTransListHACK = false;
}


int TCharState::CacheSound(const TString& name) // FUNCTION: SHH 0x10585c90 // FUNCTION: SHH360 0x82579c08
{

	return 0;
}

unsigned int TCharState::PlaySound(int handle, float volume, const TVector* pSoundLocation, int loopCount, float range, int rampUpTicks, float pitch, float eventSoundRadius, unsigned int slot) // FUNCTION: SHH 0x10585ca0 // FUNCTION: SHH360 0x82579c10
{
	Log("TCharState_Game::PlaySound not implemented \n");



































	return -1;
}


unsigned int TCharState::PlaySoundUnattenuated(int handle, float volume, const TVector* pSoundLocation, int loopCount, float eventSoundRadius, unsigned int slot) // FUNCTION: SHH 0x10585d20 // FUNCTION: SHH360 0x82579c98
{
	Log("TCharState_Game::PlaySound not implemented \n");





























	return -1;
}










void TCharState::SetRunMode(unsigned int runMode) // FUNCTION: SHH 0x10585da0 // FUNCTION: SHH360 0x82579d20
{
















































}

void TCharState::PushRunMode(unsigned int runMode) // FUNCTION: SHH 0x10585db0 // FUNCTION: SHH360 0x82579d28
{
	if (runMode != m_runMode)
	{
		m_oldRunMode = m_runMode;
		SetRunMode(runMode);
	}

}

void TCharState::PopRunMode() // FUNCTION: SHH 0x10585df0 // FUNCTION: SHH360 0x82579d40
{
	SetRunMode(m_oldRunMode);
}

void TCharState::UpdatePreviewAnimState() // FUNCTION: SHH 0x10585e10 // FUNCTION: SHH360 0x82579d48
{
	m_pScriptData->pCharacter->Mtx_SetWorld(m_InitialMatrix, true);
	m_previewModeTime = 0;






}

void TCharState::SetPreviewModeAnim(short anim) // FUNCTION: SHH 0x10585e60 // FUNCTION: SHH360 0x82579d98
{
	m_previewModeAnim.anim = anim;
	if (m_runMode == 2)
		UpdatePreviewAnimState();
}


void TCharState::SearchTransOptions() // FUNCTION: SHH 0x10585e90 // FUNCTION: SHH360 0x8257aa90
{
	TArray<TAITrans>& dTrans = (m_bBuddyMode && m_pScriptData->pCharacter->IsAIControlled()) ? m_dBufferedBuddyAI : m_dBufferedAI;
	for (int i = 0; i < dTrans.Length(); ++i)
	{
		TAITrans& trans = dTrans.At(i);
		if (trans.pass)
		{
			if (!m_pScriptData->pCharacter->SpecialHandleTrans(trans))
				ExecuteTrans(trans);
			break;
		}
	}
}


void TCharState::ExecuteTrans(TAITrans& trans) // FUNCTION: SHH 0x10585f70 // FUNCTION: SHH360 0x82579df8
{
	ASSERTMSG(trans.homing.idTarget != m_pScriptData->pCharacter->GetID(), TString("Targeting Self - Tell Michel. trans.homing.idTarget=%i", trans.homing.idTarget));
	m_pScriptData->m_pTargetFinder->SetTarget(trans.homing.idTarget);
	m_pScriptData->m_pTargetHomer->LockOnTarget(trans.homing);
	m_script->ExecuteTransition(trans.pSequence, trans.tween, trans.skip, 0, 6, trans.tweenAnimSpeed, false, false);
	m_pScriptData->pCharacter->m_openLevel = trans.openLevel;
}















void TCharState::AcceptTrans(int index) // FUNCTION: SHH 0x10586100 // FUNCTION: SHH360 0x8257aba8
{
	TArray<TAITrans>& dTrans = m_bBuddyMode ? m_dBufferedBuddyAI : m_dBufferedAI;

	for (int i = 0; i < dTrans.Length(); ++i)
		dTrans.At(i).pass = false;

	dTrans.At(index).pass = true;
}

void TCharState::Update() // FUNCTION: SHH 0x10586190 // FUNCTION: SHH360 0x8257b1a8
{
	m_homingBones.Clear();
}

void TCharState::ClearBufferedTrans() // FUNCTION: SHH 0x105861b0 // FUNCTION: SHH360 0x8257b1f0
{
	m_dBufferedAI.Clear();

	if (m_bClearBuddyTransListHACK)
	{
		m_dBufferedBuddyAI.Clear();
		m_bClearBuddyTransListHACK = false;
	}
	else
	{
		m_bClearBuddyTransListHACK = true;
	}
}

void TCharState::ClearCurrentTransList() // FUNCTION: SHH 0x10586200 // FUNCTION: SHH360 0x8257b278
{
	if (m_bBuddyMode)
	{
		m_dBufferedBuddyAI.Clear();
	}
	else
	{
		m_dBufferedAI.Clear();
	}
}

unsigned int TCharState::GetCurrentStateId() const // FUNCTION: SHH 0x10586240 // FUNCTION: SHH360 0x8257acd0
{
	scripting::TScriptState* pState = m_script->GetCurrentState();
	if (pState)
		return pState->GetStateId();
	return 0;
}



bool TCharState::GetForcedVelocityDir(TVector& output, const TVector& attackZAxis, const TVector& incomingVelocity) // FUNCTION: SHH 0x105862b0 // FUNCTION: SHH360 0x8257a6c8
{
	if (!m_isForcedVelocity)
		SetForcedVelocityDir(0.0f, 0.0f, 1.0f);
	float speed = incomingVelocity.Length();
	if (speed < 1.0f)
		speed = 1.0f;
	if (m_forcedVelocity.x == 0.0f && m_forcedVelocity.y == 0.0f)
	{
		output = attackZAxis * speed;
		return true;
	}
	TMatrix4 m(true);
	m.rz = attackZAxis;
	m.ry = TVector(0.0f, 1.0f, 0.0f);
	m.rx = m.ry % m.rz;
	output = m * m_forcedVelocity;



	output.Normalize();
	output *= speed;
	return true;
}






















void TCharState::SetForcedVelocityDir(float x, float y, float z) // FUNCTION: SHH 0x105864d0 // The expanded TVector::Set needs byte verification. // FUNCTION: SHH360 0x82579f10
{
	m_isForcedVelocity = true;
	m_forcedVelocity.Set(x, y, z);
}

void TCharState::BeginProfiler(const char* name) // FUNCTION: SHH 0x10586520 // FUNCTION: SHH360 0x82579f28
{
	m_pScriptData->pCharacter->BeginScriptProfiler(name);
}

void TCharState::EndProfiler(const char* name) // FUNCTION: SHH 0x10586550 // FUNCTION: SHH360 0x82579f38
{
	m_pScriptData->pCharacter->EndScriptProfiler(name);
}


void TCharState::AddOrRemoveOverride(bool bAdd, bool bNewValue, scripting::TSequence* pSeq, TBitField<96> catsToChange) // FUNCTION: SHH 0x10586580 // FUNCTION: SHH360 0x8257bf80
{
	if (!pSeq)
		return;
	TIDString key = pCurrentSequence->GetIdsName();
	if (!m_categoryOverrides.Contains(key))
		m_categoryOverrides.Set(key, TCatOverrideEntry());
	TCatOverrideEntry entry;
	m_categoryOverrides.Get(key, entry);
	if (bAdd)
	{
		entry.m_inEffect.Set(catsToChange);
		if (bNewValue)
			entry.m_zeroOr1.Set(catsToChange);
		else
			entry.m_zeroOr1.Unset(catsToChange);
	}
	else
	{
		entry.m_inEffect.Unset(catsToChange);
	}
	m_categoryOverrides.Set(key, entry);
	m_curSeqCategoryWithOverrides = CategoryWithOverrides(pCurrentSequence);
}




void TCharState::AddCatOverrideToSeq(scripting::TSequence* seq, TBitField<96> cat) // FUNCTION: SHH 0x10586830 // The by-value category copy needs byte verification. // FUNCTION: SHH360 0x8257c140
{
	AddOrRemoveOverride(true, true, seq, cat);
}

void TCharState::RemoveCatOverrideFromSeq(scripting::TSequence* seq, TBitField<96> cat) // FUNCTION: SHH 0x10586880 // The by-value category copy needs byte verification. // FUNCTION: SHH360 0x8257c190
{
	AddOrRemoveOverride(true, false, seq, cat);
}

void TCharState::AddCatOverrideToSeq(scripting::TSequence* seq, unsigned int cat) // FUNCTION: SHH 0x105868d0 // The category constructor call needs byte verification. // FUNCTION: SHH360 0x8257c1e0
{
	AddOrRemoveOverride(true, true, seq, TBitField<96>(cat));
}

void TCharState::RemoveCatOverrideFromSeq(scripting::TSequence* seq, unsigned int cat) // FUNCTION: SHH 0x10586900 // The category constructor call needs byte verification. // FUNCTION: SHH360 0x8257c238
{
	AddOrRemoveOverride(false, false, seq, TBitField<96>(cat));
}

void TCharState::RemoveAllCatOverridesFrom(scripting::TSequence* seq) // FUNCTION: SHH 0x10586930 // FUNCTION: SHH360 0x8257c290
{
	TBitField<96> c;
	c.SetAll();
	AddOrRemoveOverride(false, false, seq, c);
}


TBitField<96> TCharState::CategoryWithOverrides(const scripting::TSequence* pSeqToExamine) const // FUNCTION: SHH 0x105869a0 // FUNCTION: SHH360 0x8257b300
{
	if (!pSeqToExamine)
		return TBitField<96>(0);
	TBitField<96> cat = pSeqToExamine->GetDefaultSequenceCategory();
	if (m_categoryOverrides.Contains(pSeqToExamine->GetIdsName()))
	{
		TCatOverrideEntry entry;
		m_categoryOverrides.Get(pSeqToExamine->GetIdsName(), entry);
		cat.SetBasedOnUsageMask(entry.m_inEffect, entry.m_zeroOr1);
	}
	return cat;
}












bool TCharState::IsCategory(const scripting::TSequence* pSeqToExamine, const TBitField<96>& inCats) const // FUNCTION: SHH 0x10586b80 // FUNCTION: SHH360 0x8257b468
{
	return CategoryWithOverrides(pSeqToExamine).IsSet(inCats);
}

bool TCharState::IsCategory(const scripting::TSequence* pSeqToExamine, unsigned int cat) const // FUNCTION: SHH 0x10586be0 // The category constructor call needs byte verification. // FUNCTION: SHH360 0x8257b4f0
{
	return IsCategory(pSeqToExamine, TBitField<96>(cat));
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x105871f0 ??0TCApplyBoneAnim@@QAE@XZ // FUNCTION: SHH360 0x82579ad8
// FUNCTION: SHH 0x10587660 ?Get@?$TMap@UTIDString@@UTCatOverrideEntry@TCharState@@@@QBE_NABUTIDString@@AAUTCatOverrideEntry@TCharState@@@Z // FUNCTION: SHH360 0x8257ae50
// FUNCTION: SHH 0x10587700 ?Set@?$TMap@UTIDString@@UTCatOverrideEntry@TCharState@@@@QAEXABUTIDString@@ABUTCatOverrideEntry@TCharState@@@Z // FUNCTION: SHH360 0x8257be38
// FUNCTION: SHH 0x10587170 ??1?$TMap@UTIDString@@UTCatOverrideEntry@TCharState@@@@QAE@XZ // FUNCTION: SHH360 0x8257b838
// FUNCTION: SHH 0x105871d0 ??1TCApplyBoneAnim@@QAE@XZ // FUNCTION: SHH360 0x82579ba8
// FUNCTION: SHH 0x10587270 ??0TCatOverrideEntry@TCharState@@QAE@XZ // FUNCTION: SHH360 0x8257ad28
// FUNCTION: SHH 0x10587c30 ??_G?$TArray@UTCatOverrideEntry@TCharState@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8257b0a8
// FUNCTION: SHH 0x10587c70 ??4TCatOverrideEntry@TCharState@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x8257a1c8
// FUNCTION: SHH 0x10587d10 ??_G?$TArray@UTAITrans@@@@UAEPAXI@Z // FUNCTION: SHH360 0x8257b0f8
// FUNCTION: SHH 0x10588060 ??0TCatOverrideEntry@TCharState@@QAE@ABU01@@Z // FUNCTION: SHH360 0x8257a2c8


// FUNCTION: SHH 0x10587330 ?FindItem@?$TArray@UTIDString@@@@QBE_NABUTIDString@@AAH@Z // FUNCTION: SHH360 0x8257a048
// FUNCTION: SHH 0x10587b10 ?Clear@?$TArray@F@@QAEXXZ // FUNCTION: SHH360 0x8257b060
// FUNCTION: SHH 0x10587b90 ??$ClearAndDelete@U?$TArray@PAUTProfiler@@@@@@YAXAAU?$TArray@PAUTProfiler@@@@@Z // FUNCTION: SHH360 0x8257b540

template bool TArray<TIDString>::FindItem(TIDString const&, int&)const ;
template void TArray<short>::Clear();
template void ClearAndDelete<TArray<TProfiler*> >(TArray<TProfiler*>&);

// FUNCTION: SHH 0x105877c0 ??0?$TArray@UTAITrans@@@@QAE@XZ // FUNCTION: SHH360 0x8257a150
template TArray<TAITrans>::TArray();
// FUNCTION: SHH 0x10587840 ??1?$TArray@UTAITrans@@@@UAE@XZ // FUNCTION: SHH360 0x8257af38
template TArray<TAITrans>::~TArray();
// FUNCTION: SHH 0x10587950 ?Clear@?$TArray@UTAITrans@@@@QAEXXZ // FUNCTION: SHH360 0x8257afb0
template void TArray<TAITrans>::Clear();
// FUNCTION: SHH 0x105879f0 ?OnHeapSwitch@?$TArray@UTAITrans@@@@UAEXXZ // FUNCTION: SHH360 0x8257a1a8
template void TArray<TAITrans>::OnHeapSwitch();
// FUNCTION: SHH 0x10587a30 ?OnHeapReset@?$TArray@UTAITrans@@@@UAEXXZ // FUNCTION: SHH360 0x8257aff8
template void TArray<TAITrans>::OnHeapReset();
// FUNCTION: SHH 0x10587f70 ?At@?$TArray@UTAITrans@@@@QAEAAUTAITrans@@H@Z // FUNCTION: SHH360 0x8257a238
template TAITrans& TArray<TAITrans>::At(int);

// FUNCTION: SHH 0x105872c0 ??0?$TMap@UTIDString@@UTCatOverrideEntry@TCharState@@@@QAE@XZ // FUNCTION: SHH360 0x8257b870
template TMap<TIDString, TCharState::TCatOverrideEntry>::TMap();
// FUNCTION: SHH 0x105873b0 ??0?$TArray@UTCatOverrideEntry@TCharState@@@@QAE@XZ // FUNCTION: SHH360 0x8257a0d8
template TArray<TCharState::TCatOverrideEntry>::TArray();
// FUNCTION: SHH 0x10587430 ??1?$TArray@UTCatOverrideEntry@TCharState@@@@UAE@XZ // FUNCTION: SHH360 0x8257ad70
template TArray<TCharState::TCatOverrideEntry>::~TArray();
// FUNCTION: SHH 0x10587540 ?OnHeapSwitch@?$TArray@UTCatOverrideEntry@TCharState@@@@UAEXXZ // FUNCTION: SHH360 0x8257a130
template void TArray<TCharState::TCatOverrideEntry>::OnHeapSwitch();
// FUNCTION: SHH 0x10587580 ?OnHeapReset@?$TArray@UTCatOverrideEntry@TCharState@@@@UAEXXZ // FUNCTION: SHH360 0x8257ade8
template void TArray<TCharState::TCatOverrideEntry>::OnHeapReset();
// FUNCTION: SHH 0x10587d50 ?Add@?$TArray@UTCatOverrideEntry@TCharState@@@@QAEHABUTCatOverrideEntry@TCharState@@@Z // FUNCTION: SHH360 0x8257bcc0
template int TArray<TCharState::TCatOverrideEntry>::Add(TCharState::TCatOverrideEntry const&);
// FUNCTION: SHH 0x105882e0 ?Expand@?$TArray@UTCatOverrideEntry@TCharState@@@@AAEXH@Z // FUNCTION: SHH360 0x8257b8e8
template void TArray<TCharState::TCatOverrideEntry>::Expand(int);
// FUNCTION: SHH 0x10588380 ?MoveToNewBuffer@?$TArray@UTCatOverrideEntry@TCharState@@@@AAEXXZ // FUNCTION: SHH360 0x8257b678
template void TArray<TCharState::TCatOverrideEntry>::MoveToNewBuffer();
// FUNCTION: SHH 0x10588400 ?SetAllocLength@?$TArray@UTCatOverrideEntry@TCharState@@@@QAEXH@Z // FUNCTION: SHH360 0x8257b718
template void TArray<TCharState::TCatOverrideEntry>::SetAllocLength(int);
// FUNCTION: SHH 0x105886b0 ?Erase@?$TArray@UTCatOverrideEntry@TCharState@@@@QAEXPAUTCatOverrideEntry@TCharState@@0@Z // FUNCTION: SHH360 0x8257a8e8
template void TArray<TCharState::TCatOverrideEntry>::Erase(TCharState::TCatOverrideEntry*, TCharState::TCatOverrideEntry*);

// FUNCTION: SHH 0x10588100 ?At@?$TArray@UTCatOverrideEntry@TCharState@@@@QAEAAUTCatOverrideEntry@TCharState@@H@Z // FUNCTION: SHH360 0x8257a318
// FUNCTION: SHH 0x105881f0 ?At@?$TArray@UTCatOverrideEntry@TCharState@@@@QBEABUTCatOverrideEntry@TCharState@@H@Z // FUNCTION: SHH360 0x8257a3a8
// FUNCTION: SHH 0x105885a0 ?Allocate@?$TArray@UTCatOverrideEntry@TCharState@@@@CAPAUTCatOverrideEntry@TCharState@@H@Z // Needs emission from a caller with access to the protected entry type. // FUNCTION: SHH360 0x8257a448

// FUNCTION: SHH 0x105885f0 ??$UninitializedCopy@PAUTCatOverrideEntry@TCharState@@PAU12@@opt@@YAXPAUTCatOverrideEntry@TCharState@@00@Z // FUNCTION: SHH360 0x8257b148
// FUNCTION: SHH 0x105887b0 ??$Move@PAUTCatOverrideEntry@TCharState@@PAU12@@opt@@YAXPAUTCatOverrideEntry@TCharState@@00@Z // FUNCTION: SHH360 0x8257b178
// FUNCTION: SHH 0x10588870 ??$placement_new@UTCatOverrideEntry@TCharState@@U12@@@YAPAUTCatOverrideEntry@TCharState@@PAXABU01@@Z // FUNCTION: SHH360 0x8257a478

// FUNCTION: SHH360 0x82579b38 ?GetDuration@TAnimFrameManager@scripting@@QBAMXZ
// FUNCTION: SHH360 0x82579b40 ?GetFirstAnimFrame@TSequence@scripting@@QBAHXZ
// FUNCTION: SHH360 0x82579b78 ?GetStateId@TScriptState@scripting@@QBAIXZ
// FUNCTION: SHH360 0x82579b80 ?GetSequenceTime@TScriptCharacter@scripting@@QBAMH@Z
// FUNCTION: SHH360 0x82579b90 ?GetSequenceLength@TScriptCharacter@scripting@@QBAMH@Z
// FUNCTION: SHH360 0x82579f48 ?Set@?$TBitField@$0GA@@@QAAXABU1@@Z
// FUNCTION: SHH360 0x82579f80 ?SetAll@?$TBitField@$0GA@@@QAAXXZ
// FUNCTION: SHH360 0x8257a010 ?Unset@?$TBitField@$0GA@@@QAAXABU1@@Z
// FUNCTION: SHH360 0x8257a208 ?Begin@?$TArray@UTCatOverrideEntry@TCharState@@@@QAAPAUTCatOverrideEntry@TCharState@@XZ
// FUNCTION: SHH360 0x8257a210 ?Begin@?$TArray@UTAITrans@@@@QAAPAUTAITrans@@XZ
// FUNCTION: SHH360 0x8257a218 ?End@?$TArray@UTAITrans@@@@QAAPAUTAITrans@@XZ
// FUNCTION: SHH360 0x8257a300 ?IsPtrType@?$type_utils@UTCatOverrideEntry@TCharState@@@@SA_NXZ
// FUNCTION: SHH360 0x8257a308 ?IsInGlobalHeap@?$type_utils@UTCatOverrideEntry@TCharState@@@@SA_NABUTCatOverrideEntry@TCharState@@@Z
// FUNCTION: SHH360 0x8257a310 ?Length@?$TArray@UTCatOverrideEntry@TCharState@@@@QBAHXZ
// FUNCTION: SHH360 0x8257a438 ??$DestroyOpt@PAUTCatOverrideEntry@TCharState@@@detail@opt@@YAXPAUTCatOverrideEntry@TCharState@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8257a440 ??$DestroyOpt@PAUTAITrans@@@detail@opt@@YAXPAUTAITrans@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8257a4c0 ?GetLastAnimFrame@TSequence@scripting@@QBAHXZ
// FUNCTION: SHH360 0x8257a508 ?GetAnimFirstFrame@TScriptCharacter@scripting@@QBAHH@Z
// FUNCTION: SHH360 0x8257a560 ?GetAnimLastFrame@TScriptCharacter@scripting@@QBAHH@Z
// FUNCTION: SHH360 0x8257a870 ?Contains@?$TMap@UTIDString@@UTCatOverrideEntry@TCharState@@@@QBA_NABUTIDString@@@Z
// FUNCTION: SHH360 0x8257a8a8 ?End@?$TArray@UTCatOverrideEntry@TCharState@@@@QAAPAUTCatOverrideEntry@TCharState@@XZ
// FUNCTION: SHH360 0x8257a8c8 ??A?$TArray@UTCatOverrideEntry@TCharState@@@@QAAAAUTCatOverrideEntry@TCharState@@H@Z
// FUNCTION: SHH360 0x8257a8d0 ??A?$TArray@UTCatOverrideEntry@TCharState@@@@QBAABUTCatOverrideEntry@TCharState@@H@Z
// FUNCTION: SHH360 0x8257a8d8 ??$Destroy@PAUTCatOverrideEntry@TCharState@@@opt@@YAXPAUTCatOverrideEntry@TCharState@@0@Z
// FUNCTION: SHH360 0x8257a8e0 ??$Destroy@PAUTAITrans@@@opt@@YAXPAUTAITrans@@0@Z
// FUNCTION: SHH360 0x8257a9d0 ??$UninitializedCopyOpt@PAUTCatOverrideEntry@TCharState@@PAU12@@detail@opt@@YAXPAUTCatOverrideEntry@TCharState@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x8257aa30 ??$MoveOpt@PAUTCatOverrideEntry@TCharState@@PAU12@@detail@opt@@YAXPAUTCatOverrideEntry@TCharState@@00U?$IsPODTag@$0A@@01@@Z

#ifdef _XBOX
// FUNCTION: SHH360 0x8257a200 ?Data@?$TArray@UTIDString@@@@QBAPBUTIDString@@XZ
template TIDString const* TArray<TIDString>::Data() const;
// FUNCTION: SHH360 0x8257a8a0 ??A?$TArray@UTAITrans@@@@QAAAAUTAITrans@@H@Z
template TAITrans& TArray<TAITrans>::operator[](int);
#endif
