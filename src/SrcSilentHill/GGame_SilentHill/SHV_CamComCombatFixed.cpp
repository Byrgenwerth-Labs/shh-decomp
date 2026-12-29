// cwd-x360: SrcSilentHill\GGame_SilentHill
// include-x360: ..\..
#ifdef _XBOX
#include <Slayer\standard\StdBitField.h>
#endif
#include <Slayer\standard\TXMLPropertyFormatter.h>
#include "SHV_CamComCombatFixed.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "InstanceManager.h"
#include <limits.h>
#ifdef _XBOX
#include "PC/StdMathMatrix_pc.hpp"
#endif
// include: c:\slayer\PC
#include "../GScript_SilentHill/SHV_ScriptMessage.h"
#ifdef GetObject
#undef GetObject
#endif
#include "GO.h"
#include "ICharacter.h"
#include "../../SrcCore/GCore/TGCoreInterface.h"
#include "CameraTools.h"
#include "StdMathTrig.h"
#include "SHV_ICharacterSilentHill.h"
#include "TMeshInfo.h"
#include "TargetFinder.h"
#include "GCharGrappling.h"
#include "StdBitField.h"
#include "CharScriptImplement.h"
#include "StdColor.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"














TCamComCombatFixed::TCamComCombatFixed() // FUNCTION: SHH 0x10d06490 // FUNCTION: SHH360 0x82a62cc8
	: m_InitialOffset(0.0f, 0.0f, 0.0f), m_InitialFocus(0.0f, 0.0f, 0.0f), m_CameraFocus(0.0f, 0.0f, 0.0f), m_CameraFocusSmoothing(0.0f, 0.0f, 0.0f), m_CameraPosition(0.0f, 0.0f, 0.0f), m_CameraPositionSmoothing(0.0f, 0.0f, 0.0f)
{
}



TCamComCombatFixed::~TCamComCombatFixed() // FUNCTION: SHH 0x10d06670 // FUNCTION: SHH360 0x82a62f58
{
}





void TCamComCombatFixed::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d066e0 // FUNCTION: SHH360 0x82a65088
{
	f.XML_ElementList("CombatSequenceCategory", m_dTargetSequenceCategory, INT_MAX);
	f.XML_ElementList("CombatTarget", m_dTargetOffsets, INT_MAX);
	TCameraControlComponentBase::XML_Serialize(f);
}






void TCamComCombatFixed::Init(ICameraControl* pOwner) // FUNCTION: SHH 0x10d06730 // FUNCTION: SHH360 0x82a60630
{
	TCameraControlComponentBase::Init(pOwner);

	for (int i = 0, Count = m_dTargetOffsets.Length(); i < Count; ++i)
	{
		TCombatTarget& Offset = m_dTargetOffsets[i];
		for (int j = 0, CountJ = Offset.m_dTargetOffsets.Length(); j < CountJ; ++j)
		{
			TCombatTargetOffset& TargetOffset = Offset.m_dTargetOffsets[j];
			for (int k = 0, CountK = m_dTargetSequenceCategory.Length(); k < CountK; ++k)
			{
				TCombatTargetSequenceCategory& TargetCategory = m_dTargetSequenceCategory[k];
				if (TargetOffset.m_Name == TargetCategory.m_Name)
				{
					TargetOffset.m_pCategory = &TargetCategory;
					break;
				}
			}
		}
	}
}









void TCamComCombatFixed::ModifyCameraData(TCamData& modified, TControlInput& input, bool firstTime) // FUNCTION: SHH 0x10d06820 // FUNCTION: SHH360 0x82a60fe8
{	float Elapsed = TGO::Time_GetModifiedElapsed();


	IObject* pObject = TGO::GetPlayer();
	ASSERT( pObject->IsTypeOf( GETID( ICharacter ) ) );
	ICharacter* pPlayer = (ICharacter*)pObject;
	const TMatrix4& PlayerMatrix = pPlayer->Mtx_GetWorld();

	GetOffsets(m_InitialOffset, m_InitialFocus);

	TVector CameraFocus = PlayerMatrix * m_InitialFocus;
	TVector CameraPosition = PlayerMatrix * m_InitialOffset;



	{
		TVector CollisionFoc = PlayerMatrix * m_InitialFocus;
		TVector CollisionPos = PlayerMatrix * m_InitialOffset;

		if (TGO::TestCollision_LineTrace(m_CollisionInfo, CameraFocus, CameraPosition, 4.0f, 0x6001c, 0, 0))
		{
			m_CollisionInfo.t = MClamp(m_CollisionInfo.t, 0.01f, 1.0f);
			CameraPosition = CameraFocus + (CameraPosition - CameraFocus) * m_CollisionInfo.t;
			m_CameraPositionSmoothing.Zero();
		}
		else
		{
			m_CollisionInfo.Reset();
		}
	}

	m_CameraFocus = Smooth(m_CameraFocus, CameraFocus, m_CameraFocusSmoothing, 0.1f, Elapsed);
	m_CameraPosition = Smooth(m_CameraPosition, CameraPosition, m_CameraPositionSmoothing, 0.1f, Elapsed);

	modified.m_foc = m_CameraFocus;
	modified.m_pos = m_CameraPosition;
}






