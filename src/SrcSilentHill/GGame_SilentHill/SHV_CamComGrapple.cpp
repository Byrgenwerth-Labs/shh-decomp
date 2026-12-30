#include "SHV_CamComGrapple.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"

#include <limits.h>
#include "ICharacter.h"
#undef GetObject
#include "GO.h"
#include "../../SrcCore/GMesh/GMAnimMeshAHO.h"
#include "../../Slayer/Engine/EAnimation/SceneBoneAnimAPI.h"
#include "StdMathTransform.h"
#include "StdMathTrig.h"
TCamComGrapple::TCamComGrapple() // FUNCTION: SHH 0x10d24d70 // FUNCTION: SHH360 0x82a78058
{
	m_activeBehavior.Reset();
	m_activeBehavior.m_slotFlags = ~0u;
	m_executed = true;
}

TCamComGrapple::~TCamComGrapple() // FUNCTION: SHH 0x10d24e80 // FUNCTION: SHH360 0x82a78298
{
}

void TCamComGrapple::Prop_Serialize(TScriptDef* pScriptDef) // FUNCTION: SHH 0x10d24ee0 // FUNCTION: SHH360 0x82a76570
{
	Parent::Prop_Serialize(pScriptDef);
}

void TCamComGrapple::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d24f00 // FUNCTION: SHH360 0x82a76578
{
}


void TCamComGrapple::Reset(TCamData& camData, float resetTime) // FUNCTION: SHH 0x10d24f10 // FUNCTION: SHH360 0x82a76580
{
}

void TCamComGrapple::GetDebugStrings(TArray<TColorString>& strings) // FUNCTION: SHH 0x10d24f20 // FUNCTION: SHH360 0x82a76588
{
}

static short GetBoneIndex(int objectId, const TIDString& boneName) // FUNCTION: SHH 0x10d24fb0 static GetBoneIndex // FUNCTION: SHH360 0x82a770a0 static GetBoneIndex
{
	if (boneName.IsEmpty())
		return -1;

	ICharacter* c = rtti_cast<ICharacter>(TGO::GetObject(objectId, false));
	if (c)
	{
		int index = TAnimationAPI::Skel_GetBoneIndex(c->m_pMesh->GetSkelInst(), boneName);
		return static_cast<short>(index);
	}
	return -1;
}
static TVector GetBonePosition(int objectId, short index, const TVector& offset) // FUNCTION: SHH 0x10d252c0 static GetBonePosition // FUNCTION: SHH360 0x82a77140 static GetBonePosition
{
	ICharacter* c = rtti_cast<ICharacter>(TGO::GetObject(objectId, false));
	if (c)
	{
		if (index == -1)
		{
			const TMatrix4& mtx = c->Mtx_GetWorld();
			if (offset.IsNonZero())
#ifdef _XBOX
				return mtx * offset;
#else
			{
				TVector v;
				Matrix4Transform(&v, &mtx, &offset);
				return v;
			}
#endif
			return mtx.rl;
		}
		else
		{
			TMatrix4 boneMtx;
			TAnimationAPI::Skel_GetBoneTransformInWorldSpace(c->m_pMesh->GetSkelInst(), index, boneMtx);
			if (offset.IsNonZero())
#ifdef _XBOX
				return boneMtx * offset;
#else
			{
				TVector v;
				Matrix4Transform(&v, &boneMtx, &offset);
				return v;
			}
#endif
			return boneMtx.rl;
		}
	}
	return TVector(0.0f, 0.0f, 0.0f);
}

TCamComGrapple::TBehaviorData::TBehaviorData(TBehaviorType type, int objectId, const TIDString& boneName, const TVector& v) // FUNCTION: SHH 0x10d24f30 // FUNCTION: SHH360 0x82a773d8
	: m_type(type), m_objectId(objectId), m_vector(v), m_roll(0.0f)
{
	m_boneIndex = GetBoneIndex(objectId, boneName);
}
TCamComGrapple::TBehaviorData::TBehaviorData(TBehaviorType type, int objectId, const TIDString& boneName, const TVector& v, float roll) // FUNCTION: SHH 0x10d25040 // FUNCTION: SHH360 0x82a77448
	: m_type(type), m_objectId(objectId), m_vector(v), m_roll(roll)
{
	m_boneIndex = GetBoneIndex(objectId, boneName);
}

