// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\TXMLPropertyFormatter.h>
#endif
#include "SHV_WpnComWallRecoil.h"
#include "StdDynArray.hpp"
#include "StdSequenceOptimizers.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "ICharacterCapsules.h"
#include "IBreakable.h"
#include "IAnimatedMesh.h"
#include "ICharacter.h"
#undef GetObject
#include "GO.h"
#include "GOTypes.h"
#include "StdAssert.h"
#include "../../Slayer/Standard/PC/StdMathMatrix_pc.hpp"
#include "../../Slayer/Tools/HavokTools/SurfaceMaterial.h"
#include "../../SrcCore/GHavokPhysics/HavokCollisionTests.h"
#include "../GScript_SilentHill/SHV_ScriptMessage.h"








void TWeaponRecoilData::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10ee8bf0 // FUNCTION: SHH360 0x82baa438
{
	f.XML_Attr("SurfaceMaterial", m_surfaceMaterial);
	f.XML_Attr("EnvironmentAttackName", m_environmentAttackName);
}
TWeaponComponentWallRecoil::TWeaponComponentWallRecoil() {} // FUNCTION: SHH 0x10ee8c30 // FUNCTION: SHH360 0x82ba9f98
TWeaponComponentWallRecoil::~TWeaponComponentWallRecoil() {} // FUNCTION: SHH 0x10ee8c90 // FUNCTION: SHH360 0x82baa178

bool TWeaponComponentWallRecoil::IgnoreRecoilOnObject(IObject* pHitObject) // FUNCTION: SHH 0x10ee8cf0 // FUNCTION: SHH360 0x82ba9648
{
	if (rtti_cast<ICharacterCapsules>(pHitObject))
		return true;
	if (rtti_cast<IBreakable>(pHitObject))
		return true;
	if (rtti_cast<IAnimatedMesh>(pHitObject))
		return true;
	return false;
}

void TWeaponComponentWallRecoil::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) // FUNCTION: SHH 0x10ee8d40 // FUNCTION: SHH360 0x82ba96e8
{
	if (GetOwner()->m_currentState != WEAPONSTATE_USE)
		return;
	if (IgnoreRecoilOnObject(params.m_pTouched))
		return;
	IWeapon* pWeapon = GetOwner();
	ASSERT(pWeapon);
	const TBaseProperty* pMaterial = TSurfaceEdgePropertyManager::GetInstance()->GetBaseProperty(params.m_surfaceMaterialId);
	static TIDString idsAny = TIDStringLiteral("Any");
	for (int i = 0, listLength = m_dRecoilList.Length(); i < listLength; ++i)
	{
		if (m_dRecoilList[i].m_surfaceMaterial == idsAny || m_dRecoilList[i].m_surfaceMaterial == pMaterial->m_name)
		{
			if (pWeapon->HasOwner())
			{
				ICharacter* pCharacterHoldingWeapon = rtti_cast<ICharacter>(TGO::GetObject(pWeapon->GetOwnerID(), false));
				if (pCharacterHoldingWeapon)
				{
					TVector pointToWeapon = GetOwner()->Mtx_GetWorld().rl - params.m_contactPoint;
					pointToWeapon.Normalize();
					pointToWeapon *= 5.0f;
					TVector from = params.m_contactPoint - pointToWeapon;
					TVector to = params.m_contactPoint + pointToWeapon;
					physics::tests::TWorldTraceOutput output;
					if (physics::tests::LineTrace(output, from, to, 0x2411c, 0))
					{
						pCharacterHoldingWeapon->m_storedAttackPowerLevel = 0;
						TWallRecoilMessage recoilMessage(output.m_details.contactPoint, output.m_details.normal);
						pCharacterHoldingWeapon->ExecuteScript(TIDStringLiteral("ValidateEnvironmentalAttack"), 0.0f, &recoilMessage);
						if (recoilMessage.m_bReact)
						{
							TGO::EnvironmentalAttack(pCharacterHoldingWeapon, 0, *m_dRecoilList[i].m_environmentAttackName, params.m_contactPoint, 0, 0.0f, true, 0);
						}
					}
				}
			}
			break;
		}
	}
}

void TWeaponComponentWallRecoil::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10ee9330 // FUNCTION: SHH360 0x82baab78
{
	TWeaponComponentBase::XML_Serialize(f);
	f.XML_ElementList("RecoilData", m_dRecoilList);
}