void TCamComCombatFixed::Trigger() // FUNCTION: SHH 0x10d06d10 // FUNCTION: SHH360 0x82a61c50
{
	ResetVariables();
}





void TCamComCombatFixed::Reset(TCamData& camData, float resetTime) // FUNCTION: SHH 0x10d06d30 // FUNCTION: SHH360 0x82a5fc58
{
}















void TCamComCombatFixed::ResetVariables() // FUNCTION: SHH 0x10d06d40 // FUNCTION: SHH360 0x82a61340
{
	m_CameraFocusSmoothing.Zero();
	m_CameraPositionSmoothing.Zero();

	IObject* pObject = TGO::GetPlayer();
	ASSERT( pObject->IsTypeOf( GETID( ICharacter ) ) );
	ICharacter* pPlayer = (ICharacter*)pObject;
	const TMatrix4& PlayerMatrix = pPlayer->Mtx_GetWorld();

	GetOffsets(m_InitialOffset, m_InitialFocus);

	TVector CameraFocus = PlayerMatrix * m_InitialFocus;
	TVector CameraPosition = PlayerMatrix * m_InitialOffset;

	if (TGO::TestCollision_LineTrace(m_CollisionInfo, CameraFocus, CameraPosition, 4.0f, 0x6001c, 0, 0))
	{
		m_CollisionInfo.t = MClamp(m_CollisionInfo.t, 0.01f, 1.0f);
		CameraPosition = CameraFocus + (CameraPosition - CameraFocus) * m_CollisionInfo.t;
	}
	else
	{
		m_CollisionInfo.Reset();
	}

	m_CameraFocus = CameraFocus;
	m_CameraPosition = CameraPosition;
}



















void TCamComCombatFixed::GetOffsets(TVector& Position, TVector& Focus) // FUNCTION: SHH 0x10d070c0 // FUNCTION: SHH360 0x82a60810
{	Position.Set(75.0f, 55.0f, -60.0f);
	Focus.Set(0.0f, 25.0f, 50.0f);

	IObject* pObject = TGO::GetPlayer();
	ASSERT( pObject->IsTypeOf( GETID( ICharacterSilentHill ) ) );
	ICharacterSilentHill* pPlayer = (ICharacterSilentHill*)pObject;

	if (pPlayer->pScriptData && pPlayer->pScriptData->m_pTargetFinder)
	{
		ICharacter* pTargetTemp = pPlayer->pScriptData->m_pTargetFinder->GetCharacterTarget();
		if (!pTargetTemp && pPlayer->pScriptData->m_grappleManager && pPlayer->pScriptData->m_grappleManager->IsGrappling())
		{
			pTargetTemp = pPlayer->pScriptData->m_grappleManager->GetPartner(0);
		}
		if (!pTargetTemp)
		{
			pTargetTemp = rtti_cast<ICharacter>(TGO::GetObject(pPlayer->pScriptData->m_pTargetFinder->GetProspectId(0, 0), false));
		}


		if (pTargetTemp)
		{



			ASSERT( pTargetTemp->IsTypeOf( GETID( ICharacterSilentHill ) ) );
			ICharacterSilentHill* pTarget = (ICharacterSilentHill*)pTargetTemp;
			if (pTarget)
			{
				for (int i = 0, Count = m_dTargetOffsets.Length(); i < Count; ++i)
				{
					TCombatTarget& Offset = m_dTargetOffsets[i];
					if (Offset.m_Name == TIDString(pTarget->pBaseInformation->m_ScriptName))
					{
						for (int j = 0, CountJ = Offset.m_dTargetOffsets.Length(); j < CountJ; ++j)
						{
							TCombatTargetOffset& TargetOffset = Offset.m_dTargetOffsets[j];
							if (!TargetOffset.m_pCategory)
								continue;

							if (TargetOffset.m_pCategory->m_Category.IsZero() || pTarget->pState->IsCurCategory(TargetOffset.m_pCategory->m_Category))
							{
								Position = TargetOffset.m_PositionOffset;
								Focus = TargetOffset.m_FocusOffset;
								return;
							}
						}
						break;
					}
				}
			}
		}
	}
}