void TCamComGrapple::AddBehavior(float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags, const TBehaviorData& data1) // FUNCTION: SHH 0x10d250c0 // FUNCTION: SHH360 0x82a79288
{
	TBehaviorData data2;
	data2.m_type = BEHAVIOR_Undefined;
	AddBehavior(tweenTime, interpolation, priority, slotFlags, data1, data2);
}

void TCamComGrapple::AddBehavior(float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags, const TBehaviorData& data1, const TBehaviorData& data2) // FUNCTION: SHH 0x10d25160 // FUNCTION: SHH360 0x82a79078
{
	if (m_executed)
	{
		ClearBehaviors();
		m_executed = false;
	}
	TBehaviorData _data1 = data1;
	TBehaviorData _data2 = data2;
	if (_data1.m_type == BEHAVIOR_TranslateRelative)
		_data1.m_vector = GetBonePosition(_data1.m_objectId, _data1.m_boneIndex, _data1.m_vector);
	if (_data2.m_type == BEHAVIOR_TranslateRelative)
		_data2.m_vector = GetBonePosition(_data2.m_objectId, _data2.m_boneIndex, _data2.m_vector);

	m_behaviors[priority].Add(TBehavior(_data1, _data2, tweenTime, interpolation, slotFlags));
}

void TCamComGrapple::AddTranslateBehavior(const TVector& delta, float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags) // FUNCTION: SHH 0x10d25540 // FUNCTION: SHH360 0x82a792d8
{
	AddBehavior(tweenTime, interpolation, priority, slotFlags, TBehaviorData(BEHAVIOR_Translate, 0, TIDString(""), delta));
}

void TCamComGrapple::AddTranslateToBehavior(int objectId, const TIDString& boneName, const TVector& boneOffset, float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags) // FUNCTION: SHH 0x10d255e0 // FUNCTION: SHH360 0x82a793b0
{
	AddBehavior(tweenTime, interpolation, priority, slotFlags, TBehaviorData(BEHAVIOR_TranslateTo, objectId, boneName, boneOffset));
}
void TCamComGrapple::AddRotateBehavior(const TVector& rotation, float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags) // FUNCTION: SHH 0x10d25630 // FUNCTION: SHH360 0x82a79468
{
	AddBehavior(tweenTime, interpolation, priority, slotFlags, TBehaviorData(BEHAVIOR_Rotate, 0, TIDString(""), rotation));
}

