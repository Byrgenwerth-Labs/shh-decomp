#ifndef TCINE_EVENTS_H
#define TCINE_EVENTS_H

#include "TCine_EventsDef.h"
#include "TPropertyDef.h"
#include "TFactory.h"
#include "StdDynArray.hpp"
#include "StdHash.h"
#include "../IInstancePtr.hpp"
#include "StdColor.h"
#include "IObject.h"
template <class T>
struct TCineEventPool
{
	enum { PoolChunkSize = 32 };

public:
	static T* Alloc()
	{
		return new T;
	}

private:
	static T* m_pCurrentPool;
	static int m_totalNumAllocated;
	static int m_numAllocated;
};

enum CINE_UPDATEMODE
{
	CINE_UPDATEMODE_FREE = 0,
	CINE_UPDATEMODE_RELATIVE = 1,
	CINE_UPDATEMODE_LOCKED = 2,
	CINE_UPDATEMODE_COUNT = 3
};
#include "IEnabler.h"
struct IEnabler;
struct IEntity;
struct IObject;
struct TCinematic;














struct TCine_EventRoot : public CINE_EVENT_BASE(TCine_EventRoot, TCine_Event)
{
	RTTI_DECLARE(TCine_EventRoot, TCine_Event) // FUNCTION: SHH 0x1077ff00 // FUNCTION: SHH 0x1077e9b0 // FUNCTION: SHH 0x1077ff30 // FUNCTION: SHH 0x1077ff60 // FUNCTION: SHH360 0x826da118 // FUNCTION: SHH360 0x826da150 // FUNCTION: SHH360 0x826da1e0 // FUNCTION: SHH360 0x826da088
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_EventRoot, TCine_Event) // FUNCTION: SHH 0x1077ff80
#endif
};














struct TCine_Interp : public CINE_EVENT_BASE(TCine_Interp, TCine_EventRoot)
{

	RTTI_DECLARE(TCine_Interp, TCine_EventRoot) // FUNCTION: SHH 0x1077fd00 // FUNCTION: SHH 0x1077ee90 // FUNCTION: SHH 0x1077fd30 // FUNCTION: SHH 0x1077fd60 // FUNCTION: SHH360 0x826dd100 // FUNCTION: SHH360 0x826dd138 // FUNCTION: SHH360 0x826dd1c8 // FUNCTION: SHH360 0x826dd0e8


	TCine_Interp() : m_fTimeInterp(0.0f), m_bHoldToNextEvent(false) {} // FUNCTION: SHH360 0x826dd0a0
	TCine_Interp(const TCine_Interp& aInterp) : CINE_EVENT_BASE(TCine_Interp, TCine_EventRoot)(aInterp) { m_fTimeInterp = aInterp.m_fTimeInterp; m_bHoldToNextEvent = aInterp.m_bHoldToNextEvent; } // FUNCTION: SHH360 0x826dd498
	virtual bool IsInterpolatedEvent() { return true; } // FUNCTION: SHH 0x1077edb0 // FUNCTION: SHH360 0x826dd0f8
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:489
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:504
	static const char* GetModeDesc(CINE_UPDATEMODE nMode); // tcine_events.cpp:515
	float m_fTimeInterp; /* +0x020 */
	bool m_bHoldToNextEvent; /* +0x024 */
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_Interp, TCine_EventRoot) // FUNCTION: SHH 0x1077fd80
	virtual void Prop_Serialize();
#endif
};








struct TCine_Phase : public CINE_EVENT_BASE(TCine_Phase, TCine_EventRoot)
{

	RTTI_DECLARE(TCine_Phase, TCine_EventRoot) // FUNCTION: SHH 0x107851c0 // FUNCTION: SHH 0x10784cd0 // FUNCTION: SHH 0x107851f0 // FUNCTION: SHH 0x10785220 // FUNCTION: SHH360 0x826da308 // FUNCTION: SHH360 0x826da340 // FUNCTION: SHH360 0x826da3d0 // FUNCTION: SHH360 0x826da2b8


	TCine_Phase() {} // FUNCTION: SHH360 0x826da268
	TCine_Phase(const TCine_Phase& aPhase) : CINE_EVENT_BASE(TCine_Phase, TCine_EventRoot)(aPhase) {  } // FUNCTION: SHH360 0x826e5ca8
	virtual bool IsPhaseEvent() { return true; } // FUNCTION: SHH 0x10784bf0 // FUNCTION: SHH360 0x826da2c8
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_Phase, TCine_EventRoot) // FUNCTION: SHH 0x10785240
#endif
};
struct TCine_Instant : public CINE_EVENT_BASE(TCine_Instant, TCine_EventRoot)
{

	RTTI_DECLARE(TCine_Instant, TCine_EventRoot) // FUNCTION: SHH 0x107838a0 // FUNCTION: SHH 0x1077e920 // FUNCTION: SHH 0x107838d0 // FUNCTION: SHH 0x10783900 // FUNCTION: SHH360 0x826da510 // FUNCTION: SHH360 0x826da548 // FUNCTION: SHH360 0x826da5d8 // FUNCTION: SHH360 0x826da4a0


	TCine_Instant() {} // FUNCTION: SHH360 0x826da450
	TCine_Instant(const TCine_Instant& aInstant) : CINE_EVENT_BASE(TCine_Instant, TCine_EventRoot)(aInstant) {  } // FUNCTION: SHH360 0x826da610
	virtual bool IsInstantEvent() { return true; } // FUNCTION: SHH 0x1077e7f0 // FUNCTION: SHH360 0x826da4b0
	virtual TRGB GetColor() { return TRGB(1.0f, 1.0f, 0.0f); } // FUNCTION: SHH 0x1077e800 // FUNCTION: SHH360 0x826da4b8
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_Instant, TCine_EventRoot) // FUNCTION: SHH 0x10783920
#endif
};
struct TCine_Position : public CINE_EVENT_BASE(TCine_Position, TCine_Interp), public TCineEventPool<TCine_Position>
{

	RTTI_DECLARE(TCine_Position, TCine_Interp) // FUNCTION: SHH 0x1077f3f0 // FUNCTION: SHH 0x1077f420 // FUNCTION: SHH 0x1077f4c0 // FUNCTION: SHH 0x1077f4f0 // FUNCTION: SHH360 0x826dd330 // FUNCTION: SHH360 0x826dd368 // FUNCTION: SHH360 0x826dd3f8 // FUNCTION: SHH360 0x826dd2a8



	TCine_Position() { m_vPosition.Set(0.0f, 0.0f, 0.0f); m_fContinuity = 0.0f; m_nUpdateMode = CINE_UPDATEMODE_LOCKED; } // FUNCTION: SHH 0x1077f340 // FUNCTION: SHH360 0x826dd248
	TCine_Position(const TCine_Position& aPosition) : CINE_EVENT_BASE(TCine_Position, TCine_Interp)(aPosition) { m_vPosition = aPosition.m_vPosition; m_fContinuity = aPosition.m_fContinuity; m_nUpdateMode = aPosition.m_nUpdateMode; } // FUNCTION: SHH 0x1077f5d0 // FUNCTION: SHH360 0x826dd4f8

	virtual TCine_Event* Duplicate() { return new TCine_Position(*this); } // FUNCTION: SHH 0x1077f530 // FUNCTION: SHH360 0x826dd5a0
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:560

	virtual int GetEventType() { return 1001; } // FUNCTION: SHH 0x1077f670 // FUNCTION: SHH360 0x826dd2b8
	virtual TRGB GetColor() { return TRGB(1.0f, 0.0f, 0.0f); } // FUNCTION: SHH 0x1077f690 // FUNCTION: SHH360 0x826dd2c0
	virtual TString GetDescription() { return TString("Position"); } // FUNCTION: SHH 0x1077f6e0 // FUNCTION: SHH360 0x826dd2e0
	virtual TString GetValue(); // override, tcine_events.cpp:595
	virtual bool IsJoggable() { return true; } // FUNCTION: SHH 0x1077f720 // FUNCTION: SHH360 0x826dd318
	virtual TVector GetPosition() { return m_vPosition; } // FUNCTION: SHH 0x1077f730 // FUNCTION: SHH360 0x826dd430
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:600
	TVector m_vPosition; /* +0x030 */ // check alignment
	float m_fContinuity; /* +0x040 */
	unsigned int m_nUpdateMode; /* +0x044 */
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_Position, TCine_Interp) // FUNCTION: SHH 0x1077f510
	virtual void Prop_Serialize();
#endif
};






struct TCine_Orientation : public CINE_EVENT_BASE(TCine_Orientation, TCine_Interp)
{

	RTTI_DECLARE(TCine_Orientation, TCine_Interp) // FUNCTION: SHH 0x10781040 // FUNCTION: SHH 0x10780cc0 // FUNCTION: SHH 0x10781070 // FUNCTION: SHH 0x107810a0 // FUNCTION: SHH360 0x826dd748 // FUNCTION: SHH360 0x826dd780 // FUNCTION: SHH360 0x826dd810 // FUNCTION: SHH360 0x826dd660



	TCine_Orientation() {} // FUNCTION: SHH360 0x826dd608

	virtual int GetEventType() { return 0; } // FUNCTION: SHH 0x107810e0 // FUNCTION: SHH360 0x826dd670
	virtual TRGB GetColor() { return TRGB(0.0f, 0.0f, 1.0f); } // FUNCTION: SHH 0x10780b90 // FUNCTION: SHH360 0x826dd678
	virtual bool IsJoggable() { return true; } // FUNCTION: SHH 0x10780be0 // FUNCTION: SHH360 0x826dd698
	virtual TVector GetOrientation() { return TVector(0.0f, 0.0f, 0.0f); } // FUNCTION: SHH 0x107810f0 // FUNCTION: SHH360 0x826dd848
	virtual TString GetDescription() { return TString(""); } // FUNCTION: SHH 0x10781140 // FUNCTION: SHH360 0x826dd6a0
	virtual TString GetValue() { return TString(""); } // FUNCTION: SHH 0x10781180 // FUNCTION: SHH360 0x826dd6d8
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_Orientation, TCine_Interp) // FUNCTION: SHH 0x107810c0
#endif
};
struct TCine_Rotation : public CINE_EVENT_BASE(TCine_Rotation, TCine_Orientation), public TCineEventPool<TCine_Rotation>
{