void TCamComCombatFixed::GetDebugStrings(TArray<TColorString>& dStrings) // FUNCTION: SHH 0x10d07550 // FUNCTION: SHH360 0x82a62608
{



	dStrings.Add(TColorString(g_colorCyan, "    << COMBAT FIXED >>"));

	IObject* pObject = TGO::GetPlayer();
	ASSERT( pObject->IsTypeOf( GETID( ICharacterSilentHill ) ) );
	ICharacterSilentHill* pPlayer = (ICharacterSilentHill*)pObject;

	if (pPlayer->pScriptData && pPlayer->pScriptData->m_pTargetFinder)
	{
		ICharacter* pTargetTemp = pPlayer->pScriptData->m_pTargetFinder->GetCharacterTarget();
		if (!pTargetTemp && pPlayer->pScriptData->m_grappleManager && pPlayer->pScriptData->m_grappleManager->IsGrappling())
		{
			pTargetTemp = pPlayer->pScriptData->m_grappleManager->GetPartner(0);
		}
		if (!pTargetTemp)
		{
			pTargetTemp = rtti_cast<ICharacter>(TGO::GetObject(pPlayer->pScriptData->m_pTargetFinder->GetProspectId(0, 0), false));
		}

		if (pTargetTemp)
		{




			ASSERT( pTargetTemp->IsTypeOf( GETID( ICharacterSilentHill ) ) );
			ICharacterSilentHill* pTarget = (ICharacterSilentHill*)pTargetTemp;
			if (pTarget)
			{
				dStrings.Add(TColorString(g_colorWhite, TString("      Target %s", pTarget->pBaseInformation->m_ScriptName)));
			}
		}
		else
		{
			dStrings.Add(TColorString(g_colorWhite, "      No Target"));
		}
	}

	if (m_CollisionInfo.detected)
	{
		dStrings.Add(TColorString(g_colorRed, TString("      Collision:  YES")));
		dStrings.Add(TColorString(g_colorRed, TString("      Collision Normal: <%.3f %.3f %.3f>", m_CollisionInfo.normal.x, m_CollisionInfo.normal.y, m_CollisionInfo.normal.z)));
		dStrings.Add(TColorString(g_colorRed, TString("      Collision Point: <%.3f %.3f %.3f>", m_CollisionInfo.contactPoint.x, m_CollisionInfo.contactPoint.y, m_CollisionInfo.contactPoint.z)));
	}
	else
	{
		dStrings.Add(TColorString(g_colorWhite, TString("      Collision:  NO")));
	}

	TRnd3DPrim::Sphere(m_CameraFocus, 4.0f, TRGBA(1.0f, 0.9f, 0.9f, 0.9f), 12, 12, false, false, -1);
	TRnd3DPrim::Sphere(m_CameraPosition, 4.0f, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), 12, 12, false, false, -1);
}







void TCamComCombatFixed::ReceiveMessage(int MessageId, TScriptMessage* pScriptMessage) // FUNCTION: SHH 0x10d07ec0 // FUNCTION: SHH360 0x82a5fc60
{
	if (pScriptMessage)
		MessageId = pScriptMessage->m_MessageId;

	// The original normalizes the message ID before an empty dispatch.
	switch (MessageId)
	{
	}
}















TCamComCombatFixed::TCombatTargetSequenceCategory::TCombatTargetSequenceCategory() // FUNCTION: SHH 0x10d07ef0 // FUNCTION: SHH360 0x82a60b20
{
}





void TCamComCombatFixed::TCombatTargetSequenceCategory::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d07f60 // FUNCTION: SHH360 0x82a62fa8
{
	f.XML_Attr("Name", m_Name);
	f.XML_Attr("Categories", Categories);

	if (f.XML_IsReading() && StrLen(*Categories))
	{
		char buffer[256];
		StrCpy(buffer, *Categories);
		TOpCharArray::RemoveCharacter(buffer, ' ');
		const char* pScan = buffer;
		int nString = TOpCharArray::GetDelimited_Count(pScan, ",");
		for (int i = 0; i < nString; ++i)
		{
			char myString[256];
			TOpCharArray::GetDelimited_Value(myString, pScan, ",", 256);
			unsigned int value = TGCoreInterface::GetGCoreInterface()->SequenceCategoryToBit(myString);
			if (value)
			{
				m_Category.Set(value);
			}
		}
	}
}

















TCamComCombatFixed::TCombatTargetOffset::TCombatTargetOffset() : m_PositionOffset(0.0f, 0.0f, 0.0f), m_FocusOffset(0.0f, 0.0f, 0.0f), m_pCategory(0) // FUNCTION: SHH 0x10d080f0 // FUNCTION: SHH360 0x82a60328
{
}





void TCamComCombatFixed::TCombatTargetOffset::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d08190 // FUNCTION: SHH360 0x82a638c0
{
	f.XML_Attr("Name", m_Name);
	f.XML_Element("PositionOffset", m_PositionOffset, 0, "id");
	f.XML_Element("FocusOffset", m_FocusOffset, 0, "id");
}













TCamComCombatFixed::TCombatTarget::TCombatTarget() // FUNCTION: SHH 0x10d08200 // FUNCTION: SHH360 0x82a61c58
{
}





void TCamComCombatFixed::TCombatTarget::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10d08250 // FUNCTION: SHH360 0x82a646f8
{
	f.XML_Attr("Name", m_Name);
	f.XML_ElementList("CombatTargetOffset", m_dTargetOffsets, INT_MAX);
}