void TCamComGrapple::AddFocusToBehavior(int objectId, const TIDString& boneName, const TVector& boneOffset, float roll, float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags) // FUNCTION: SHH 0x10d256d0 // FUNCTION: SHH360 0x82a79540
{
	AddBehavior(tweenTime, interpolation, priority, slotFlags, TBehaviorData(BEHAVIOR_FocusTo, objectId, boneName, boneOffset, roll));
}
void TCamComGrapple::AddTranslateToFocusToBehavior(int posObjectId, const TIDString& posBoneName, const TVector& posBoneOffset, int focObjectId, const TIDString& focBoneName, const TVector& focBoneOffset, float roll, float tweenTime, TINTERPTYPE interpolation, int priority, unsigned int slotFlags) // FUNCTION: SHH 0x10d25720 // FUNCTION: SHH360 0x82a791c0
{
	AddBehavior(tweenTime, interpolation, priority, slotFlags, TBehaviorData(BEHAVIOR_TranslateTo, posObjectId, posBoneName, posBoneOffset),
		TBehaviorData(BEHAVIOR_FocusTo, focObjectId, focBoneName, focBoneOffset, roll));
}
bool TCamComGrapple::ExecuteBestBehavior(bool sortByDistance) // FUNCTION: SHH 0x10d25790 // FUNCTION: SHH360 0x82a78920
{
	static TArray<TBehavior*> allowedBehaviors;
	allowedBehaviors.Clear();

	m_executed = true;
	m_firstTick = true;

	int priority;
	for (priority = 0; priority < MaxPriority; ++priority)
	{
		TArray<TBehavior>& behaviors = m_behaviors[priority];
		if (!behaviors.IsEmpty())
		{
			for (int i = 0; i < behaviors.Length(); ++i)
			{
				if ((behaviors[i].m_slotFlags & 0xFFFF) == 0 || ((m_activeBehavior.m_slotFlags & 0xFFFF) & (behaviors[i].m_slotFlags & 0xFFFF)) != 0)
				{
					allowedBehaviors.Add(&behaviors[i]);
					behaviors[i].allowed = true;
				}
			}

			if (sortByDistance)
				allowedBehaviors.Sort((int (*)(TBehavior* const*, TBehavior* const*))TBehavior::SortDistance);

			int i;
			for (i = 0; i < allowedBehaviors.Length(); ++i)
			{
				if (TestCollision(*allowedBehaviors[i]))
				{
					m_activeBehavior = *allowedBehaviors[i];
					allowedBehaviors[i]->active = true;
					break;
				}
				else
				{
					allowedBehaviors[i]->failedCollision = true;
				}
			}

			if (i == allowedBehaviors.Length())
				continue;

			Trigger();
			break;
		}
	}

	if (priority == MaxPriority)
	{
		m_activeBehavior.Reset();
		Trigger();
		return false;
	}

	m_camStartMtx = TGO::GetCamera()->Mtx_GetWorld();
	m_elapsedTime = 0.0f;
	m_modifiedTime = 0.0f;
	m_time.Set(m_activeBehavior.m_interpolation, m_activeBehavior.m_tweenTime);

	return true;
}

void TCamComGrapple::ClearBehaviors() // FUNCTION: SHH 0x10d25b10 // FUNCTION: SHH360 0x82a78330
{
	for (int i = 0; i < MaxPriority; ++i)
		m_behaviors[i].Clear();
}
void TCamComGrapple::Trigger() // FUNCTION: SHH 0x10d25b50 // FUNCTION: SHH360 0x82a76590
{
}

void TCamComGrapple::UnTrigger() // FUNCTION: SHH 0x10d25b60 // FUNCTION: SHH360 0x82a78380
{
	m_activeBehavior.Reset();
	m_activeBehavior.m_slotFlags = -1;
	ClearBehaviors();
}

void TCamComGrapple::ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime) // FUNCTION: SHH 0x10d25b90 // FUNCTION: SHH360 0x82a783c0
{
	m_elapsedTime += TGO::Time_GetModifiedElapsed();
	if (m_elapsedTime > m_activeBehavior.m_tweenTime)
		m_elapsedTime = m_activeBehavior.m_tweenTime;

	m_lastModifiedTime = m_modifiedTime;
	m_modifiedTime = m_time.Get(m_elapsedTime) * m_activeBehavior.m_tweenTime;

	if (m_firstTick)
	{
		m_prevPos = modified.m_pos;
		m_prevFoc = modified.m_foc;
		m_firstTick = false;
	}

	for (int i = 0; i < NUM_BEHAVIORS; ++i)
	{
		switch (m_activeBehavior.m_data[i].m_type)
		{
		case BEHAVIOR_Translate:
			TickBehaviorTranslate(modified, m_activeBehavior.m_data[i]);
			break;
		case BEHAVIOR_TranslateTo:
			TickBehaviorTranslateTo(modified, m_activeBehavior.m_data[i]);
			break;
		case BEHAVIOR_Rotate:
			TickBehaviorRotate(modified, m_activeBehavior.m_data[i]);
			break;
		case BEHAVIOR_FocusTo:
			TickBehaviorFocusTo(modified, m_activeBehavior.m_data[i]);
			break;
		case BEHAVIOR_TranslateRelative:
			TickBehaviorTranslateRelative(modified, m_activeBehavior.m_data[i]);
			break;
		case BEHAVIOR_Undefined:
			break;
		default:
			ASSERT(0);
			break;
		}
	}

	m_prevPos = modified.m_pos;
	m_prevFoc = modified.m_foc;
}