// FUNCTION: SHH 0x10ee9830 ??0?$TArray@UTWeaponRecoilData@@@@QAE@XZ // FUNCTION: SHH360 0x82ba91a8
template TArray<TWeaponRecoilData>::TArray();
// FUNCTION: SHH 0x10ee98b0 ??1?$TArray@UTWeaponRecoilData@@@@UAE@XZ // FUNCTION: SHH360 0x82ba9be8
template TArray<TWeaponRecoilData>::~TArray();
// FUNCTION: SHH 0x10ee99b0 ?OnHeapSwitch@?$TArray@UTWeaponRecoilData@@@@UAEXXZ // FUNCTION: SHH360 0x82ba9200
template void TArray<TWeaponRecoilData>::OnHeapSwitch();
// FUNCTION: SHH 0x10ee99f0 ?OnHeapReset@?$TArray@UTWeaponRecoilData@@@@UAEXXZ // FUNCTION: SHH360 0x82ba9c88
template void TArray<TWeaponRecoilData>::OnHeapReset();
// FUNCTION: SHH 0x10ee9ac0 ??$XML_ElementList@UTWeaponRecoilData@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTWeaponRecoilData@@@@H@Z // FUNCTION: SHH360 0x82baaad8
template void TXMLPropertyFormatter::XML_ElementList<TWeaponRecoilData>(const char*, TArray<TWeaponRecoilData>&, int);
// FUNCTION: SHH 0x10ee9d00 ?At@?$TArray@UTWeaponRecoilData@@@@QAEAAUTWeaponRecoilData@@H@Z // FUNCTION: SHH360 0x82ba9248
template TWeaponRecoilData& TArray<TWeaponRecoilData>::At(int);
// FUNCTION: SHH 0x10ee9df0 ??$Destroy@PAUTWeaponRecoilData@@@opt@@YAXPAUTWeaponRecoilData@@0@Z // FUNCTION: SHH360 0x82ba9a80
template void opt::Destroy<TWeaponRecoilData*>(TWeaponRecoilData*, TWeaponRecoilData*);
// FUNCTION: SHH 0x10eea3e0 ?SetLength@?$TArray@UTWeaponRecoilData@@@@QAEXHABUTWeaponRecoilData@@@Z // FUNCTION: SHH360 0x82baa1c0
template void TArray<TWeaponRecoilData>::SetLength(int, TWeaponRecoilData const&);
// FUNCTION: SHH 0x10eea560 ?Add@?$TArray@UTWeaponRecoilData@@@@QAEHABUTWeaponRecoilData@@@Z // FUNCTION: SHH360 0x82baa2a0
template int TArray<TWeaponRecoilData>::Add(TWeaponRecoilData const&);
// FUNCTION: SHH 0x10eea7c0 ?Erase@?$TArray@UTWeaponRecoilData@@@@QAEXPAUTWeaponRecoilData@@0@Z // FUNCTION: SHH360 0x82ba9ab0
template void TArray<TWeaponRecoilData>::Erase(TWeaponRecoilData*, TWeaponRecoilData*);
// FUNCTION: SHH 0x10eea8c0 ?SetAllocLength@?$TArray@UTWeaponRecoilData@@@@QAEXH@Z // FUNCTION: SHH360 0x82ba9d68
template void TArray<TWeaponRecoilData>::SetAllocLength(int);
// FUNCTION: SHH 0x10eeaa30 ?Expand@?$TArray@UTWeaponRecoilData@@@@AAEXH@Z // FUNCTION: SHH360 0x82ba9e60
template void TArray<TWeaponRecoilData>::Expand(int);
// FUNCTION: SHH 0x10eeaad0 ?Allocate@?$TArray@UTWeaponRecoilData@@@@CAPAUTWeaponRecoilData@@H@Z // FUNCTION: SHH360 0x82ba9460
template TWeaponRecoilData* TArray<TWeaponRecoilData>::Allocate(int);
// FUNCTION: SHH 0x10eeab20 ?MoveToNewBuffer@?$TArray@UTWeaponRecoilData@@@@AAEXXZ // FUNCTION: SHH360 0x82ba9f08
template void TArray<TWeaponRecoilData>::MoveToNewBuffer();
// FUNCTION: SHH 0x10ee9cc0 ??_G?$TArray@UTWeaponRecoilData@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82ba9d18
// FUNCTION: SHH 0x10ee9ea0 ??$XML_ElementList@UTWeaponRecoilData@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTWeaponRecoilData@@@@H@Z // FUNCTION: SHH360 0x82baa4f8
template void TXMLPropertyTextStreamReader::XML_ElementList<TWeaponRecoilData>(TXMLPropertyFormatter&, char const*, TArray<TWeaponRecoilData>&, int);
// FUNCTION: SHH 0x10eea060 ??$XML_ElementList@UTWeaponRecoilData@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTWeaponRecoilData@@@@H@Z // FUNCTION: SHH360 0x82baa678
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TWeaponRecoilData>(TXMLPropertyFormatter&, char const*, TArray<TWeaponRecoilData>&, int);
// FUNCTION: SHH 0x10eea1b0 ??$XML_ElementList@UTWeaponRecoilData@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTWeaponRecoilData@@@@H@Z // FUNCTION: SHH360 0x82baa7c8
template void TXMLPropertyTextStreamWriter::XML_ElementList<TWeaponRecoilData>(TXMLPropertyFormatter&, char const*, TArray<TWeaponRecoilData>&, int);