// FUNCTION: SHH 0x10d08cd0 ??_GTCamComCombatFixed@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a63218
// FUNCTION: SHH 0x10d099c0 ??_G?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a61888
// FUNCTION: SHH 0x10d09b00 ??_G?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a618d8
// FUNCTION: SHH 0x10d09b40 ??_G?$TArray@UTCombatTarget@TCamComCombatFixed@@@@UAEPAXI@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a62bd0
// FUNCTION: SHH 0x10d0ae60 ??1TCombatTargetSequenceCategory@TCamComCombatFixed@@QAE@XZ // Body requires reconstruction.  // FUNCTION: SHH360 0x82a5ffe0
// FUNCTION: SHH 0x10d0aec0 ??1TCombatTarget@TCamComCombatFixed@@QAE@XZ // Body requires reconstruction.  // FUNCTION: SHH360 0x82a61928
// FUNCTION: SHH 0x10d0af20 ??1TCombatTargetOffset@TCamComCombatFixed@@QAE@XZ // Body requires reconstruction.  // FUNCTION: SHH360 0x82a60018
// FUNCTION: SHH 0x10d0b340 ??0TCombatTargetOffset@TCamComCombatFixed@@QAE@ABU01@@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a60440
// FUNCTION: SHH 0x10d0b410 ??0TCombatTargetSequenceCategory@TCamComCombatFixed@@QAE@ABU01@@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a60070
// FUNCTION: SHH 0x10d0c5c0 ??4TCombatTargetSequenceCategory@TCamComCombatFixed@@QAEAAU01@ABU01@@Z // Body requires reconstruction.  // FUNCTION: SHH360 0x82a601e8
// FUNCTION: SHH 0x10d08ea0 ??0?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAE@XZ // FUNCTION: SHH360 0x82a5fce8
template TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::TArray();
// FUNCTION: SHH 0x10d08f20 ??1?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@UAE@XZ // FUNCTION: SHH360 0x82a61758
template TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::~TArray();
// FUNCTION: SHH 0x10d09020 ?OnHeapSwitch@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@UAEXXZ // FUNCTION: SHH360 0x82a5fd40
template void TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::OnHeapSwitch();
// FUNCTION: SHH 0x10d09060 ?OnHeapReset@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@UAEXXZ // FUNCTION: SHH360 0x82a617f8
template void TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::OnHeapReset();
// FUNCTION: SHH 0x10d09cd0 ?At@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEAAUTCombatTargetSequenceCategory@TCamComCombatFixed@@H@Z // FUNCTION: SHH360 0x82a5feb0
template TCamComCombatFixed::TCombatTargetSequenceCategory& TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::At(int);
// FUNCTION: SHH 0x10d0b080 ?SetLength@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEXHABUTCombatTargetSequenceCategory@TCamComCombatFixed@@@Z // FUNCTION: SHH360 0x82a61cc8
template void TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::SetLength(int, TCamComCombatFixed::TCombatTargetSequenceCategory const&);
// FUNCTION: SHH 0x10d0bb30 ?Add@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEHABUTCombatTargetSequenceCategory@TCamComCombatFixed@@@Z // FUNCTION: SHH360 0x82a61f80
template int TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::Add(TCamComCombatFixed::TCombatTargetSequenceCategory const&);
// FUNCTION: SHH 0x10d0bd10 ?Erase@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEXPAUTCombatTargetSequenceCategory@TCamComCombatFixed@@0@Z // FUNCTION: SHH360 0x82a60cd0
template void TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::Erase(TCamComCombatFixed::TCombatTargetSequenceCategory*, TCamComCombatFixed::TCombatTargetSequenceCategory*);
// FUNCTION: SHH 0x10d0be00 ?SetAllocLength@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAEXH@Z // FUNCTION: SHH360 0x82a619c0
template void TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::SetAllocLength(int);
// FUNCTION: SHH 0x10d0bfb0 ?Expand@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@AAEXH@Z // FUNCTION: SHH360 0x82a61ab8
template void TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::Expand(int);
// FUNCTION: SHH 0x10d0c950 ?Allocate@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@CAPAUTCombatTargetSequenceCategory@TCamComCombatFixed@@H@Z // FUNCTION: SHH360 0x82a602a0
template TCamComCombatFixed::TCombatTargetSequenceCategory* TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::Allocate(int);
// FUNCTION: SHH 0x10d0c9a0 ?MoveToNewBuffer@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@AAEXXZ // FUNCTION: SHH360 0x82a61bc0
template void TArray<TCamComCombatFixed::TCombatTargetSequenceCategory>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d08d10 ??0?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAE@XZ // FUNCTION: SHH360 0x82a5fc68
template TArray<TCamComCombatFixed::TCombatTargetOffset>::TArray();
// FUNCTION: SHH 0x10d08d90 ?OnHeapSwitch@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@UAEXXZ // FUNCTION: SHH360 0x82a5fcc0
template void TArray<TCamComCombatFixed::TCombatTargetOffset>::OnHeapSwitch();
// FUNCTION: SHH 0x10d08dd0 ?OnHeapReset@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@UAEXXZ // FUNCTION: SHH360 0x82a616c8
template void TArray<TCamComCombatFixed::TCombatTargetOffset>::OnHeapReset();
// FUNCTION: SHH 0x10d09a00 ??1?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@UAE@XZ // FUNCTION: SHH360 0x82a61628
template TArray<TCamComCombatFixed::TCombatTargetOffset>::~TArray();
// FUNCTION: SHH 0x10d09b80 ?At@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAEAAUTCombatTargetOffset@TCamComCombatFixed@@H@Z // FUNCTION: SHH360 0x82a5fe08
template TCamComCombatFixed::TCombatTargetOffset& TArray<TCamComCombatFixed::TCombatTargetOffset>::At(int);
// FUNCTION: SHH 0x10d0af40 ?SetLength@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAEXHABUTCombatTargetOffset@TCamComCombatFixed@@@Z // FUNCTION: SHH360 0x82a62118
template void TArray<TCamComCombatFixed::TCombatTargetOffset>::SetLength(int, TCamComCombatFixed::TCombatTargetOffset const&);
// FUNCTION: SHH 0x10d0b4e0 ??0?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82a63118
template TArray<TCamComCombatFixed::TCombatTargetOffset>::TArray(TArray<TCamComCombatFixed::TCombatTargetOffset> const&);
// FUNCTION: SHH 0x10d0b5b0 ?Add@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAEHABUTCombatTargetOffset@TCamComCombatFixed@@@Z // FUNCTION: SHH360 0x82a62428
template int TArray<TCamComCombatFixed::TCombatTargetOffset>::Add(TCamComCombatFixed::TCombatTargetOffset const&);
// FUNCTION: SHH 0x10d0b7d0 ?Erase@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAEXPAUTCombatTargetOffset@TCamComCombatFixed@@0@Z // FUNCTION: SHH360 0x82a60bc8
template void TArray<TCamComCombatFixed::TCombatTargetOffset>::Erase(TCamComCombatFixed::TCombatTargetOffset*, TCamComCombatFixed::TCombatTargetOffset*);
// FUNCTION: SHH 0x10d0b920 ?SetAllocLength@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAEXH@Z // Record move/copy helper stack layout differs from retail. // FUNCTION: SHH360 0x82a61de0
template void TArray<TCamComCombatFixed::TCombatTargetOffset>::SetAllocLength(int);
// FUNCTION: SHH 0x10d0ba90 ?Expand@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@AAEXH@Z // FUNCTION: SHH360 0x82a61ed8
template void TArray<TCamComCombatFixed::TCombatTargetOffset>::Expand(int);
// FUNCTION: SHH 0x10d0c650 ??4?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAEAAU0@ABU0@@Z // FUNCTION: SHH360 0x82a63188
template TArray<TCamComCombatFixed::TCombatTargetOffset>& TArray<TCamComCombatFixed::TCombatTargetOffset>::operator=(TArray<TCamComCombatFixed::TCombatTargetOffset> const&);
// FUNCTION: SHH 0x10d0c730 ?Add@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAEXABU1@@Z // FUNCTION: SHH360 0x82a62c60
template void TArray<TCamComCombatFixed::TCombatTargetOffset>::Add(TArray<TCamComCombatFixed::TCombatTargetOffset> const&);
// FUNCTION: SHH 0x10d0c7c0 ?Allocate@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@CAPAUTCombatTargetOffset@TCamComCombatFixed@@H@Z // FUNCTION: SHH360 0x82a60278
template TCamComCombatFixed::TCombatTargetOffset* TArray<TCamComCombatFixed::TCombatTargetOffset>::Allocate(int);
// FUNCTION: SHH 0x10d0c810 ?MoveToNewBuffer@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@AAEXXZ // FUNCTION: SHH360 0x82a62058
template void TArray<TCamComCombatFixed::TCombatTargetOffset>::MoveToNewBuffer();
// FUNCTION: SHH 0x10d0cca0 ?Reset@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAEXXZ // FUNCTION: SHH360 0x82a60e28
template void TArray<TCamComCombatFixed::TCombatTargetOffset>::Reset();
// FUNCTION: SHH 0x10d09130 ??0?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAE@XZ // FUNCTION: SHH360 0x82a5fd68
template TArray<TCamComCombatFixed::TCombatTarget>::TArray();
// FUNCTION: SHH 0x10d091b0 ??1?$TArray@UTCombatTarget@TCamComCombatFixed@@@@UAE@XZ // FUNCTION: SHH360 0x82a62aa0
template TArray<TCamComCombatFixed::TCombatTarget>::~TArray();
// FUNCTION: SHH 0x10d092b0 ?OnHeapSwitch@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@UAEXXZ // FUNCTION: SHH360 0x82a5fdc0
template void TArray<TCamComCombatFixed::TCombatTarget>::OnHeapSwitch();
// FUNCTION: SHH 0x10d092f0 ?OnHeapReset@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@UAEXXZ // FUNCTION: SHH360 0x82a62b40
template void TArray<TCamComCombatFixed::TCombatTarget>::OnHeapReset();
// FUNCTION: SHH 0x10d09e70 ?At@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEAAUTCombatTarget@TCamComCombatFixed@@H@Z // FUNCTION: SHH360 0x82a5ff58
template TCamComCombatFixed::TCombatTarget& TArray<TCamComCombatFixed::TCombatTarget>::At(int);
// FUNCTION: SHH 0x10d0b1c0 ?SetLength@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEXHABUTCombatTarget@TCamComCombatFixed@@@Z // FUNCTION: SHH360 0x82a64760
template void TArray<TCamComCombatFixed::TCombatTarget>::SetLength(int, TCamComCombatFixed::TCombatTarget const&);
// FUNCTION: SHH 0x10d0c050 ?Add@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEHABUTCombatTarget@TCamComCombatFixed@@@Z // FUNCTION: SHH360 0x82a64888
template int TArray<TCamComCombatFixed::TCombatTarget>::Add(TCamComCombatFixed::TCombatTarget const&);
// FUNCTION: SHH 0x10d0c2b0 ?Erase@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEXPAUTCombatTarget@TCamComCombatFixed@@0@Z // FUNCTION: SHH360 0x82a63a40
template void TArray<TCamComCombatFixed::TCombatTarget>::Erase(TCamComCombatFixed::TCombatTarget*, TCamComCombatFixed::TCombatTarget*);
// FUNCTION: SHH 0x10d0c3b0 ?SetAllocLength@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAEXH@Z // FUNCTION: SHH360 0x82a644c8
template void TArray<TCamComCombatFixed::TCombatTarget>::SetAllocLength(int);
// FUNCTION: SHH 0x10d0c520 ?Expand@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@AAEXH@Z // FUNCTION: SHH360 0x82a645c0
template void TArray<TCamComCombatFixed::TCombatTarget>::Expand(int);
// FUNCTION: SHH 0x10d0cae0 ?Allocate@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@CAPAUTCombatTarget@TCamComCombatFixed@@H@Z // FUNCTION: SHH360 0x82a602c8
template TCamComCombatFixed::TCombatTarget* TArray<TCamComCombatFixed::TCombatTarget>::Allocate(int);
// FUNCTION: SHH 0x10d0cb30 ?MoveToNewBuffer@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@AAEXXZ // FUNCTION: SHH360 0x82a64668
template void TArray<TCamComCombatFixed::TCombatTarget>::MoveToNewBuffer();