void TCamComGrapple::TickBehaviorTranslate(TCamData& modified, const TBehaviorData& data) // FUNCTION: SHH 0x10d25e00 // FUNCTION: SHH360 0x82a76b10
{
	TVector delta = data.m_vector;
	if (m_activeBehavior.m_tweenTime > 0.0)
		delta *= (m_modifiedTime / m_activeBehavior.m_tweenTime);
	modified.m_pos = m_camStartMtx.rl + delta;
}

void TCamComGrapple::TickBehaviorTranslateTo(TCamData& modified, const TBehaviorData& data) // FUNCTION: SHH 0x10d25ec0 // FUNCTION: SHH360 0x82a774b0
{
	TVector target = GetBonePosition(data.m_objectId, data.m_boneIndex, data.m_vector);
	TVector delta = target - m_prevPos;
	if (m_modifiedTime < m_activeBehavior.m_tweenTime)
		delta *= ((m_modifiedTime - m_lastModifiedTime) / (m_activeBehavior.m_tweenTime - m_lastModifiedTime));
	modified.m_pos = m_prevPos + delta;
}

void TCamComGrapple::TickBehaviorTranslateRelative(TCamData& modified, const TBehaviorData& data) // FUNCTION: SHH 0x10d25fb0 // FUNCTION: SHH360 0x82a76b80
{
	TVector target = data.m_vector;
	TVector delta = target - m_prevPos;
	if (m_modifiedTime < m_activeBehavior.m_tweenTime)
		delta *= ((m_modifiedTime - m_lastModifiedTime) / (m_activeBehavior.m_tweenTime - m_lastModifiedTime));
	modified.m_pos = m_prevPos + delta;
}

void TCamComGrapple::TickBehaviorRotate(TCamData& modified, const TBehaviorData& data) // FUNCTION: SHH 0x10d260c0 // FUNCTION: SHH360 0x82a76c10
{
	float t = 1.0f;
	if (m_activeBehavior.m_tweenTime > 0.0)
		t = m_modifiedTime / m_activeBehavior.m_tweenTime;

	TMatrix4x4 camMatrix;
	camMatrix.Set(m_camStartMtx);
	TTransform trans(camMatrix);
	trans.ApplyRotation(TVector(camMatrix.rx.x, camMatrix.rx.y, camMatrix.rx.z), data.m_vector.x * t);
	trans.GetFullMatrix(camMatrix);
	trans.ApplyRotation(TVector(0.0f, 1.0f, 0.0f), data.m_vector.y * t);
	trans.GetFullMatrix(camMatrix);

	TVector pos = modified.m_pos;
	TVector4 foc4 = TVector4(pos.x, pos.y, pos.z, 1.0f) + camMatrix.rz * 30.0f;
	modified.m_foc = TVector(foc4.x, foc4.y, foc4.z);
	modified.m_roll = data.m_vector.z * t;
}

void TCamComGrapple::TickBehaviorFocusTo(TCamData& modified, const TBehaviorData& data) // FUNCTION: SHH 0x10d26400 // FUNCTION: SHH360 0x82a77588
{
	float t = 1.0f;
	if (m_activeBehavior.m_tweenTime > 0.0)
		t = m_modifiedTime / m_activeBehavior.m_tweenTime;

	TVector target = GetBonePosition(data.m_objectId, data.m_boneIndex, data.m_vector);
	TVector delta = target - modified.m_foc;
	if (m_activeBehavior.m_tweenTime - m_lastModifiedTime > 0.0)
		delta *= ((m_modifiedTime - m_lastModifiedTime) / (m_activeBehavior.m_tweenTime - m_lastModifiedTime));
	modified.m_foc = modified.m_foc + delta;
	modified.m_roll = data.m_roll * t;
}