// Compiler-generated in this object:
// FUNCTION: SHH 0x10ee97f0 ??_GTWeaponComponentWallRecoil@@UAEPAXI@Z // FUNCTION: SHH360 0x82baa390
// FUNCTION: SHH 0x10eea380 ??1TWeaponRecoilData@@QAE@XZ // FUNCTION: SHH360 0x82ba9308
// FUNCTION: SHH 0x10eeaba0 ??$UninitializedCopy@PAUTWeaponRecoilData@@PAU1@@opt@@YAXPAUTWeaponRecoilData@@00@Z // FUNCTION: SHH360 0x82ba9b88
// FUNCTION: SHH 0x10eeac90 ??$MoveOpt@PAUTWeaponRecoilData@@PAU1@@detail@opt@@YAXPAUTWeaponRecoilData@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82ba95c8

// FUNCTION: SHH360 0x82ba9168 ??0TWallRecoilMessage@@QAA@ABUTVector@@0@Z
// FUNCTION: SHH360 0x82ba9220 ?Length@?$TArray@UTWeaponRecoilData@@@@QBAHXZ
// FUNCTION: SHH360 0x82ba9228 ?Begin@?$TArray@UTWeaponRecoilData@@@@QAAPAUTWeaponRecoilData@@XZ
// FUNCTION: SHH360 0x82ba9230 ?End@?$TArray@UTWeaponRecoilData@@@@QAAPAUTWeaponRecoilData@@XZ
// FUNCTION: SHH360 0x82ba92d0 ??0TWeaponRecoilData@@QAA@XZ
// FUNCTION: SHH360 0x82ba9340 ??0TWeaponRecoilData@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82ba9398 ??_GTWeaponRecoilData@@QAAPAXI@Z
// FUNCTION: SHH360 0x82ba93f8 ?Back@?$TArray@UTWeaponRecoilData@@@@QAAAAUTWeaponRecoilData@@XZ
// FUNCTION: SHH360 0x82ba9408 ??4TWeaponRecoilData@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82ba9450 ?IsPtrType@?$type_utils@UTWeaponRecoilData@@@@SA_NXZ
// FUNCTION: SHH360 0x82ba9458 ?IsInGlobalHeap@?$type_utils@UTWeaponRecoilData@@@@SA_NABUTWeaponRecoilData@@@Z
// FUNCTION: SHH360 0x82ba9488 ??$placement_new@UTWeaponRecoilData@@U1@@@YAPAUTWeaponRecoilData@@PAXABU0@@Z
// FUNCTION: SHH360 0x82ba9500 ??A?$TArray@UTWeaponRecoilData@@@@QAAAAUTWeaponRecoilData@@H@Z
// FUNCTION: SHH360 0x82ba9508 ??$DestroyOpt@PAUTWeaponRecoilData@@@detail@opt@@YAXPAUTWeaponRecoilData@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82ba9560 ??$UninitializedCopyOpt@PAUTWeaponRecoilData@@PAU1@@detail@opt@@YAXPAUTWeaponRecoilData@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82ba9bb8 ??$Move@PAUTWeaponRecoilData@@PAU1@@opt@@YAXPAUTWeaponRecoilData@@00@Z
// FUNCTION: SHH360 0x82baa020 ?GetRTTIName@TWeaponComponentWallRecoil@@SAPBDXZ
// FUNCTION: SHH360 0x82baa040 ?GetRTTI@TWeaponComponentWallRecoil@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82baa288 ?Reserve@?$TArray@UTWeaponRecoilData@@@@QAAXH@Z
// FUNCTION: SHH360 0x82baa3f8 ?AddAndGet@?$TArray@UTWeaponRecoilData@@@@QAAAAUTWeaponRecoilData@@ABU2@@Z
// FUNCTION: SHH360 0x82baa498 ??$XML_SerializationDelegate@UTWeaponRecoilData@@@@YAXAAUTWeaponRecoilData@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82baa9d8 ??$XML_ElementList@UTWeaponRecoilData@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTWeaponRecoilData@@@@H@Z

// FUNCTION: SHH360 0x832e0b38 static ??__FidsAny@?8??Event_Bump@TWeaponComponentWallRecoil@@UAAXABUTEventParams_Bump@@AAUTEventOutput_Bump@@@Z@YAXXZ
// FUNCTION: SHH360 0x82ba9098 static ValidateName