	RTTI_DECLARE(TCine_Rotation, TCine_Orientation) // FUNCTION: SHH 0x10780bf0 // FUNCTION: SHH 0x10780c20 // FUNCTION: SHH 0x10780d60 // FUNCTION: SHH 0x10780d90 // FUNCTION: SHH360 0x826dd960 // FUNCTION: SHH360 0x826dd998 // FUNCTION: SHH360 0x826dda28 // FUNCTION: SHH360 0x826dd900



	TCine_Rotation() { m_vRotation.Zero(); m_nUpdateMode = CINE_UPDATEMODE_LOCKED; } // FUNCTION: SHH 0x10780af0 // FUNCTION: SHH360 0x826dd8a8
	TCine_Rotation(const TCine_Rotation& aCineRotation) : CINE_EVENT_BASE(TCine_Rotation, TCine_Orientation)(aCineRotation) { m_vRotation = aCineRotation.m_vRotation; m_nUpdateMode = CINE_UPDATEMODE_LOCKED; } // FUNCTION: SHH360 0x826e4620

	virtual TCine_Event* Duplicate() { return new TCine_Rotation(*this); } // FUNCTION: SHH 0x10780dd0 // FUNCTION: SHH360 0x826e46c0
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:662

	virtual int GetEventType() { return 1002; } // FUNCTION: SHH 0x10780ed0 // FUNCTION: SHH360 0x826dd910
	virtual TString GetDescription() { return TString("Rotation"); } // FUNCTION: SHH 0x10780ef0 // FUNCTION: SHH360 0x826dd918
	virtual TString GetValue(); // override, tcine_events.cpp:643
	virtual TVector GetOrientation() { return m_vRotation; } // FUNCTION: SHH 0x10780f30 // FUNCTION: SHH360 0x826dda60
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:648
	TVector m_vRotation; /* +0x030 */ // check alignment
	unsigned int m_nUpdateMode; /* +0x040 */
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_Rotation, TCine_Orientation) // FUNCTION: SHH 0x10780db0
	virtual void Prop_Serialize();
#endif
};






struct TCine_LocalRotation : public CINE_EVENT_BASE(TCine_LocalRotation, TCine_Orientation), public TCineEventPool<TCine_LocalRotation>
{

	RTTI_DECLARE(TCine_LocalRotation, TCine_Orientation) // FUNCTION: SHH 0x107819f0 // FUNCTION: SHH 0x10781a20 // FUNCTION: SHH 0x10781ac0 // FUNCTION: SHH 0x10781af0 // FUNCTION: SHH360 0x826ddc10 // FUNCTION: SHH360 0x826ddc48 // FUNCTION: SHH360 0x826ddcd8 // FUNCTION: SHH360 0x826ddb90



	TCine_LocalRotation() { m_vRotation.Zero(); } // FUNCTION: SHH 0x10781960 // FUNCTION: SHH360 0x826ddb40
	TCine_LocalRotation(const TCine_LocalRotation& aCineRotation) : CINE_EVENT_BASE(TCine_LocalRotation, TCine_Orientation)(aCineRotation) { m_vRotation = aCineRotation.m_vRotation; } // FUNCTION: SHH360 0x826ddd78

	virtual TCine_Event* Duplicate() { return new TCine_LocalRotation(*this); } // FUNCTION: SHH 0x10781b30 // FUNCTION: SHH360 0x826dde10
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:719

	virtual int GetEventType() { return 1009; } // FUNCTION: SHH 0x10781c20 // FUNCTION: SHH360 0x826ddba0
	virtual TRGB GetColor() { return TRGB(0.0f, 0.5f, 0.5f); } // FUNCTION: SHH 0x10781c40 // FUNCTION: SHH360 0x826ddba8
	virtual TString GetDescription() { return TString("Local Rotation"); } // FUNCTION: SHH 0x10781c90 // FUNCTION: SHH360 0x826ddbc8
	virtual TString GetValue(); // override, tcine_events.cpp:700
	virtual TVector GetOrientation() { return m_vRotation; } // FUNCTION: SHH 0x10781cd0 // FUNCTION: SHH360 0x826ddd10
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:705
	TVector m_vRotation; /* +0x030 */ // check alignment
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_LocalRotation, TCine_Orientation) // FUNCTION: SHH 0x10781b10
	virtual void Prop_Serialize();
#endif
};






struct TCine_LookAt : public CINE_EVENT_BASE(TCine_LookAt, TCine_Orientation), public TCineEventPool<TCine_LookAt>
{

	RTTI_DECLARE(TCine_LookAt, TCine_Orientation) // FUNCTION: SHH 0x107822a0 // FUNCTION: SHH 0x107822d0 // FUNCTION: SHH 0x10782370 // FUNCTION: SHH 0x107823a0 // FUNCTION: SHH360 0x826ddf18 // FUNCTION: SHH360 0x826ddf50 // FUNCTION: SHH360 0x826ddfe0 // FUNCTION: SHH360 0x826ddec8



	TCine_LookAt() { m_pLookAtObject = 0; } // FUNCTION: SHH 0x107821c0 // FUNCTION: SHH360 0x826dde78
	TCine_LookAt(const TCine_LookAt& aCineLookAt) : CINE_EVENT_BASE(TCine_LookAt, TCine_Orientation)(aCineLookAt) { m_pLookAtObject = aCineLookAt.m_pLookAtObject; } // FUNCTION: SHH 0x10782480 // FUNCTION: SHH360 0x826de028

	virtual TCine_Event* Duplicate() { return new TCine_LookAt(*this); } // FUNCTION: SHH 0x107823e0 // FUNCTION: SHH360 0x826de0b0
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:741
	virtual void UpdateRefLinks(THash<unsigned char *>& aRefLinkHash, unsigned int nRefType); // override, tcine_events.cpp:762
	virtual bool IsRef(unsigned char* nRef, unsigned int nRefType); // override, tcine_events.cpp:777
	virtual void UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, unsigned int nRefType); // override, tcine_events.cpp:790
	virtual void AccumulateRef(TArray<unsigned char *>& aRefArray, unsigned int nRefType); // override, tcine_events.cpp:806
	virtual int GetEventType() { return 1005; } // FUNCTION: SHH 0x10782500 // FUNCTION: SHH360 0x826dded8
	virtual TString GetDescription() { return TString("LookAt"); } // FUNCTION: SHH 0x10782520 // FUNCTION: SHH360 0x826ddee0
	virtual TString GetValue(); // override, tcine_events.cpp:816
	virtual TVector GetOrientation(); // override, tcine_events.cpp:829
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:835
	IInstancePtr<IObject> m_pLookAtObject; /* +0x028 */
	bool m_bObjectPointerContainsID; /* +0x02C */
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_LookAt, TCine_Orientation) // FUNCTION: SHH 0x107823c0
	virtual void Prop_Serialize();
#endif
};







struct TCine_Scale : public CINE_EVENT_BASE(TCine_Scale, TCine_Interp), public TCineEventPool<TCine_Scale>
{

	RTTI_DECLARE(TCine_Scale, TCine_Interp) // FUNCTION: SHH 0x10782b30 // FUNCTION: SHH 0x10782b60 // FUNCTION: SHH 0x10782c00 // FUNCTION: SHH 0x10782c30 // FUNCTION: SHH360 0x826de2c0 // FUNCTION: SHH360 0x826de2f8 // FUNCTION: SHH360 0x826de388 // FUNCTION: SHH360 0x826de238



	TCine_Scale() { m_vScale.Set(1.0f, 1.0f, 1.0f); } // FUNCTION: SHH 0x10782aa0 // FUNCTION: SHH360 0x826de1e0
	TCine_Scale(const TCine_Scale& aScale) : CINE_EVENT_BASE(TCine_Scale, TCine_Interp)(aScale) { m_vScale = aScale.m_vScale; } // FUNCTION: SHH360 0x826de428

	virtual TCine_Event* Duplicate() { return new TCine_Scale(*this); } // FUNCTION: SHH 0x10782c70 // FUNCTION: SHH360 0x826de4c0
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:855

	virtual int GetEventType() { return 1008; } // FUNCTION: SHH 0x10782d60 // FUNCTION: SHH360 0x826de248
	virtual TRGB GetColor() { return TRGB(0.5f, 0.0f, 0.5f); } // FUNCTION: SHH 0x10782d80 // FUNCTION: SHH360 0x826de250
	virtual TString GetDescription() { return TString("Scale"); } // FUNCTION: SHH 0x10782dd0 // FUNCTION: SHH360 0x826de270
	virtual TString GetValue(); // override, tcine_events.cpp:869
	virtual bool IsJoggable() { return true; } // FUNCTION: SHH 0x10782e10 // FUNCTION: SHH360 0x826de2a8
	virtual TVector GetScale() { return m_vScale; } // FUNCTION: SHH 0x10782e20 // FUNCTION: SHH360 0x826de3c0
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:874
	TVector m_vScale; /* +0x030 */ // check alignment
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_Scale, TCine_Interp) // FUNCTION: SHH 0x10782c50
	virtual void Prop_Serialize();
#endif
};






struct TCine_Trigger : public CINE_EVENT_BASE(TCine_Trigger, TCine_Instant), public TCineEventPool<TCine_Trigger>
{