bool TCamComGrapple::TestCollision(const TBehavior& behavior) const // FUNCTION: SHH 0x10d26560 // FUNCTION: SHH360 0x82a77690
{
	if (behavior.m_slotFlags & SLOTFLAG_NoCollision)
		return true;

	for (int i = 0; i < NUM_BEHAVIORS; ++i)
	{
		TVector p1, p2;
		p1 = TGO::GetCamera()->Mtx_GetWorld().rl;
		switch (behavior.m_data[i].m_type)
		{
		case BEHAVIOR_Undefined:
		case BEHAVIOR_Rotate:
		case BEHAVIOR_FocusTo:
			continue;
		case BEHAVIOR_Translate:
			p2 = p1 + behavior.m_data[i].m_vector;
			break;
		case BEHAVIOR_TranslateTo:
			p2 = GetBonePosition(behavior.m_data[i].m_objectId, behavior.m_data[i].m_boneIndex, behavior.m_data[i].m_vector);
			break;
		case BEHAVIOR_TranslateRelative:
			p2 = behavior.m_data[i].m_vector;
			break;
		}

		if (MathIsEqual(behavior.m_tweenTime, 0.0f, 0.01f))
			p1 = p2;

		TCollision output;
		if (TGO::TestCollision_LineTrace(output, p1, p2, 20.0f, 0x6001c, 0, 0))
			return false;
	}
	return true;
}

int TCamComGrapple::TBehavior::SortDistance(TBehavior** pObject1, TBehavior** pObject2) // FUNCTION: SHH 0x10d26810 // FUNCTION: SHH360 0x82a778a8
{
	TMatrix4 camMtx = TGO::GetCamera()->Mtx_GetWorld();
	float distance[2];
	for (int i = 0; i < 2; ++i)
	{
		TBehavior* b = (i == 0) ? *pObject1 : *pObject2;
		for (int j = 0; j < NUM_BEHAVIORS; ++j)
		{
			const TBehaviorData& data = b->m_data[j];
			if (data.m_type == BEHAVIOR_Translate)
			{
				distance[i] = data.m_vector.LengthSquared();
				break;
			}
			else if (data.m_type == BEHAVIOR_TranslateTo)
			{
				distance[i] = (GetBonePosition(data.m_objectId, data.m_boneIndex, data.m_vector) - camMtx.rl).LengthSquared();
				break;
			}
			else if (data.m_type == BEHAVIOR_TranslateRelative)
			{
				distance[i] = (data.m_vector - camMtx.rl).LengthSquared();
				break;
			}
		}
	}

	if (distance[0] < distance[1])
		return -1;
	else if (distance[0] > distance[1])
		return 1;
	else
		return 0;
}









































// FUNCTION: SHH 0x10d27310 ??_GTCamComGrapple@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a78668
// FUNCTION: SHH 0x10d27460 ??0TBehaviorData@TCamComGrapple@@QAE@ABU01@@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a76ad0
// FUNCTION: SHH 0x10d28060 ??_E?$TArray@UTBehavior@TCamComGrapple@@@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a77c60
// FUNCTION: SHH 0x10d280a0 ??0TBehavior@TCamComGrapple@@QAE@ABU01@@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a76e18
// FUNCTION: SHH 0x10d28160 ??_E?$TArray@PAUTBehavior@TCamComGrapple@@@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a77cb0
#include "SHV_CamComGrapple.h"
#include "StdDynArray.hpp"

// FUNCTION: SHH 0x10d27c60 ??1?$TArray@PAUTBehavior@TCamComGrapple@@@@UAE@XZ // FUNCTION: SHH360 0x82a77b38
template TArray<TCamComGrapple::TBehavior*>::~TArray();
// FUNCTION: SHH 0x10d27d50 ?Clear@?$TArray@PAUTBehavior@TCamComGrapple@@@@QAEXXZ // FUNCTION: SHH360 0x82a77bb0
template void TArray<TCamComGrapple::TBehavior*>::Clear();
// FUNCTION: SHH 0x10d27dd0 ?OnHeapSwitch@?$TArray@PAUTBehavior@TCamComGrapple@@@@UAEXXZ // FUNCTION: SHH360 0x82a76670
template void TArray<TCamComGrapple::TBehavior*>::OnHeapSwitch();
// FUNCTION: SHH 0x10d27e10 ?OnHeapReset@?$TArray@PAUTBehavior@TCamComGrapple@@@@UAEXXZ // FUNCTION: SHH360 0x82a77bf8
template void TArray<TCamComGrapple::TBehavior*>::OnHeapReset();
// FUNCTION: SHH 0x10d27ed0 ?Add@?$TArray@PAUTBehavior@TCamComGrapple@@@@QAEHABQAUTBehavior@TCamComGrapple@@@Z // FUNCTION: SHH360 0x82a786b8
template int TArray<TCamComGrapple::TBehavior*>::Add(TCamComGrapple::TBehavior* const&);
// FUNCTION: SHH 0x10d28030 ?Sort@?$TArray@PAUTBehavior@TCamComGrapple@@@@QAEXP6AHPBQAUTBehavior@TCamComGrapple@@0@Z@Z // FUNCTION: SHH360 0x82a76e08
template void TArray<TCamComGrapple::TBehavior*>::Sort(int (__cdecl*)(TCamComGrapple::TBehavior* const*, TCamComGrapple::TBehavior* const*));
// FUNCTION: SHH 0x10d283b0 ?At@?$TArray@PAUTBehavior@TCamComGrapple@@@@QAEAAPAUTBehavior@TCamComGrapple@@H@Z // FUNCTION: SHH360 0x82a76780