// FUNCTION: SHH 0x10d093c0 ??$XML_ElementList@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@H@Z // FUNCTION: SHH360 0x82a63930
// FUNCTION: SHH 0x10d095c0 ??$XML_ElementList@UTCombatTarget@TCamComCombatFixed@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCombatTarget@TCamComCombatFixed@@@@H@Z // FUNCTION: SHH360 0x82a64fe8
// FUNCTION: SHH 0x10d097c0 ??$XML_ElementList@UTCombatTargetOffset@TCamComCombatFixed@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@H@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a64428
#include "XMLDataLoader.hpp"
template void TXMLPropertyFormatter::XML_ElementList<TCamComCombatFixed::TCombatTargetOffset>(char const*, TArray<TCamComCombatFixed::TCombatTargetOffset>&, int);
// FUNCTION: SHH 0x10d09c70 ??$Destroy@PAUTCombatTargetOffset@TCamComCombatFixed@@@opt@@YAXPAUTCombatTargetOffset@TCamComCombatFixed@@0@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a60b68
// FUNCTION: SHH 0x10d09dc0 ??$Destroy@PAUTCombatTargetSequenceCategory@TCamComCombatFixed@@@opt@@YAXPAUTCombatTargetSequenceCategory@TCamComCombatFixed@@0@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a60b98
// FUNCTION: SHH 0x10d09f60 ??$Destroy@PAUTCombatTarget@TCamComCombatFixed@@@opt@@YAXPAUTCombatTarget@TCamComCombatFixed@@0@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a620e8
// FUNCTION: SHH 0x10d0a010 ??$XML_ElementList@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@H@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a63288
// FUNCTION: SHH 0x10d0a1b0 ??$XML_ElementList@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@H@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a633f0
// FUNCTION: SHH 0x10d0a2e0 ??$XML_ElementList@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@H@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a63528
// FUNCTION: SHH 0x10d0a4b0 ??$XML_ElementList@UTCombatTarget@TCamComCombatFixed@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTarget@TCamComCombatFixed@@@@H@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a64e38
// FUNCTION: SHH 0x10d0a670 ??$XML_ElementList@UTCombatTarget@TCamComCombatFixed@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTarget@TCamComCombatFixed@@@@H@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a64960
// FUNCTION: SHH 0x10d0a7a0 ??$XML_ElementList@UTCombatTarget@TCamComCombatFixed@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTarget@TCamComCombatFixed@@@@H@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a64ad8
// FUNCTION: SHH 0x10d0a970 ??$XML_ElementList@UTCombatTargetOffset@TCamComCombatFixed@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@H@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a63ce8
template void TXMLPropertyTextStreamReader::XML_ElementList<TCamComCombatFixed::TCombatTargetOffset>(TXMLPropertyFormatter&, char const*, TArray<TCamComCombatFixed::TCombatTargetOffset>&, int);
// FUNCTION: SHH 0x10d0ab40 ??$XML_ElementList@UTCombatTargetOffset@TCamComCombatFixed@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@H@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a63eb8
template void TXMLPropertyBinaryStreamReader::XML_ElementList<TCamComCombatFixed::TCombatTargetOffset>(TXMLPropertyFormatter&, char const*, TArray<TCamComCombatFixed::TCombatTargetOffset>&, int);
// FUNCTION: SHH 0x10d0ac90 ??$XML_ElementList@UTCombatTargetOffset@TCamComCombatFixed@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@H@Z // Not emitted by the reconstructed callers. // FUNCTION: SHH360 0x82a64048
template void TXMLPropertyTextStreamWriter::XML_ElementList<TCamComCombatFixed::TCombatTargetOffset>(TXMLPropertyFormatter&, char const*, TArray<TCamComCombatFixed::TCombatTargetOffset>&, int);
// FUNCTION: SHH 0x10d0c890 ??$UninitializedCopy@PAUTCombatTargetOffset@TCamComCombatFixed@@PAU12@@opt@@YAXPAUTCombatTargetOffset@TCamComCombatFixed@@00@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a61b60
// FUNCTION: SHH 0x10d0ca20 ??$UninitializedCopy@PAUTCombatTargetSequenceCategory@TCamComCombatFixed@@PAU12@@opt@@YAXPAUTCombatTargetSequenceCategory@TCamComCombatFixed@@00@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a60dc8
// FUNCTION: SHH 0x10d0cbb0 ??$UninitializedCopy@PAUTCombatTarget@TCamComCombatFixed@@PAU12@@opt@@YAXPAUTCombatTarget@TCamComCombatFixed@@00@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a643c8
// FUNCTION: SHH 0x10d0cd60 ??$Add@PBUTCombatTargetOffset@TCamComCombatFixed@@@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAEXPBUTCombatTargetOffset@TCamComCombatFixed@@0@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a625c8
// FUNCTION: SHH 0x10d0cda0 ??$MoveOpt@PAUTCombatTargetOffset@TCamComCombatFixed@@PAU12@@detail@opt@@YAXPAUTCombatTargetOffset@TCamComCombatFixed@@00U?$IsPODTag@$0A@@01@@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a60f40
// FUNCTION: SHH 0x10d0ce60 ??$MoveOpt@PAUTCombatTargetSequenceCategory@TCamComCombatFixed@@PAU12@@detail@opt@@YAXPAUTCombatTargetSequenceCategory@TCamComCombatFixed@@00U?$IsPODTag@$0A@@01@@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a60520
// FUNCTION: SHH 0x10d0cf50 ??$MoveOpt@PAUTCombatTarget@TCamComCombatFixed@@PAU12@@detail@opt@@YAXPAUTCombatTarget@TCamComCombatFixed@@00U?$IsPODTag@$0A@@01@@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a63bf8
// FUNCTION: SHH 0x10d0d070 ??$placement_new@UTCombatTargetSequenceCategory@TCamComCombatFixed@@U12@@@YAPAUTCombatTargetSequenceCategory@TCamComCombatFixed@@PAXABU01@@Z // Awaiting the owning inline or template body. // FUNCTION: SHH360 0x82a60310