	RTTI_DECLARE(TCine_Trigger, TCine_Instant) // FUNCTION: SHH 0x10783440 // FUNCTION: SHH 0x10783470 // FUNCTION: SHH 0x10783510 // FUNCTION: SHH 0x10783540 // FUNCTION: SHH360 0x826e5a28 // FUNCTION: SHH360 0x826e5a60 // FUNCTION: SHH360 0x826e5af0 // FUNCTION: SHH360 0x826e59d8



	TCine_Trigger() { m_bUntrigger = false; m_bDontTriggerWhenSkipping = false; m_bUntriggerAtEndOfCutscene = false; } // FUNCTION: SHH 0x10783390 // FUNCTION: SHH360 0x826e5948
	TCine_Trigger(const TCine_Trigger& aCineTrigger) : CINE_EVENT_BASE(TCine_Trigger, TCine_Instant)(aCineTrigger) { m_dTriggerObjects = aCineTrigger.m_dTriggerObjects; m_bUntrigger = aCineTrigger.m_bUntrigger; m_bDontTriggerWhenSkipping = aCineTrigger.m_bDontTriggerWhenSkipping; m_bUntriggerAtEndOfCutscene = aCineTrigger.m_bUntriggerAtEndOfCutscene; } // FUNCTION: SHH 0x10783620 // FUNCTION: SHH360 0x826e8968

	virtual TCine_Event* Duplicate() { return new TCine_Trigger(*this); } // FUNCTION: SHH 0x10783580 // FUNCTION: SHH360 0x826e8a28
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:905
	virtual void UpdateRefLinks(THash<unsigned char *>& aRefLinkHash, unsigned int nRefType); // override, tcine_events.cpp:972
	virtual bool IsRef(unsigned char* nRef, unsigned int nRefType); // override, tcine_events.cpp:1009
	virtual void UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, unsigned int nRefType); // override, tcine_events.cpp:1030
	virtual void AccumulateRef(TArray<unsigned char *>& aRefArray, unsigned int nRefType); // override, tcine_events.cpp:1056
	virtual int GetEventType() { return 20001; } // FUNCTION: SHH 0x10783700 // FUNCTION: SHH360 0x826e59e8
	virtual TString GetDescription() { return TString("Trigger"); } // FUNCTION: SHH 0x10783720 // FUNCTION: SHH360 0x826e59f0
	virtual TString GetValue(); // override, tcine_events.cpp:1069
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime); // override, tcine_events.cpp:1085
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:1122
	TArray<IInstancePtr<IObject> > m_dTriggerObjects; /* +0x020 */
	bool m_bObjectArrayContainsIDs; /* +0x040 */
	bool m_bUntrigger; /* +0x041 */
	bool m_bDontTriggerWhenSkipping; /* +0x042 */
	bool m_bUntriggerAtEndOfCutscene; /* +0x043 */
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_Trigger, TCine_Instant) // FUNCTION: SHH 0x10783560
	virtual void Prop_Serialize();
#endif
};






struct TCine_SequenceTrigger : public CINE_EVENT_BASE(TCine_SequenceTrigger, TCine_Instant), public TCineEventPool<TCine_SequenceTrigger>
{

	RTTI_DECLARE(TCine_SequenceTrigger, TCine_Instant) // FUNCTION: SHH 0x107842b0 // FUNCTION: SHH 0x107842e0 // FUNCTION: SHH 0x10784380 // FUNCTION: SHH 0x107843b0 // FUNCTION: SHH360 0x826da900 // FUNCTION: SHH360 0x826da938 // FUNCTION: SHH360 0x826da9c8 // FUNCTION: SHH360 0x826da8b0



	TCine_SequenceTrigger() { m_pTriggerObject = 0; m_strSequenceName.Set(""); m_bRelative = false; } // FUNCTION: SHH 0x10784190 // FUNCTION: SHH360 0x826da830
	TCine_SequenceTrigger(const TCine_SequenceTrigger& aCineTrigger) : CINE_EVENT_BASE(TCine_SequenceTrigger, TCine_Instant)(aCineTrigger) { m_pTriggerObject = aCineTrigger.m_pTriggerObject; m_strSequenceName = aCineTrigger.m_strSequenceName; } // FUNCTION: SHH 0x10784490 // Original omits m_bRelative. // FUNCTION: SHH360 0x826daa00

	virtual TCine_Event* Duplicate() { return new TCine_SequenceTrigger(*this); } // FUNCTION: SHH 0x107843f0 // FUNCTION: SHH360 0x826daa98
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:1146
	virtual void UpdateRefLinks(THash<unsigned char *>& aRefLinkHash, unsigned int nRefType); // override, tcine_events.cpp:1179
	virtual bool IsRef(unsigned char* nRef, unsigned int nRefType); // override, tcine_events.cpp:1194
	virtual void UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, unsigned int nRefType); // override, tcine_events.cpp:1207
	virtual void AccumulateRef(TArray<unsigned char *>& aRefArray, unsigned int nRefType); // override, tcine_events.cpp:1223
	virtual int GetEventType() { return 20002; } // FUNCTION: SHH 0x10784570 // FUNCTION: SHH360 0x826da8c0
	virtual TString GetDescription() { return TString("Sequence Trigger"); } // FUNCTION: SHH 0x10784590 // FUNCTION: SHH360 0x826da8c8
	virtual TString GetValue(); // override, tcine_events.cpp:1233
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime); // override, tcine_events.cpp:1246
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:1259
	TString m_strSequenceName; /* +0x020 */
	IInstancePtr<IObject> m_pTriggerObject; /* +0x024 */
	bool m_bObjectPointerContainsID; /* +0x028 */
	bool m_bRelative; /* +0x029 */
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_SequenceTrigger, TCine_Instant) // FUNCTION: SHH 0x107843d0
	virtual void Prop_Serialize();
#endif
};






struct TCine_AnimationTrigger : public CINE_EVENT_BASE(TCine_AnimationTrigger, TCine_Phase), public TCineEventPool<TCine_AnimationTrigger>
{

	RTTI_DECLARE(TCine_AnimationTrigger, TCine_Phase) // FUNCTION: SHH 0x10784c00 // FUNCTION: SHH 0x10784c30 // FUNCTION: SHH 0x10784d60 // FUNCTION: SHH 0x10784d90 // FUNCTION: SHH360 0x826e5cf8 // FUNCTION: SHH360 0x826e5d30 // FUNCTION: SHH360 0x826e5dc0 // FUNCTION: SHH360 0x826e5c30



	TCine_AnimationTrigger() { m_strAnimationName.Set(""); m_fTweenSecs = 0.0f; m_nSkipFrames = -1; m_fScriptSpeedScale = 1.0f; m_bDisableAutomaticPlaybackSpeedAdjustment = false; } // FUNCTION: SHH 0x10784af0 // FUNCTION: SHH360 0x826e5b68
	TCine_AnimationTrigger(const TCine_AnimationTrigger& aCineTrigger) : CINE_EVENT_BASE(TCine_AnimationTrigger, TCine_Phase)(aCineTrigger) { m_strAnimationName = aCineTrigger.m_strAnimationName; m_fTweenSecs = aCineTrigger.m_fTweenSecs; m_nSkipFrames = aCineTrigger.m_nSkipFrames; m_fScriptSpeedScale = aCineTrigger.m_fScriptSpeedScale; m_bDisableAutomaticPlaybackSpeedAdjustment = aCineTrigger.m_bDisableAutomaticPlaybackSpeedAdjustment; } // FUNCTION: SHH 0x10784e70 // FUNCTION: SHH360 0x826e5e30

	virtual TCine_Event* Duplicate() { return new TCine_AnimationTrigger(*this); } // FUNCTION: SHH 0x10784dd0 // FUNCTION: SHH360 0x826e5f08
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:1282

	virtual int GetEventType() { return 10001; } // FUNCTION: SHH 0x10784f70 // FUNCTION: SHH360 0x826e5c40
	virtual TRGB GetColor() { return TRGB(0.0f, 1.0f, 0.0f); } // FUNCTION: SHH 0x10784f90 // FUNCTION: SHH360 0x826e5c48

	virtual TString GetDescription() { return TString("Animation Trigger"); } // FUNCTION: SHH 0x10784fe0 // FUNCTION: SHH360 0x826e5c68
	virtual TString GetValue(); // override, tcine_events.cpp:1305
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime); // override, tcine_events.cpp:1313

	virtual bool IsJoggable() { return true; } // FUNCTION: SHH 0x10785020 // FUNCTION: SHH360 0x826e5ca0
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:1429
	float GetAnimationTime() const; // tcine_events.cpp:1436
	bool UpdatePreview(IEntity* pOwner, float fBeginTime, float fEndTime); // tcine_events.cpp:1362
	virtual float GetEndTime() const { return GetAnimationTime() + m_fTime; } // FUNCTION: SHH 0x10785030 // FUNCTION: SHH360 0x826e5df8
	TString m_strAnimationName; /* +0x020 */
	float m_fTweenSecs; /* +0x024 */
	int m_nSkipFrames; /* +0x028 */
	float m_fScriptSpeedScale; /* +0x02C */
	bool m_bDisableAutomaticPlaybackSpeedAdjustment; /* +0x030 */
	protected:
	void UpdateAnimationArray(TCinematic* pCinematic); // tcine_events.cpp:1512
	TArray<TString> m_aAnimationArray; /* +0x034 */
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_AnimationTrigger, TCine_Phase) // FUNCTION: SHH 0x10784db0
	virtual void OnPropChanged(TCinematic* pCinematic);
	virtual void Prop_Serialize();
#endif
};








struct TCine_FacialTrigger : public CINE_EVENT_BASE(TCine_FacialTrigger, TCine_Instant), public TCineEventPool<TCine_FacialTrigger>
{