// FUNCTION: SHH 0x10d284a0 ?Sort@?$TArray@PAUTBehavior@TCamComGrapple@@@@QAEXHHP6AHPBQAUTBehavior@TCamComGrapple@@0@Z@Z // FUNCTION: SHH360 0x82a76808
template void TArray<TCamComGrapple::TBehavior*>::Sort(int, int, int (__cdecl*)(TCamComGrapple::TBehavior* const*, TCamComGrapple::TBehavior* const*));
// FUNCTION: SHH 0x10d285b0 ?Expand@?$TArray@PAUTBehavior@TCamComGrapple@@@@AAEXH@Z // FUNCTION: SHH360 0x82a78560
template void TArray<TCamComGrapple::TBehavior*>::Expand(int);
// FUNCTION: SHH 0x10d28650 ?MoveToNewBuffer@?$TArray@PAUTBehavior@TCamComGrapple@@@@AAEXXZ // FUNCTION: SHH360 0x82a77d00
template void TArray<TCamComGrapple::TBehavior*>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d28970 ?SetAllocLength@?$TArray@PAUTBehavior@TCamComGrapple@@@@QAEXH@Z // FUNCTION: SHH360 0x82a77d90
template void TArray<TCamComGrapple::TBehavior*>::SetAllocLength(int);
// FUNCTION: SHH 0x10d28b20 ?Allocate@?$TArray@PAUTBehavior@TCamComGrapple@@@@CAPAPAUTBehavior@TCamComGrapple@@H@Z // FUNCTION: SHH360 0x82a768e8

// FUNCTION: SHH 0x10d28d40 ?Erase@?$TArray@PAUTBehavior@TCamComGrapple@@@@QAEXPAPAUTBehavior@TCamComGrapple@@0@Z // FUNCTION: SHH360 0x82a76fc0
template void TArray<TCamComGrapple::TBehavior*>::Erase(TCamComGrapple::TBehavior**, TCamComGrapple::TBehavior**);

// FUNCTION: SHH 0x10d276d0 ??0?$TArray@UTBehavior@TCamComGrapple@@@@QAE@XZ // FUNCTION: SHH360 0x82a76598
template TArray<TCamComGrapple::TBehavior>::TArray();
// FUNCTION: SHH 0x10d27750 ??1?$TArray@UTBehavior@TCamComGrapple@@@@UAE@XZ // FUNCTION: SHH360 0x82a77a10
template TArray<TCamComGrapple::TBehavior>::~TArray();
// FUNCTION: SHH 0x10d27860 ?Clear@?$TArray@UTBehavior@TCamComGrapple@@@@QAEXXZ // FUNCTION: SHH360 0x82a77a88
template void TArray<TCamComGrapple::TBehavior>::Clear();
// FUNCTION: SHH 0x10d27900 ?OnHeapSwitch@?$TArray@UTBehavior@TCamComGrapple@@@@UAEXXZ // FUNCTION: SHH360 0x82a765f0
template void TArray<TCamComGrapple::TBehavior>::OnHeapSwitch();
// FUNCTION: SHH 0x10d27940 ?OnHeapReset@?$TArray@UTBehavior@TCamComGrapple@@@@UAEXXZ // FUNCTION: SHH360 0x82a77ad0
template void TArray<TCamComGrapple::TBehavior>::OnHeapReset();
// FUNCTION: SHH 0x10d27a20 ?Add@?$TArray@UTBehavior@TCamComGrapple@@@@QAEHABUTBehavior@TCamComGrapple@@@Z // FUNCTION: SHH360 0x82a78fb8
template int TArray<TCamComGrapple::TBehavior>::Add(TCamComGrapple::TBehavior const&);
// FUNCTION: SHH 0x10d281a0 ?At@?$TArray@UTBehavior@TCamComGrapple@@@@QAEAAUTBehavior@TCamComGrapple@@H@Z // FUNCTION: SHH360 0x82a766d8