// FUNCTION: SHH 0x10d082a0 static ValidateName // FUNCTION: SHH360 0x82a5fb88 static ValidateName

// FUNCTION: SHH360 0x82a5fce0 ?Length@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QBAHXZ
// FUNCTION: SHH360 0x82a5fd60 ?Length@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QBAHXZ
// FUNCTION: SHH360 0x82a5fde0 ?Length@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QBAHXZ
// FUNCTION: SHH360 0x82a5fde8 ?Begin@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAAPAUTCombatTargetOffset@TCamComCombatFixed@@XZ
// FUNCTION: SHH360 0x82a5fdf0 ?End@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAAPAUTCombatTargetOffset@TCamComCombatFixed@@XZ
// FUNCTION: SHH360 0x82a5fe90 ?Begin@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAAPAUTCombatTargetSequenceCategory@TCamComCombatFixed@@XZ
// FUNCTION: SHH360 0x82a5fe98 ?End@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAAPAUTCombatTargetSequenceCategory@TCamComCombatFixed@@XZ
// FUNCTION: SHH360 0x82a5ff38 ?Begin@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAAPAUTCombatTarget@TCamComCombatFixed@@XZ
// FUNCTION: SHH360 0x82a5ff40 ?End@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAAPAUTCombatTarget@TCamComCombatFixed@@XZ
// FUNCTION: SHH360 0x82a60020 ??_GTCombatTargetOffset@TCamComCombatFixed@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a600e0 ??_GTCombatTargetSequenceCategory@TCamComCombatFixed@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a60140 ?Back@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAAAAUTCombatTargetOffset@TCamComCombatFixed@@XZ
// FUNCTION: SHH360 0x82a60150 ?Back@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAAAAUTCombatTargetSequenceCategory@TCamComCombatFixed@@XZ
// FUNCTION: SHH360 0x82a60160 ?Back@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAAAAUTCombatTarget@TCamComCombatFixed@@XZ
// FUNCTION: SHH360 0x82a60170 ??4TCombatTargetOffset@TCamComCombatFixed@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x82a60248 ?IsPtrType@?$type_utils@UTCombatTargetOffset@TCamComCombatFixed@@@@SA_NXZ
// FUNCTION: SHH360 0x82a60250 ?IsInGlobalHeap@?$type_utils@UTCombatTargetOffset@TCamComCombatFixed@@@@SA_NABUTCombatTargetOffset@TCamComCombatFixed@@@Z
// FUNCTION: SHH360 0x82a60258 ?IsPtrType@?$type_utils@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@SA_NXZ
// FUNCTION: SHH360 0x82a60260 ?IsInGlobalHeap@?$type_utils@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@SA_NABUTCombatTargetSequenceCategory@TCamComCombatFixed@@@Z
// FUNCTION: SHH360 0x82a60268 ?IsPtrType@?$type_utils@UTCombatTarget@TCamComCombatFixed@@@@SA_NXZ
// FUNCTION: SHH360 0x82a60270 ?IsInGlobalHeap@?$type_utils@UTCombatTarget@TCamComCombatFixed@@@@SA_NABUTCombatTarget@TCamComCombatFixed@@@Z
// FUNCTION: SHH360 0x82a602f0 ?Begin@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QBAPBUTCombatTargetOffset@TCamComCombatFixed@@XZ
// FUNCTION: SHH360 0x82a602f8 ?End@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QBAPBUTCombatTargetOffset@TCamComCombatFixed@@XZ
// FUNCTION: SHH360 0x82a60380 ??A?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAAAAUTCombatTargetOffset@TCamComCombatFixed@@H@Z
// FUNCTION: SHH360 0x82a60388 ??A?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAAAAUTCombatTargetSequenceCategory@TCamComCombatFixed@@H@Z
// FUNCTION: SHH360 0x82a60390 ??A?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAAAAUTCombatTarget@TCamComCombatFixed@@H@Z
// FUNCTION: SHH360 0x82a60398 ??$DestroyOpt@PAUTCombatTargetOffset@TCamComCombatFixed@@@detail@opt@@YAXPAUTCombatTargetOffset@TCamComCombatFixed@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a603e8 ??$DestroyOpt@PAUTCombatTargetSequenceCategory@TCamComCombatFixed@@@detail@opt@@YAXPAUTCombatTargetSequenceCategory@TCamComCombatFixed@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a60498 ??$UninitializedCopyOpt@PAUTCombatTargetSequenceCategory@TCamComCombatFixed@@PAU12@@detail@opt@@YAXPAUTCombatTargetSequenceCategory@TCamComCombatFixed@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a605c8 ??$placement_new@UTCombatTargetOffset@TCamComCombatFixed@@U12@@@YAPAUTCombatTargetOffset@TCamComCombatFixed@@PAXABU01@@Z
// FUNCTION: SHH360 0x82a60df8 ??$Move@PAUTCombatTargetSequenceCategory@TCamComCombatFixed@@PAU12@@opt@@YAXPAUTCombatTargetSequenceCategory@TCamComCombatFixed@@00@Z
// FUNCTION: SHH360 0x82a60eb8 ??$UninitializedCopyOpt@PAUTCombatTargetOffset@TCamComCombatFixed@@PAU12@@detail@opt@@YAXPAUTCombatTargetOffset@TCamComCombatFixed@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a61960 ??_GTCombatTarget@TCamComCombatFixed@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a61b90 ??$Move@PAUTCombatTargetOffset@TCamComCombatFixed@@PAU12@@opt@@YAXPAUTCombatTargetOffset@TCamComCombatFixed@@00@Z
// FUNCTION: SHH360 0x82a61d70 ?Reserve@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a61d88 ??$DestroyOpt@PAUTCombatTarget@TCamComCombatFixed@@@detail@opt@@YAXPAUTCombatTarget@TCamComCombatFixed@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a623d0 ?Reserve@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a623e8 ?AddAndGet@?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@QAAAAUTCombatTargetSequenceCategory@TCamComCombatFixed@@ABU23@@Z
// FUNCTION: SHH360 0x82a62c20 ?AddAndGet@?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@QAAAAUTCombatTargetOffset@TCamComCombatFixed@@ABU23@@Z
// FUNCTION: SHH360 0x82a62de8 ?GetRTTIName@TCamComCombatFixed@@SAPBDXZ
// FUNCTION: SHH360 0x82a62e20 ?GetRTTI@TCamComCombatFixed@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x82a63110 ??$XML_SerializationDelegate@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@YAXAAUTCombatTargetSequenceCategory@TCamComCombatFixed@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a63710 ??$XML_ElementList@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetSequenceCategory@TCamComCombatFixed@@@@H@Z
// FUNCTION: SHH360 0x82a637e8 ??0TCombatTarget@TCamComCombatFixed@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82a63860 ??4TCombatTarget@TCamComCombatFixed@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x82a638a8 ??$placement_new@UTCombatTarget@TCamComCombatFixed@@U12@@@YAPAUTCombatTarget@TCamComCombatFixed@@PAXABU01@@Z
// FUNCTION: SHH360 0x82a639d0 ??$XML_SerializationDelegate@UTCombatTargetOffset@TCamComCombatFixed@@@@YAXAAUTCombatTargetOffset@TCamComCombatFixed@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a63b18 ??$UninitializedCopyOpt@PAUTCombatTarget@TCamComCombatFixed@@PAU12@@detail@opt@@YAXPAUTCombatTarget@TCamComCombatFixed@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a64298 ??$XML_ElementList@UTCombatTargetOffset@TCamComCombatFixed@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTargetOffset@TCamComCombatFixed@@@@H@Z
// FUNCTION: SHH360 0x82a643f8 ??$Move@PAUTCombatTarget@TCamComCombatFixed@@PAU12@@opt@@YAXPAUTCombatTarget@TCamComCombatFixed@@00@Z
// FUNCTION: SHH360 0x82a64808 ?Reserve@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a64820 ??$XML_SerializationDelegate@UTCombatTarget@TCamComCombatFixed@@@@YAXAAUTCombatTarget@TCamComCombatFixed@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a64cf0 ??$XML_ElementList@UTCombatTarget@TCamComCombatFixed@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCombatTarget@TCamComCombatFixed@@@@H@Z
// FUNCTION: SHH360 0x82a64df8 ?AddAndGet@?$TArray@UTCombatTarget@TCamComCombatFixed@@@@QAAAAUTCombatTarget@TCamComCombatFixed@@ABU23@@Z