	RTTI_DECLARE(TCine_FacialTrigger, TCine_Instant) // FUNCTION: SHH 0x10785b80 // FUNCTION: SHH 0x10785bb0 // FUNCTION: SHH 0x10785c50 // FUNCTION: SHH 0x10785c80 // FUNCTION: SHH360 0x826dace0 // FUNCTION: SHH360 0x826dad18 // FUNCTION: SHH360 0x826dada8 // FUNCTION: SHH360 0x826dac50



	TCine_FacialTrigger() { m_strFacialName.Set(""); m_fTweenTime = 0.25f; m_fDuration = 0.0f; } // FUNCTION: SHH 0x10785ab0 // FUNCTION: SHH360 0x826dabb0
	TCine_FacialTrigger(const TCine_FacialTrigger& aCineTrigger) : CINE_EVENT_BASE(TCine_FacialTrigger, TCine_Instant)(aCineTrigger) { m_strFacialName = aCineTrigger.m_strFacialName; m_fTweenTime = aCineTrigger.m_fTweenTime; m_fDuration = aCineTrigger.m_fDuration; } // FUNCTION: SHH 0x10785d60 // FUNCTION: SHH360 0x826dade0

	virtual TCine_Event* Duplicate() { return new TCine_FacialTrigger(*this); } // FUNCTION: SHH 0x10785cc0 // FUNCTION: SHH360 0x826dae78
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:1544
	virtual int GetEventType() { return 20003; } // FUNCTION: SHH 0x10785e30 // FUNCTION: SHH360 0x826dac60
	virtual TString GetDescription() { return TString("Facial Trigger"); } // FUNCTION: SHH 0x10785e50 // FUNCTION: SHH360 0x826dac68
	virtual TString GetValue(); // override, tcine_events.cpp:1557
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime); // override, tcine_events.cpp:1565
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:1583
	TString m_strFacialName; /* +0x020 */
	float m_fTweenTime; /* +0x024 */
	float m_fDuration; /* +0x028 */
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_FacialTrigger, TCine_Instant) // FUNCTION: SHH 0x10785ca0
	virtual void Prop_Serialize();
#endif
};






struct TCine_FacialTriggerExt : public CINE_EVENT_BASE(TCine_FacialTriggerExt, TCine_Instant), public TCineEventPool<TCine_FacialTriggerExt>
{

	RTTI_DECLARE(TCine_FacialTriggerExt, TCine_Instant) // FUNCTION: SHH 0x1077e850 // FUNCTION: SHH 0x1077e880 // FUNCTION: SHH 0x1077eb30 // FUNCTION: SHH 0x1077eb60 // FUNCTION: SHH360 0x826dbe78 // FUNCTION: SHH360 0x826dbeb0 // FUNCTION: SHH360 0x826dbf40 // FUNCTION: SHH360 0x826dbdd0
	TCine_FacialTriggerExt(); // tcine_events.cpp:1620
	TCine_FacialTriggerExt(const TCine_FacialTriggerExt& aCineTrigger); // tcine_events.cpp:1629




	virtual TCine_Event* Duplicate() { return new TCine_FacialTriggerExt(*this); } // FUNCTION: SHH 0x1077eba0 // FUNCTION: SHH360 0x826de588
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:1638
	virtual int GetEventType() { return 20006; } // FUNCTION: SHH 0x1077ec40 // FUNCTION: SHH360 0x826dbde0
	virtual TString GetDescription() { return TString("Extended Facial Trigger"); } // FUNCTION: SHH 0x1077ec60 // FUNCTION: SHH360 0x826dbde8
	virtual TString GetValue(); // override, tcine_events.cpp:1694
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime); // override, tcine_events.cpp:1702
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:1739
	TString m_strEyes; /* +0x020 */
	TString m_strEyebrows; /* +0x024 */
	TString m_strEyeballs; /* +0x028 */
	TString m_strMouth; /* +0x02C */
	float m_fTweenEyes; /* +0x030 */
	float m_fTweenEyebrows; /* +0x034 */
	float m_fTweenEyeballs; /* +0x038 */
	float m_fTweenMouth; /* +0x03C */
	float m_fHoldEyes; /* +0x040 */
	float m_fHoldEyebrows; /* +0x044 */
	float m_fHoldEyeballs; /* +0x048 */
	float m_fHoldMouth; /* +0x04C */
	float m_fWeightEyes; /* +0x050 */
	float m_fWeightEyebrows; /* +0x054 */
	float m_fWeightEyeballs; /* +0x058 */
	float m_fWeightMouth; /* +0x05C */
	short m_nPriorityEyes; /* +0x060 */
	short m_nPriorityEyebrows; /* +0x062 */
	short m_nPriorityEyeballs; /* +0x064 */
	short m_nPriorityMouth; /* +0x066 */
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_FacialTriggerExt, TCine_Instant) // FUNCTION: SHH 0x1077eb80
	virtual void Prop_Serialize();
#endif
};










struct TCine_FOV : public CINE_EVENT_BASE(TCine_FOV, TCine_Interp), public TCineEventPool<TCine_FOV>
{

	RTTI_DECLARE(TCine_FOV, TCine_Interp) // FUNCTION: SHH 0x1077edc0 // FUNCTION: SHH 0x1077edf0 // FUNCTION: SHH 0x1077ef20 // FUNCTION: SHH 0x1077ef50 // FUNCTION: SHH360 0x826e1010 // FUNCTION: SHH360 0x826e1048 // FUNCTION: SHH360 0x826e10d8 // FUNCTION: SHH360 0x826e0f10
	TCine_FOV(); // tcine_events.cpp:1786



	TCine_FOV(const TCine_FOV& aCineFOV) : CINE_EVENT_BASE(TCine_FOV, TCine_Interp)(aCineFOV) { m_fFOV = aCineFOV.m_fFOV; } // FUNCTION: SHH360 0x826e1158

	virtual TCine_Event* Duplicate() { return new TCine_FOV(*this); } // FUNCTION: SHH 0x1077ef90 // FUNCTION: SHH360 0x826e11d8
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:1798

	virtual int GetEventType() { return 1003; } // FUNCTION: SHH 0x1077f060 // FUNCTION: SHH360 0x826e0f20
	virtual TRGB GetColor() { return TRGB(0.0f, 1.0f, 1.0f); } // FUNCTION: SHH 0x1077f080 // FUNCTION: SHH360 0x826e0f28
	virtual TString GetDescription() { return TString("FOV"); } // FUNCTION: SHH 0x1077f0d0 // FUNCTION: SHH360 0x826e0f48
	virtual TString GetValue() { return TString("%0.2f%s", m_fFOV, m_bHoldToNextEvent ? " [Hold]" : ""); } // FUNCTION: SHH 0x1077f110 // FUNCTION: SHH360 0x826e0f80
	virtual bool IsJoggable() { return true; } // FUNCTION: SHH 0x1077f190 // FUNCTION: SHH360 0x826e0ff0
	virtual float GetFOV() { return m_fFOV; } // FUNCTION: SHH 0x1077f1a0 // FUNCTION: SHH360 0x826e0ff8
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:1791
	float m_fFOV; /* +0x028 */
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_FOV, TCine_Interp) // FUNCTION: SHH 0x1077ef70
	virtual void Prop_Serialize();
#endif
};






struct TCine_TimeScale : public CINE_EVENT_BASE(TCine_TimeScale, TCine_Interp), public TCineEventPool<TCine_TimeScale>
{

	RTTI_DECLARE(TCine_TimeScale, TCine_Interp) // FUNCTION: SHH 0x10786d70 // FUNCTION: SHH 0x10786da0 // FUNCTION: SHH 0x10786e40 // FUNCTION: SHH 0x10786e70 // FUNCTION: SHH360 0x826de748 // FUNCTION: SHH360 0x826de780 // FUNCTION: SHH360 0x826de810 // FUNCTION: SHH360 0x826de640



	TCine_TimeScale() : m_fTimeScale(1.0f) {} // FUNCTION: SHH360 0x826de5f0
	TCine_TimeScale(const TCine_TimeScale& aCineTimeScale) : CINE_EVENT_BASE(TCine_TimeScale, TCine_Interp)(aCineTimeScale) { m_fTimeScale = aCineTimeScale.m_fTimeScale; } // FUNCTION: SHH360 0x826de890

	virtual TCine_Event* Duplicate() { return new TCine_TimeScale(*this); } // FUNCTION: SHH 0x10786eb0 // FUNCTION: SHH360 0x826de910
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:1833

	virtual int GetEventType() { return 1006; } // FUNCTION: SHH 0x10786f80 // FUNCTION: SHH360 0x826de650
	virtual TRGB GetColor() { return TRGB(0.0f, 1.0f, 0.5f); } // FUNCTION: SHH 0x10786fa0 // FUNCTION: SHH360 0x826de658
	virtual TString GetDescription() { return TString("TimeScale"); } // FUNCTION: SHH 0x10786ff0 // FUNCTION: SHH360 0x826de680
	virtual TString GetValue() { return TString("%0.2f%s", m_fTimeScale, m_bHoldToNextEvent ? " [Hold]" : ""); } // FUNCTION: SHH 0x10787030 // FUNCTION: SHH360 0x826de6b8
	virtual bool IsJoggable() { return true; } // FUNCTION: SHH 0x107870b0 // FUNCTION: SHH360 0x826de728
	virtual float GetTimeScale() { return m_fTimeScale; } // FUNCTION: SHH 0x107870c0 // FUNCTION: SHH360 0x826de730
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:1826
	float m_fTimeScale; /* +0x028 */
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_TimeScale, TCine_Interp) // FUNCTION: SHH 0x10786e90
	virtual void Prop_Serialize();