// FUNCTION: SHH 0x10d28290 ?Expand@?$TArray@UTBehavior@TCamComGrapple@@@@AAEXH@Z // FUNCTION: SHH360 0x82a78f10
template void TArray<TCamComGrapple::TBehavior>::Expand(int);
// FUNCTION: SHH 0x10d28330 ?MoveToNewBuffer@?$TArray@UTBehavior@TCamComGrapple@@@@AAEXXZ // FUNCTION: SHH360 0x82a78798
template void TArray<TCamComGrapple::TBehavior>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d28700 ?SetAllocLength@?$TArray@UTBehavior@TCamComGrapple@@@@QAEXH@Z // FUNCTION: SHH360 0x82a78828
template void TArray<TCamComGrapple::TBehavior>::SetAllocLength(int);
// FUNCTION: SHH 0x10d28860 ?Allocate@?$TArray@UTBehavior@TCamComGrapple@@@@CAPAUTBehavior@TCamComGrapple@@H@Z // FUNCTION: SHH360 0x82a768b8

// FUNCTION: SHH 0x10d28b70 ?Erase@?$TArray@UTBehavior@TCamComGrapple@@@@QAEXPAUTBehavior@TCamComGrapple@@0@Z // FUNCTION: SHH360 0x82a76ef8
template void TArray<TCamComGrapple::TBehavior>::Erase(TCamComGrapple::TBehavior*, TCamComGrapple::TBehavior*);




// FUNCTION: SHH 0x10d27500 ??DTVector4@@QBE?AU0@M@Z
// FUNCTION: SHH 0x10d275e0 ??HTVector4@@QBE?AU0@ABU0@@Z
// FUNCTION: SHH 0x10d288b0 ??$UninitializedCopy@PAUTBehavior@TCamComGrapple@@PAU12@@opt@@YAXPAUTBehavior@TCamComGrapple@@00@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a78608
// FUNCTION: SHH 0x10d28c80 ??$Move@PAUTBehavior@TCamComGrapple@@PAU12@@opt@@YAXPAUTBehavior@TCamComGrapple@@00@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a78638

