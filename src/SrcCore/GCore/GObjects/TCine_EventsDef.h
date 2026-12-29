#ifndef TCINE_EVENTSDEF_H
#define TCINE_EVENTSDEF_H
struct IObject;
#include "StdMathMatrix.h"
#include "TCoreProperty.h"
#include "StdColor.h"
#include "StdAssert.h"
struct TCineEventData
{





























































































	// Copies restart parent tracking and use the default time scale.
	TCineEventData() : m_tmInitial(true), m_tmLastParent(true), m_pObject(0), m_fTime(0.0f), m_fTimeScale(1.0f), m_fLastParentTime(-1.0f) {} // FUNCTION: SHH 0x10345f30 // FUNCTION: SHH360 0x82400810
	TCineEventData(const TCineEventData& copy) : m_tmInitial(copy.m_tmInitial), m_tmLastParent(true), m_pObject(copy.m_pObject), m_fTime(copy.m_fTime), m_fTimeScale(1.0f), m_fLastParentTime(-1.0f) {}

	TMatrix4 m_tmInitial;
	TMatrix4 m_tmLastParent;
	IObject* m_pObject;
	float m_fTime;
	float m_fTimeScale;
	float m_fLastParentTime;
};







struct TCinematic;
#include "TFactory.h"
// Reconstructed macros for the PC property editor and its event factories.
#ifdef _XBOX
typedef TRTTI TCine_EventBase;
#define CINE_EVENT_BASE(Class, ParentClass) ParentClass
#else
typedef TCorePropertyHandler TCine_EventBase;
#define CINE_EVENT_BASE(Class, ParentClass) TPropertyDef<Class, ParentClass>
#define CINE_FACTORY_DECLARE(Class, ParentClass) \
	static TFactoryItem<TCine_Event, Class, Class, ParentClass> sm_aFactoryItem##Class; \
	virtual TFactoryDef<TCine_Event>& GetFactoryDef() { return sm_aFactoryItem##Class; }
#endif






struct TCine_Event : public TCine_EventBase, public TRefLinkBase
{

	RTTI_DECLARE(TCine_Event, TCine_EventBase) // FUNCTION: SHH 0x107800e0 // FUNCTION: SHH 0x1077ea30 // FUNCTION: SHH 0x10780110 // FUNCTION: SHH 0x10780140 // FUNCTION: SHH360 0x826d9eb0 // FUNCTION: SHH360 0x826d9ee8 // FUNCTION: SHH360 0x826d9f80 // FUNCTION: SHH360 0x826d9b10

	// A copy receives a fresh ID when it is registered.
	TCine_Event() : m_fTime(0.0f), m_nID(0) {} // FUNCTION: SHH 0x107920a0 // FUNCTION: SHH360 0x826d9ac0
	TCine_Event(const TCine_Event& aEvent) : TCine_EventBase(aEvent) { m_fTime = aEvent.m_fTime; m_nID = 0; } // FUNCTION: SHH 0x10792400 // FUNCTION: SHH360 0x826d9fb8

	int GetID() { return m_nID; } // FUNCTION: SHH360 0x826d8988
	void SetID(int nID); // tcine_events.cpp:421
	void NewID(); // tcine_events.cpp:427




	virtual TCine_Event* Duplicate() { ASSERTMSG(false, "This should never be called!"); return 0; } // FUNCTION: SHH 0x1077f8a0 // FUNCTION: SHH360 0x826d9b20
	virtual bool IsEventDataEqual(TCine_Event* pEvent) { ASSERTMSG(false, "This should never be called!"); return false; } // FUNCTION: SHH 0x1077fe40 // FUNCTION: SHH360 0x826d9b98

	virtual int GetEventType() { ASSERTMSG(false, "This should never be called!"); return -1; } // FUNCTION: SHH 0x1077f960 // FUNCTION: SHH360 0x826d9c10
	virtual TRGB GetColor() { ASSERTMSG(false, "This should never be called!"); return TRGB(0.0f, 0.0f, 0.0f); } // FUNCTION: SHH 0x1077fa20 // FUNCTION: SHH360 0x826d9c88

	virtual TString GetDescription() { ASSERTMSG(false, "This should never be called!"); return TString(""); } // FUNCTION: SHH 0x1077fb20 // FUNCTION: SHH360 0x826d9d20
	virtual TString GetValue() { ASSERTMSG(false, "This should never be called!"); return TString(""); } // FUNCTION: SHH 0x1077fc10 // FUNCTION: SHH360 0x826d9db0
	virtual void Serialize(TArchive& aArchive); // override, tcine_events.cpp:433


	virtual bool IsInterpolatedEvent() { return false; } // FUNCTION: SHH 0x1077e770 // FUNCTION: SHH360 0x826d9e40
	virtual bool IsPhaseEvent() { return false; } // FUNCTION: SHH 0x1077e780 // FUNCTION: SHH360 0x826d9e48
	virtual bool IsInstantEvent() { return false; } // FUNCTION: SHH 0x1077ed80 // FUNCTION: SHH360 0x826d9e50

	virtual bool IsJoggable() { return false; } // FUNCTION: SHH 0x1077e790 // FUNCTION: SHH360 0x826d9e58
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime) { return false; } // FUNCTION: SHH 0x1077ed90 // FUNCTION: SHH360 0x826d9e60





	virtual float GetBeginTime() const { return m_fTime; } // FUNCTION: SHH 0x1077e7a0 // FUNCTION: SHH360 0x826d9e68
	virtual float GetEndTime() const { return m_fTime; } // FUNCTION: SHH 0x1077e7c0 // FUNCTION: SHH360 0x826d9e70
	static void OnMapUnload(); // tcine_events.cpp:314
	static void Init(); // tcine_events.cpp:336
	static void Deinit(); // tcine_events.cpp:353
	static void ReleaseEventMap(); // tcine_events.cpp:358
	static bool IsValidEvent(int nEventType); // tcine_events.cpp:118
	static TCine_Event* NewEvent(int nEventType); // tcine_events.cpp:126
	static TCine_Event* FindEvent(int nID); // tcine_events.cpp:373
	static void AddEvent(TCine_Event* pEvent); // tcine_events.cpp:363
	static void RemoveEvent(TCine_Event* pEvent); // tcine_events.cpp:368
	static bool IsValidTime(TCine_Event* pEvent); // tcine_events.cpp:416
	static void AdjustTick(float& fTime, bool bMul); // tcine_events.cpp:393
	static float GetTickTime(); // tcine_events.cpp:388
	static void SetAdjustTickMul(float fMul); // tcine_events.cpp:378
	static float GetAdjustTickMul(); // tcine_events.cpp:383
	float m_fTime; /* +0x018 */
	int m_nID; /* +0x01C */
#ifndef _XBOX
	virtual void Prop_Serialize();
	virtual void OnPropChanged(TCinematic* pCinematic) {} // FUNCTION: SHH 0x1077e7e0
	static TFactoryBase* GetFactoryBase();
	static TArray<TCine_Event*>& GetDefaultCineEventArray();
#endif
};

TArchive& operator<<(TArchive& aArchive, TCine_Event*& pEvent);

#endif