#endif
};






struct TCine_Alpha : public CINE_EVENT_BASE(TCine_Alpha, TCine_Interp), public TCineEventPool<TCine_Alpha>
{

	RTTI_DECLARE(TCine_Alpha, TCine_Interp) // FUNCTION: SHH 0x10787640 // FUNCTION: SHH 0x10787670 // FUNCTION: SHH 0x10787710 // FUNCTION: SHH 0x10787740 // FUNCTION: SHH360 0x826deb40 // FUNCTION: SHH360 0x826deb78 // FUNCTION: SHH360 0x826dec08 // FUNCTION: SHH360 0x826dea40



	TCine_Alpha() : m_fAlpha(1.0f) {} // FUNCTION: SHH360 0x826de9f0
	TCine_Alpha(const TCine_Alpha& aCineAlpha) : CINE_EVENT_BASE(TCine_Alpha, TCine_Interp)(aCineAlpha) { m_fAlpha = aCineAlpha.m_fAlpha; } // FUNCTION: SHH360 0x826dec88

	virtual TCine_Event* Duplicate() { return new TCine_Alpha(*this); } // FUNCTION: SHH 0x10787780 // FUNCTION: SHH360 0x826ded08
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:1868

	virtual int GetEventType() { return 1007; } // FUNCTION: SHH 0x10787850 // FUNCTION: SHH360 0x826dea50
	virtual TRGB GetColor() { return TRGB(1.0f, 0.0f, 1.0f); } // FUNCTION: SHH 0x10787870 // FUNCTION: SHH360 0x826dea58
	virtual TString GetDescription() { return TString("Alpha"); } // FUNCTION: SHH 0x107878c0 // FUNCTION: SHH360 0x826dea78
	virtual TString GetValue() { return TString("%0.2f%s", m_fAlpha, m_bHoldToNextEvent ? " [Hold]" : ""); } // FUNCTION: SHH 0x10787900 // FUNCTION: SHH360 0x826deab0
	virtual bool IsJoggable() { return true; } // FUNCTION: SHH 0x10787980 // FUNCTION: SHH360 0x826deb20
	virtual float GetAlpha() { return m_fAlpha; } // FUNCTION: SHH 0x10787990 // FUNCTION: SHH360 0x826deb28
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:1861
	float m_fAlpha; /* +0x028 */
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_Alpha, TCine_Interp) // FUNCTION: SHH 0x10787760
	virtual void Prop_Serialize();
#endif
};






struct TCine_Fade : public CINE_EVENT_BASE(TCine_Fade, TCine_Interp), public TCineEventPool<TCine_Fade>
{

	RTTI_DECLARE(TCine_Fade, TCine_Interp) // FUNCTION: SHH 0x10787f70 // FUNCTION: SHH 0x10787fa0 // FUNCTION: SHH 0x10788040 // FUNCTION: SHH 0x10788070 // FUNCTION: SHH360 0x826def80 // FUNCTION: SHH360 0x826defb8 // FUNCTION: SHH360 0x826df048 // FUNCTION: SHH360 0x826dee40



	TCine_Fade() { m_rgbaColor.Set(0.0f, 0.0f, 0.0f, 0.0f); } // FUNCTION: SHH 0x10787ed0 // FUNCTION: SHH360 0x826dede8
	TCine_Fade(const TCine_Fade& aCineFade) : CINE_EVENT_BASE(TCine_Fade, TCine_Interp)(aCineFade) { m_rgbaColor = aCineFade.m_rgbaColor; } // FUNCTION: SHH360 0x826df0c8

	virtual TCine_Event* Duplicate() { return new TCine_Fade(*this); } // FUNCTION: SHH 0x107880b0 // FUNCTION: SHH360 0x826df170
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:1903

	virtual int GetEventType() { return 1004; } // FUNCTION: SHH 0x107881a0 // FUNCTION: SHH360 0x826dee50
	virtual TRGB GetColor() { return TRGB(0.0f, 0.5f, 0.0f); } // FUNCTION: SHH 0x107881c0 // FUNCTION: SHH360 0x826dee58
	virtual TString GetDescription() { return TString("Fade"); } // FUNCTION: SHH 0x10788210 // FUNCTION: SHH360 0x826dee78
	virtual TString GetValue() { return TString("(%0.2f, %0.2f, %0.2f, %0.2f)%s", m_rgbaColor.r, m_rgbaColor.g, m_rgbaColor.b, m_rgbaColor.a, m_bHoldToNextEvent ? " [Hold]" : ""); } // FUNCTION: SHH 0x10788250 // FUNCTION: SHH360 0x826deeb0
	virtual bool IsJoggable() { return true; } // FUNCTION: SHH 0x10788310 // FUNCTION: SHH360 0x826def40
	virtual TRGBA GetFade() { return m_rgbaColor; } // FUNCTION: SHH 0x10788320 // FUNCTION: SHH360 0x826def48
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:1896
	TRGBA m_rgbaColor; /* +0x028 */
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_Fade, TCine_Interp) // FUNCTION: SHH 0x10788090
	virtual void Prop_Serialize();
#endif
};






struct TCine_CharInterpReset : public CINE_EVENT_BASE(TCine_CharInterpReset, TCine_Instant), public TCineEventPool<TCine_CharInterpReset>
{

	RTTI_DECLARE(TCine_CharInterpReset, TCine_Instant) // FUNCTION: SHH 0x107888d0 // FUNCTION: SHH 0x10788900 // FUNCTION: SHH 0x107889a0 // FUNCTION: SHH 0x107889d0 // FUNCTION: SHH360 0x826db180 // FUNCTION: SHH360 0x826db1b8 // FUNCTION: SHH360 0x826db248 // FUNCTION: SHH360 0x826db0a8



	TCine_CharInterpReset() {} // FUNCTION: SHH360 0x826db058
	TCine_CharInterpReset(const TCine_CharInterpReset&);

	virtual int GetEventType() { return 20004; } // FUNCTION: SHH 0x10788a10 // FUNCTION: SHH360 0x826db0b8
	virtual TString GetDescription() { return TString("Char. Interp. Reset"); } // FUNCTION: SHH 0x10788a30 // FUNCTION: SHH360 0x826db0c0
	virtual TString GetValue() { return TString(""); } // FUNCTION: SHH 0x10788a70 // FUNCTION: SHH360 0x826db0f8
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime); // override, tcine_events.cpp:1932
	virtual bool IsEventDataEqual(TCine_Event* pEvent) { return false; } // FUNCTION: SHH 0x10788ab0 // FUNCTION: SHH360 0x826db130
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_CharInterpReset, TCine_Interp) // FUNCTION: SHH 0x107889f0
	virtual void Prop_Serialize();
#endif
};



struct TCine_Dialog : public CINE_EVENT_BASE(TCine_Dialog, TCine_Instant), public TCineEventPool<TCine_Dialog>
{

	RTTI_DECLARE(TCine_Dialog, TCine_Instant) // FUNCTION: SHH 0x10788fd0 // FUNCTION: SHH 0x10789000 // FUNCTION: SHH 0x107890a0 // FUNCTION: SHH 0x107890d0 // FUNCTION: SHH360 0x826db448 // FUNCTION: SHH360 0x826db480 // FUNCTION: SHH360 0x826db510 // FUNCTION: SHH360 0x826db3a0




	TCine_Dialog() : m_strType("CIN") { m_bFreezeCinematic = false; m_bUseDialogueEngineCamera = false; m_nPlayingThread = 0; } // FUNCTION: SHH 0x10788ee0 // FUNCTION: SHH360 0x826db300











	TCine_Dialog(const TCine_Dialog& aCineDialog) : CINE_EVENT_BASE(TCine_Dialog, TCine_Instant)(aCineDialog), m_strType(aCineDialog.m_strType), m_strSpeakerTag(aCineDialog.m_strSpeakerTag), m_strListenerTag(aCineDialog.m_strListenerTag), m_strLineTag(aCineDialog.m_strLineTag) { m_bFreezeCinematic = aCineDialog.m_bFreezeCinematic; m_bUseDialogueEngineCamera = aCineDialog.m_bUseDialogueEngineCamera; m_nPlayingThread = 0; } // FUNCTION: SHH 0x107891b0 // FUNCTION: SHH360 0x826db548





	virtual TCine_Event* Duplicate() { return new TCine_Dialog(*this); } // FUNCTION: SHH 0x10789110 // FUNCTION: SHH360 0x826db5f8
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:1970
	virtual int GetEventType() { return 20005; } // FUNCTION: SHH 0x107892d0 // FUNCTION: SHH360 0x826db3b0
	virtual TString GetDescription() { return TString("Dialog"); } // FUNCTION: SHH 0x107892f0 // FUNCTION: SHH360 0x826db3b8
	virtual TString GetValue(); // override, tcine_events.cpp:2035
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime); // override, tcine_events.cpp:1992
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:2028
	TString m_strType; /* +0x020 */
	TString m_strSpeakerTag; /* +0x024 */
	TString m_strListenerTag; /* +0x028 */
	TString m_strLineTag; /* +0x02C */
	bool m_bFreezeCinematic; /* +0x030 */
	bool m_bUseDialogueEngineCamera; /* +0x031 */
	int m_nPlayingThread; /* +0x034 */
	static bool b_dummy_world_load;
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_Dialog, TCine_Instant) // FUNCTION: SHH 0x107890f0
	virtual void Prop_Serialize();
#endif
};









struct TCine_Ghost : public CINE_EVENT_BASE(TCine_Ghost, TCine_Instant), public TCineEventPool<TCine_Ghost>
{