// FUNCTION: SHH360 0x82a76610 ?Length@?$TArray@UTBehavior@TCamComGrapple@@@@QBAHXZ
// FUNCTION: SHH360 0x82a76618 ??0?$TArray@PAUTBehavior@TCamComGrapple@@@@QAA@XZ
// FUNCTION: SHH360 0x82a76690 ?Length@?$TArray@PAUTBehavior@TCamComGrapple@@@@QBAHXZ
// FUNCTION: SHH360 0x82a76698 ?IsPtrType@?$type_utils@UTBehavior@TCamComGrapple@@@@SA_NXZ
// FUNCTION: SHH360 0x82a766a0 ?IsInGlobalHeap@?$type_utils@UTBehavior@TCamComGrapple@@@@SA_NABUTBehavior@TCamComGrapple@@@Z
// FUNCTION: SHH360 0x82a766a8 ?IsPtrType@?$type_utils@PAUTBehavior@TCamComGrapple@@@@SA_NXZ
// FUNCTION: SHH360 0x82a766b0 ?IsInGlobalHeap@?$type_utils@PAUTBehavior@TCamComGrapple@@@@SA_NPBUTBehavior@TCamComGrapple@@@Z
// FUNCTION: SHH360 0x82a766b8 ?Begin@?$TArray@UTBehavior@TCamComGrapple@@@@QAAPAUTBehavior@TCamComGrapple@@XZ
// FUNCTION: SHH360 0x82a766c0 ?End@?$TArray@UTBehavior@TCamComGrapple@@@@QAAPAUTBehavior@TCamComGrapple@@XZ
// FUNCTION: SHH360 0x82a76760 ?Begin@?$TArray@PAUTBehavior@TCamComGrapple@@@@QAAPAPAUTBehavior@TCamComGrapple@@XZ
// FUNCTION: SHH360 0x82a76768 ?End@?$TArray@PAUTBehavior@TCamComGrapple@@@@QAAPAPAUTBehavior@TCamComGrapple@@XZ
// FUNCTION: SHH360 0x82a768e0 ??$DestroyOpt@PAUTBehavior@TCamComGrapple@@@detail@opt@@YAXPAUTBehavior@TCamComGrapple@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a76910 ??$DestroyOpt@PAPAUTBehavior@TCamComGrapple@@@detail@opt@@YAXPAPAUTBehavior@TCamComGrapple@@0U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a76918 ??$UninitializedCopyOpt@PAPAUTBehavior@TCamComGrapple@@PAPAU12@@detail@opt@@YAXPAPAUTBehavior@TCamComGrapple@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a76940 ??$MoveOpt@PAUTBehavior@TCamComGrapple@@@detail@opt@@YAXPAPAUTBehavior@TCamComGrapple@@00U?$IsPODTag@$00@01@@Z
// FUNCTION: SHH360 0x82a76960 ??0TBehaviorData@TCamComGrapple@@QAA@XZ
// FUNCTION: SHH360 0x82a76dd8 ?IsEmpty@?$TArray@UTBehavior@TCamComGrapple@@@@QBA_NXZ
// FUNCTION: SHH360 0x82a76df8 ??A?$TArray@UTBehavior@TCamComGrapple@@@@QAAAAUTBehavior@TCamComGrapple@@H@Z
// FUNCTION: SHH360 0x82a76e00 ??A?$TArray@PAUTBehavior@TCamComGrapple@@@@QAAAAPAUTBehavior@TCamComGrapple@@H@Z
// FUNCTION: SHH360 0x82a76ec0 ??$Destroy@PAUTBehavior@TCamComGrapple@@@opt@@YAXPAUTBehavior@TCamComGrapple@@0@Z
// FUNCTION: SHH360 0x82a76ec8 ??$Destroy@PAPAUTBehavior@TCamComGrapple@@@opt@@YAXPAPAUTBehavior@TCamComGrapple@@0@Z
// FUNCTION: SHH360 0x82a76ed0 ??$UninitializedCopy@PAPAUTBehavior@TCamComGrapple@@PAPAU12@@opt@@YAXPAPAUTBehavior@TCamComGrapple@@00@Z
// FUNCTION: SHH360 0x82a77068 ??$Move@PAPAUTBehavior@TCamComGrapple@@PAPAU12@@opt@@YAXPAPAUTBehavior@TCamComGrapple@@00@Z
// FUNCTION: SHH360 0x82a77088 ??$placement_new@UTBehavior@TCamComGrapple@@U12@@@YAPAUTBehavior@TCamComGrapple@@PAXABU01@@Z
// FUNCTION: SHH360 0x82a77ea8 ??$UninitializedCopyOpt@PAUTBehavior@TCamComGrapple@@PAU12@@detail@opt@@YAXPAUTBehavior@TCamComGrapple@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a77f80 ??$MoveOpt@PAUTBehavior@TCamComGrapple@@PAU12@@detail@opt@@YAXPAUTBehavior@TCamComGrapple@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a78128 ?GetRTTIName@TCamComGrapple@@SAPBDXZ
// FUNCTION: SHH360 0x82a78160 ?GetRTTI@TCamComGrapple@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x832e0470 static ??__FallowedBehaviors@?1??ExecuteBestBehavior@TCamComGrapple@@QAA_N_N@Z@YAXXZ