	RTTI_DECLARE(TCine_Ghost, TCine_Instant) // FUNCTION: SHH 0x107898e0 // FUNCTION: SHH 0x10789910 // FUNCTION: SHH 0x107899b0 // FUNCTION: SHH 0x107899e0 // FUNCTION: SHH360 0x826db7b0 // FUNCTION: SHH360 0x826db7e8 // FUNCTION: SHH360 0x826db878 // FUNCTION: SHH360 0x826db750



	TCine_Ghost() : m_bUnghost(false) {} // FUNCTION: SHH360 0x826db710
	TCine_Ghost(const TCine_Ghost& aCineTrigger) : CINE_EVENT_BASE(TCine_Ghost, TCine_Instant)(aCineTrigger) { m_bUnghost = aCineTrigger.m_bUnghost; } // FUNCTION: SHH360 0x826db8b0

	virtual TCine_Event* Duplicate() { return new TCine_Ghost(*this); } // FUNCTION: SHH 0x10789a20 // FUNCTION: SHH360 0x826db908
	virtual void Serialize(TArchive& aArchive) { TCine_Event::Serialize(aArchive); aArchive << m_bUnghost; } // FUNCTION: SHH 0x10789af0 // FUNCTION: SHH360 0x826e8250
	virtual int GetEventType() { return 20007; } // FUNCTION: SHH 0x10789b30 // FUNCTION: SHH360 0x826db760
	virtual TString GetDescription() { return TString("Ghost"); } // FUNCTION: SHH 0x10789b50 // FUNCTION: SHH360 0x826db768
	virtual TString GetValue(); // override, tcine_events.cpp:2091
	virtual bool DoEvent(IObject* pObject, float fBeginTime, float fEndTime); // override, tcine_events.cpp:2107
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:2100
	bool m_bUnghost; /* +0x020 */
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_Ghost, TCine_Instant) // FUNCTION: SHH 0x10789a00
	virtual void Prop_Serialize();
#endif
};






struct TCine_SequenceSwitch : public CINE_EVENT_BASE(TCine_SequenceSwitch, TCine_Instant), public TCineEventPool<TCine_SequenceSwitch>
{

	RTTI_DECLARE(TCine_SequenceSwitch, TCine_Instant) // FUNCTION: SHH 0x1078a190 // FUNCTION: SHH 0x1078a1c0 // FUNCTION: SHH 0x1078a260 // FUNCTION: SHH 0x1078a290 // FUNCTION: SHH360 0x826e60c0 // FUNCTION: SHH360 0x826e60f8 // FUNCTION: SHH360 0x826e6188 // FUNCTION: SHH360 0x826e6060



	TCine_SequenceSwitch() { m_fProbability = 0.0f; m_pEnabler = 0; m_bResetSplineTime = false; } // FUNCTION: SHH 0x1078a070 // FUNCTION: SHH360 0x826e5fb8
	TCine_SequenceSwitch(const TCine_SequenceSwitch& aCineEvent) : CINE_EVENT_BASE(TCine_SequenceSwitch, TCine_Instant)(aCineEvent) { m_fProbability = aCineEvent.m_fProbability; m_pEnabler = aCineEvent.m_pEnabler; m_bResetSplineTime = aCineEvent.m_bResetSplineTime; } // FUNCTION: SHH 0x1078a370 // Original omits m_strSequence. // FUNCTION: SHH360 0x826e61c0

	virtual TCine_Event* Duplicate() { return new TCine_SequenceSwitch(*this); } // FUNCTION: SHH 0x1078a2d0 // FUNCTION: SHH360 0x826e6288
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:2137
	virtual void UpdateRefLinks(THash<unsigned char *>& aRefLinkHash, unsigned int nRefType); // override, tcine_events.cpp:2160
	virtual bool IsRef(unsigned char* nRef, unsigned int nRefType); // override, tcine_events.cpp:2175
	virtual void UpdateRef(unsigned char* nRefOld, unsigned char* nRefNew, unsigned int nRefType); // override, tcine_events.cpp:2188
	virtual void AccumulateRef(TArray<unsigned char *>& aRefArray, unsigned int nRefType); // override, tcine_events.cpp:2204
	virtual int GetEventType() { return 20008; } // FUNCTION: SHH 0x1078a470 // FUNCTION: SHH360 0x826e6070
	virtual TString GetDescription() { return TString("Sequence Switch"); } // FUNCTION: SHH 0x1078a490 // FUNCTION: SHH360 0x826e6078
	virtual TString GetValue(); // override, tcine_events.cpp:2214
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime); // override, tcine_events.cpp:2223
	virtual bool IsEventDataEqual(TCine_Event* pEvent); // override, tcine_events.cpp:2243
	TString m_strSequence; /* +0x020 */
	float m_fProbability; /* +0x024 */
	bool m_bResetSplineTime; /* +0x028 */
	IInstancePtr<IEnabler> m_pEnabler; /* +0x02C */
	bool m_bObjectPointerContainsID; /* +0x030 */
	protected:
	void UpdateSequenceArray(TCinematic* pCinematic); // tcine_events.cpp:2271
	TArray<TString> m_aSequenceArray; /* +0x034 */
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_SequenceSwitch, TCine_Instant) // FUNCTION: SHH 0x1078a2b0
	virtual void OnPropChanged(TCinematic* pCinematic);
	virtual void Prop_Serialize();
#endif
};




































struct TCine_ScrollingTexturePosition : public CINE_EVENT_BASE(TCine_ScrollingTexturePosition, TCine_Interp)
{

	RTTI_DECLARE(TCine_ScrollingTexturePosition, TCine_Interp) // FUNCTION: SHH 0x1078ae70 // FUNCTION: SHH 0x1078ab10 // FUNCTION: SHH 0x1078aea0 // FUNCTION: SHH 0x1078aed0 // FUNCTION: SHH360 0x826df238 // FUNCTION: SHH360 0x826df270 // FUNCTION: SHH360 0x826df300 // FUNCTION: SHH360 0x826df228





	TCine_ScrollingTexturePosition() : m_Position(0.0f, 0.0f) {} // FUNCTION: SHH 0x10794ad0 // FUNCTION: SHH360 0x826df1d8




	TCine_ScrollingTexturePosition(const TCine_ScrollingTexturePosition& aPosition) : CINE_EVENT_BASE(TCine_ScrollingTexturePosition, TCine_Interp)(aPosition) { m_Position = aPosition.m_Position; } // FUNCTION: SHH360 0x826df380


	virtual TCine_Event* Duplicate() { return new TCine_ScrollingTexturePosition(*this); } // FUNCTION: SHH 0x1078af10 // FUNCTION: SHH360 0x826df410
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:2308
	virtual TString GetValue(); // override, tcine_events.cpp:2326
	TVector2 m_Position; /* +0x028 */
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_ScrollingTexturePosition, TCine_Interp) // FUNCTION: SHH 0x1078aef0
	virtual void Prop_Serialize();
#endif
};













struct TCine_ScrollingTextureRotation : public CINE_EVENT_BASE(TCine_ScrollingTextureRotation, TCine_Interp)
{

	RTTI_DECLARE(TCine_ScrollingTextureRotation, TCine_Interp) // FUNCTION: SHH 0x1078d000 // FUNCTION: SHH 0x1078ccc0 // FUNCTION: SHH 0x1078d030 // FUNCTION: SHH 0x1078d060 // FUNCTION: SHH360 0x826df558 // FUNCTION: SHH360 0x826df590 // FUNCTION: SHH360 0x826df620 // FUNCTION: SHH360 0x826df548





	TCine_ScrollingTextureRotation() : m_Angle(0.0f) {} // FUNCTION: SHH360 0x826df500




	TCine_ScrollingTextureRotation(const TCine_ScrollingTextureRotation& aPosition) : CINE_EVENT_BASE(TCine_ScrollingTextureRotation, TCine_Interp)(aPosition) { m_Angle = aPosition.m_Angle; } // FUNCTION: SHH360 0x826df6a0


	virtual TCine_Event* Duplicate() { return new TCine_ScrollingTextureRotation(*this); } // FUNCTION: SHH 0x1078d0a0 // FUNCTION: SHH360 0x826df720
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:2358
	virtual TString GetValue(); // override, tcine_events.cpp:2376
	float m_Angle; /* +0x028 */
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_ScrollingTextureRotation, TCine_Interp) // FUNCTION: SHH 0x1078d080
	virtual void Prop_Serialize();
#endif
};













struct TCine_ScrollingTextureScale : public CINE_EVENT_BASE(TCine_ScrollingTextureScale, TCine_Interp)
{

	RTTI_DECLARE(TCine_ScrollingTextureScale, TCine_Interp) // FUNCTION: SHH 0x1078f140 // FUNCTION: SHH 0x1078ede0 // FUNCTION: SHH 0x1078f170 // FUNCTION: SHH 0x1078f1a0 // FUNCTION: SHH360 0x826df868 // FUNCTION: SHH360 0x826df8a0 // FUNCTION: SHH360 0x826df930 // FUNCTION: SHH360 0x826df858





	TCine_ScrollingTextureScale() : m_Scale(1.0f, 1.0f) {} // FUNCTION: SHH 0x10795040 // FUNCTION: SHH360 0x826df800




	TCine_ScrollingTextureScale(const TCine_ScrollingTextureScale& aPosition) : CINE_EVENT_BASE(TCine_ScrollingTextureScale, TCine_Interp)(aPosition) { m_Scale = aPosition.m_Scale; } // FUNCTION: SHH360 0x826df9b0


	virtual TCine_Event* Duplicate() { return new TCine_ScrollingTextureScale(*this); } // FUNCTION: SHH 0x1078f1e0 // FUNCTION: SHH360 0x826dfa40
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:2407
	virtual TString GetValue(); // override, tcine_events.cpp:2425
	TVector2 m_Scale; /* +0x028 */
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_ScrollingTextureScale, TCine_Interp) // FUNCTION: SHH 0x1078f1c0
	virtual void Prop_Serialize();
#endif
};















struct TCine_DiffusePosition : public CINE_EVENT_BASE(TCine_DiffusePosition, TCine_ScrollingTexturePosition), public TCineEventPool<TCine_DiffusePosition>
{

	RTTI_DECLARE(TCine_DiffusePosition, TCine_ScrollingTexturePosition) // FUNCTION: SHH 0x1078aa40 // FUNCTION: SHH 0x1078aa70 // FUNCTION: SHH 0x1078abb0 // FUNCTION: SHH 0x1078abe0 // FUNCTION: SHH360 0x826e2100 // FUNCTION: SHH360 0x826e2138 // FUNCTION: SHH360 0x826e21c8 // FUNCTION: SHH360 0x826e2040




	virtual TCine_Event* Duplicate() { return new TCine_DiffusePosition(*this); } // FUNCTION: SHH 0x1078ac20 // FUNCTION: SHH360 0x826e4728

	virtual int GetEventType() { return 30001; } // FUNCTION: SHH 0x1078ad00 // FUNCTION: SHH360 0x826e2050
	virtual TString GetDescription() { return TString("Diffuse Position"); } // FUNCTION: SHH 0x1078ad20 // FUNCTION: SHH360 0x826e2058
	virtual TRGB GetColor() { return TRGB(1.0f, 0.9176470637321472f, 0.0f); } // FUNCTION: SHH 0x1078ad60 // FUNCTION: SHH360 0x826e2090
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_DiffusePosition, TCine_ScrollingTexturePosition) // FUNCTION: SHH 0x1078ac00
#endif
};





struct TCine_SpecularPosition : public CINE_EVENT_BASE(TCine_SpecularPosition, TCine_ScrollingTexturePosition), public TCineEventPool<TCine_SpecularPosition>
{

	RTTI_DECLARE(TCine_SpecularPosition, TCine_ScrollingTexturePosition) // FUNCTION: SHH 0x1078b720 // FUNCTION: SHH 0x1078b750 // FUNCTION: SHH 0x1078b7f0 // FUNCTION: SHH 0x1078b820 // FUNCTION: SHH360 0x826e2410 // FUNCTION: SHH360 0x826e2448 // FUNCTION: SHH360 0x826e24d8 // FUNCTION: SHH360 0x826e2350




	virtual TCine_Event* Duplicate() { return new TCine_SpecularPosition(*this); } // FUNCTION: SHH 0x1078b860 // FUNCTION: SHH360 0x826e4790

	virtual int GetEventType() { return 30004; } // FUNCTION: SHH 0x1078b940 // FUNCTION: SHH360 0x826e2360
	virtual TString GetDescription() { return TString("Specular Position"); } // FUNCTION: SHH 0x1078b960 // FUNCTION: SHH360 0x826e2368
	virtual TRGB GetColor() { return TRGB(0.0f, 1.0f, 0.11764705926179886f); } // FUNCTION: SHH 0x1078b9a0 // FUNCTION: SHH360 0x826e23a0
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_SpecularPosition, TCine_ScrollingTexturePosition) // FUNCTION: SHH 0x1078b840
#endif
};





struct TCine_NormalPosition : public CINE_EVENT_BASE(TCine_NormalPosition, TCine_ScrollingTexturePosition), public TCineEventPool<TCine_NormalPosition>
{

	RTTI_DECLARE(TCine_NormalPosition, TCine_ScrollingTexturePosition) // FUNCTION: SHH 0x1078be10 // FUNCTION: SHH 0x1078be40 // FUNCTION: SHH 0x1078bee0 // FUNCTION: SHH 0x1078bf10 // FUNCTION: SHH360 0x826e2720 // FUNCTION: SHH360 0x826e2758 // FUNCTION: SHH360 0x826e27e8 // FUNCTION: SHH360 0x826e2660




	virtual TCine_Event* Duplicate() { return new TCine_NormalPosition(*this); } // FUNCTION: SHH 0x1078bf50 // FUNCTION: SHH360 0x826e47f8

	virtual int GetEventType() { return 30007; } // FUNCTION: SHH 0x1078c030 // FUNCTION: SHH360 0x826e2670
	virtual TString GetDescription() { return TString("Normal Position"); } // FUNCTION: SHH 0x1078c050 // FUNCTION: SHH360 0x826e2678
	virtual TRGB GetColor() { return TRGB(0.0f, 0.4000000059604645f, 1.0f); } // FUNCTION: SHH 0x1078c090 // FUNCTION: SHH360 0x826e26b0
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_NormalPosition, TCine_ScrollingTexturePosition) // FUNCTION: SHH 0x1078bf30
#endif
};





struct TCine_AlphaPosition : public CINE_EVENT_BASE(TCine_AlphaPosition, TCine_ScrollingTexturePosition), public TCineEventPool<TCine_AlphaPosition>
{

	RTTI_DECLARE(TCine_AlphaPosition, TCine_ScrollingTexturePosition) // FUNCTION: SHH 0x1078c500 // FUNCTION: SHH 0x1078c530 // FUNCTION: SHH 0x1078c5d0 // FUNCTION: SHH 0x1078c600 // FUNCTION: SHH360 0x826e2a30 // FUNCTION: SHH360 0x826e2a68 // FUNCTION: SHH360 0x826e2af8 // FUNCTION: SHH360 0x826e2970




	virtual TCine_Event* Duplicate() { return new TCine_AlphaPosition(*this); } // FUNCTION: SHH 0x1078c640 // FUNCTION: SHH360 0x826e4860

	virtual int GetEventType() { return 30010; } // FUNCTION: SHH 0x1078c720 // FUNCTION: SHH360 0x826e2980
	virtual TString GetDescription() { return TString("Alpha Position"); } // FUNCTION: SHH 0x1078c740 // FUNCTION: SHH360 0x826e2988
	virtual TRGB GetColor() { return TRGB(1.0f, 0.21176470816135406f, 0.0f); } // FUNCTION: SHH 0x1078c780 // FUNCTION: SHH360 0x826e29c0
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_AlphaPosition, TCine_ScrollingTexturePosition) // FUNCTION: SHH 0x1078c620
#endif
};





struct TCine_DiffuseRotation : public CINE_EVENT_BASE(TCine_DiffuseRotation, TCine_ScrollingTextureRotation), public TCineEventPool<TCine_DiffuseRotation>
{

	RTTI_DECLARE(TCine_DiffuseRotation, TCine_ScrollingTextureRotation) // FUNCTION: SHH 0x1078cbf0 // FUNCTION: SHH 0x1078cc20 // FUNCTION: SHH 0x1078cd60 // FUNCTION: SHH 0x1078cd90 // FUNCTION: SHH360 0x826e2d38 // FUNCTION: SHH360 0x826e2d70 // FUNCTION: SHH360 0x826e2e00 // FUNCTION: SHH360 0x826e2c78




	virtual TCine_Event* Duplicate() { return new TCine_DiffuseRotation(*this); } // FUNCTION: SHH 0x1078cdd0 // FUNCTION: SHH360 0x826e48c8

	virtual int GetEventType() { return 30002; } // FUNCTION: SHH 0x1078ceb0 // FUNCTION: SHH360 0x826e2c88
	virtual TString GetDescription() { return TString("Diffuse Rotation"); } // FUNCTION: SHH 0x1078ced0 // FUNCTION: SHH360 0x826e2c90
	virtual TRGB GetColor() { return TRGB(0.8588235378265381f, 0.7882353067398071f, 0.0f); } // FUNCTION: SHH 0x1078cf10 // FUNCTION: SHH360 0x826e2cc8
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_DiffuseRotation, TCine_ScrollingTextureRotation) // FUNCTION: SHH 0x1078cdb0
#endif
};





struct TCine_SpecularRotation : public CINE_EVENT_BASE(TCine_SpecularRotation, TCine_ScrollingTextureRotation), public TCineEventPool<TCine_SpecularRotation>
{

	RTTI_DECLARE(TCine_SpecularRotation, TCine_ScrollingTextureRotation) // FUNCTION: SHH 0x1078d8a0 // FUNCTION: SHH 0x1078d8d0 // FUNCTION: SHH 0x1078d970 // FUNCTION: SHH 0x1078d9a0 // FUNCTION: SHH360 0x826e3030 // FUNCTION: SHH360 0x826e3068 // FUNCTION: SHH360 0x826e30f8 // FUNCTION: SHH360 0x826e2f70




	virtual TCine_Event* Duplicate() { return new TCine_SpecularRotation(*this); } // FUNCTION: SHH 0x1078d9e0 // FUNCTION: SHH360 0x826e4930

	virtual int GetEventType() { return 30005; } // FUNCTION: SHH 0x1078dac0 // FUNCTION: SHH360 0x826e2f80
	virtual TString GetDescription() { return TString("Specular Rotation"); } // FUNCTION: SHH 0x1078dae0 // FUNCTION: SHH360 0x826e2f88
	virtual TRGB GetColor() { return TRGB(0.0f, 0.7647058963775635f, 0.09019608050584793f); } // FUNCTION: SHH 0x1078db20 // FUNCTION: SHH360 0x826e2fc0
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_SpecularRotation, TCine_ScrollingTextureRotation) // FUNCTION: SHH 0x1078d9c0
#endif
};





struct TCine_NormalRotation : public CINE_EVENT_BASE(TCine_NormalRotation, TCine_ScrollingTextureRotation), public TCineEventPool<TCine_NormalRotation>
{

	RTTI_DECLARE(TCine_NormalRotation, TCine_ScrollingTextureRotation) // FUNCTION: SHH 0x1078df70 // FUNCTION: SHH 0x1078dfa0 // FUNCTION: SHH 0x1078e040 // FUNCTION: SHH 0x1078e070 // FUNCTION: SHH360 0x826e3328 // FUNCTION: SHH360 0x826e3360 // FUNCTION: SHH360 0x826e33f0 // FUNCTION: SHH360 0x826e3268




	virtual TCine_Event* Duplicate() { return new TCine_NormalRotation(*this); } // FUNCTION: SHH 0x1078e0b0 // FUNCTION: SHH360 0x826e4998

	virtual int GetEventType() { return 30008; } // FUNCTION: SHH 0x1078e190 // FUNCTION: SHH360 0x826e3278
	virtual TString GetDescription() { return TString("Normal Rotation"); } // FUNCTION: SHH 0x1078e1b0 // FUNCTION: SHH360 0x826e3280
	virtual TRGB GetColor() { return TRGB(0.0f, 0.03921568766236305f, 0.8117647171020508f); } // FUNCTION: SHH 0x1078e1f0 // FUNCTION: SHH360 0x826e32b8
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_NormalRotation, TCine_ScrollingTextureRotation) // FUNCTION: SHH 0x1078e090
#endif
};





struct TCine_AlphaRotation : public CINE_EVENT_BASE(TCine_AlphaRotation, TCine_ScrollingTextureRotation), public TCineEventPool<TCine_AlphaRotation>
{

	RTTI_DECLARE(TCine_AlphaRotation, TCine_ScrollingTextureRotation) // FUNCTION: SHH 0x1078e640 // FUNCTION: SHH 0x1078e670 // FUNCTION: SHH 0x1078e710 // FUNCTION: SHH 0x1078e740 // FUNCTION: SHH360 0x826e3620 // FUNCTION: SHH360 0x826e3658 // FUNCTION: SHH360 0x826e36e8 // FUNCTION: SHH360 0x826e3560




	virtual TCine_Event* Duplicate() { return new TCine_AlphaRotation(*this); } // FUNCTION: SHH 0x1078e780 // FUNCTION: SHH360 0x826e4a00

	virtual int GetEventType() { return 30011; } // FUNCTION: SHH 0x1078e860 // FUNCTION: SHH360 0x826e3570
	virtual TString GetDescription() { return TString("Alpha Rotation"); } // FUNCTION: SHH 0x1078e880 // FUNCTION: SHH360 0x826e3578
	virtual TRGB GetColor() { return TRGB(0.8117647171020508f, 0.1725490242242813f, 0.0f); } // FUNCTION: SHH 0x1078e8c0 // FUNCTION: SHH360 0x826e35b0
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_AlphaRotation, TCine_ScrollingTextureRotation) // FUNCTION: SHH 0x1078e760
#endif
};







struct TCine_DiffuseScale : public CINE_EVENT_BASE(TCine_DiffuseScale, TCine_ScrollingTextureScale), public TCineEventPool<TCine_DiffuseScale>
{

	RTTI_DECLARE(TCine_DiffuseScale, TCine_ScrollingTextureScale) // FUNCTION: SHH 0x1078ed10 // FUNCTION: SHH 0x1078ed40 // FUNCTION: SHH 0x1078ee80 // FUNCTION: SHH 0x1078eeb0 // FUNCTION: SHH360 0x826e3928 // FUNCTION: SHH360 0x826e3960 // FUNCTION: SHH360 0x826e39f0 // FUNCTION: SHH360 0x826e3868




	virtual TCine_Event* Duplicate() { return new TCine_DiffuseScale(*this); } // FUNCTION: SHH 0x1078eef0 // FUNCTION: SHH360 0x826e4a68

	virtual int GetEventType() { return 30003; } // FUNCTION: SHH 0x1078efd0 // FUNCTION: SHH360 0x826e3878
	virtual TString GetDescription() { return TString("Diffuse Scale"); } // FUNCTION: SHH 0x1078eff0 // FUNCTION: SHH360 0x826e3880
	virtual TRGB GetColor() { return TRGB(0.6823529601097107f, 0.6274510025978088f, 0.0f); } // FUNCTION: SHH 0x1078f030 // FUNCTION: SHH360 0x826e38b8
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_DiffuseScale, TCine_ScrollingTextureScale) // FUNCTION: SHH 0x1078eed0
#endif
};





struct TCine_SpecularScale : public CINE_EVENT_BASE(TCine_SpecularScale, TCine_ScrollingTextureScale), public TCineEventPool<TCine_SpecularScale>
{

	RTTI_DECLARE(TCine_SpecularScale, TCine_ScrollingTextureScale) // FUNCTION: SHH 0x1078f9f0 // FUNCTION: SHH 0x1078fa20 // FUNCTION: SHH 0x1078fac0 // FUNCTION: SHH 0x1078faf0 // FUNCTION: SHH360 0x826e3c40 // FUNCTION: SHH360 0x826e3c78 // FUNCTION: SHH360 0x826e3d08 // FUNCTION: SHH360 0x826e3b80




	virtual TCine_Event* Duplicate() { return new TCine_SpecularScale(*this); } // FUNCTION: SHH 0x1078fb30 // FUNCTION: SHH360 0x826e4ad0

	virtual int GetEventType() { return 30006; } // FUNCTION: SHH 0x1078fc10 // FUNCTION: SHH360 0x826e3b90
	virtual TString GetDescription() { return TString("Specular Scale"); } // FUNCTION: SHH 0x1078fc30 // FUNCTION: SHH360 0x826e3b98
	virtual TRGB GetColor() { return TRGB(0.0f, 0.5647059082984924f, 0.06666667014360428f); } // FUNCTION: SHH 0x1078fc70 // FUNCTION: SHH360 0x826e3bd0
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_SpecularScale, TCine_ScrollingTextureScale) // FUNCTION: SHH 0x1078fb10
#endif
};





struct TCine_NormalScale : public CINE_EVENT_BASE(TCine_NormalScale, TCine_ScrollingTextureScale), public TCineEventPool<TCine_NormalScale>
{

	RTTI_DECLARE(TCine_NormalScale, TCine_ScrollingTextureScale) // FUNCTION: SHH 0x107900e0 // FUNCTION: SHH 0x10790110 // FUNCTION: SHH 0x107901b0 // FUNCTION: SHH 0x107901e0 // FUNCTION: SHH360 0x826e3f58 // FUNCTION: SHH360 0x826e3f90 // FUNCTION: SHH360 0x826e4020 // FUNCTION: SHH360 0x826e3e98




	virtual TCine_Event* Duplicate() { return new TCine_NormalScale(*this); } // FUNCTION: SHH 0x10790220 // FUNCTION: SHH360 0x826e4b38

	virtual int GetEventType() { return 30009; } // FUNCTION: SHH 0x10790300 // FUNCTION: SHH360 0x826e3ea8
	virtual TString GetDescription() { return TString("Normal Scale"); } // FUNCTION: SHH 0x10790320 // FUNCTION: SHH360 0x826e3eb0
	virtual TRGB GetColor() { return TRGB(0.09803921729326248f, 0.0f, 0.6000000238418579f); } // FUNCTION: SHH 0x10790360 // FUNCTION: SHH360 0x826e3ee8
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_NormalScale, TCine_ScrollingTextureScale) // FUNCTION: SHH 0x10790200
#endif
};





struct TCine_AlphaScale : public CINE_EVENT_BASE(TCine_AlphaScale, TCine_ScrollingTextureScale), public TCineEventPool<TCine_AlphaScale>
{

	RTTI_DECLARE(TCine_AlphaScale, TCine_ScrollingTextureScale) // FUNCTION: SHH 0x107907d0 // FUNCTION: SHH 0x10790800 // FUNCTION: SHH 0x107908a0 // FUNCTION: SHH 0x107908d0 // FUNCTION: SHH360 0x826e4270 // FUNCTION: SHH360 0x826e42a8 // FUNCTION: SHH360 0x826e4338 // FUNCTION: SHH360 0x826e41b0




	virtual TCine_Event* Duplicate() { return new TCine_AlphaScale(*this); } // FUNCTION: SHH 0x10790910 // FUNCTION: SHH360 0x826e4ba0

	virtual int GetEventType() { return 30012; } // FUNCTION: SHH 0x107909f0 // FUNCTION: SHH360 0x826e41c0
	virtual TString GetDescription() { return TString("Alpha Scale"); } // FUNCTION: SHH 0x10790a10 // FUNCTION: SHH360 0x826e41c8
	virtual TRGB GetColor() { return TRGB(0.529411792755127f, 0.11372549086809158f, 0.0f); } // FUNCTION: SHH 0x10790a50 // FUNCTION: SHH360 0x826e4200
public:
#ifndef _XBOX
	CINE_FACTORY_DECLARE(TCine_AlphaScale, TCine_ScrollingTextureScale) // FUNCTION: SHH 0x107908f0
#endif
};
struct TCine_EventPersistent
{
	TCine_EventPersistent();
	~TCine_EventPersistent();
	int m_nNextID;
	THash<TCine_Event*> m_aEventIDMap;
	float m_fMul;
	// The PC build keeps a default event for each registered factory item.
#ifndef _XBOX
	TArray<TCine_Event*> m_aDefaultCineEventArray;
#endif
};

enum EScrollingTexturesEvents
{
	cineScrollingTexturesBegin = 30000,
	cineDiffusePosition = 30001,
	cineDiffuseRotation = 30002,
	cineDiffuseScale = 30003,
	cineSpecularPosition = 30004,
	cineSpecularRotation = 30005,
	cineSpecularScale = 30006,
	cineNormalPosition = 30007,
	cineNormalRotation = 30008,
	cineNormalScale = 30009,
	cineAlphaPosition = 30010,
	cineAlphaRotation = 30011,
	cineAlphaScale = 30012,
	cineScrollingTexturesEnd = 30013
};

#endif
