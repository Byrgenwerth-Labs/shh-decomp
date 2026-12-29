#include "ICinematicsPlayer.h"
#include "InstanceManager.h"
#include "GO.h"
#include "ICharacter.h"
#include "TCinematics.h"

#include "../SequenceUsageTracker.h"
#include "../TGCoreInterface.h"
#include "TInstRenderData.h"

INSTANCE_IMPLEMENT(ICinematicsPlayer, IEntity) // FUNCTION: SHH 0x1075cfe0 // FUNCTION: SHH 0x1075cff0 // FUNCTION: SHH 0x1075d000 // FUNCTION: SHH 0x1075d010 // FUNCTION: SHH 0x1075d020 // FUNCTION: SHH360 0x826c7648 // FUNCTION: SHH360 0x826c7658 // FUNCTION: SHH360 0x826c7668 // FUNCTION: SHH360 0x826c7670 // FUNCTION: SHH360 0x826c7680

ICinematicsPlayer::ICinematicsPlayer() // FUNCTION: SHH 0x1075d060 // FUNCTION: SHH360 0x826c7e20
{

	managerFlags |= MANAGERFLAG_UNK8 | MANAGERFLAG_UNK80 | 0x80000;
	m_applyAutoMinTween = true;
	m_saveMinTween = true;



}

ICinematicsPlayer::~ICinematicsPlayer() // FUNCTION: SHH 0x1075d0e0 // FUNCTION: SHH360 0x826c7c28
{
	delete m_pCinematics;
	m_pCinematics = 0;

}

bool ICinematicsPlayer::Init() // FUNCTION: SHH 0x1075d1b0 // FUNCTION: SHH360 0x826c7b80
{
	m_pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	return m_pPlayer && Parent::Init();

}



















bool ICinematicsPlayer::Cine_IsEventTypeSupported(int nType) // FUNCTION: SHH 0x1075d3f0 // FUNCTION: SHH360 0x826c76b0
{

	return nType == 0x4e27 || nType == 0x4e25 || nType == 0x4e24 || nType == 0x4e23 || nType == 0x4e26 || nType == 0x2711 || IObject::Cine_IsEventTypeSupported(nType);

}

void ICinematicsPlayer::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1075d460 // FUNCTION: SHH360 0x826c7718
{
	Parent::Tick(params);
	if (m_pPlayer->Cine_GetState() == CINESTATE_STOP && m_pPlayer->m_pCinematics == m_pCinematics)
	{
		m_pPlayer->m_pCinematics = 0;
	}

}

CINESTATE ICinematicsPlayer::Cine_Play(CINESTATE nNewState, bool bRelative) // FUNCTION: SHH 0x1075d4c0 // FUNCTION: SHH360 0x826c7770
{
	CINESTATE nReturn = CINESTATE_STOP;

	if (m_pPlayer)
	{
		switch (nNewState)
		{
		case CINESTATE_STOP:
			{
				if (m_pPlayer->m_pCinematics == m_pCinematics)
				{
					m_pPlayer->Cine_Play(CINESTATE_STOP, bRelative);
					m_pPlayer->m_pCinematics = 0;
					m_pPlayer->m_applyAutoMinTween = m_saveMinTween;
				}
			}
			break;

		case CINESTATE_PLAY:
		case CINESTATE_DIRECTOR_PLAYING:
			{
				if (m_pPlayer->m_pCinematics && m_pPlayer->m_pCinematics != m_pCinematics)
				{
					m_pPlayer->Cine_Play(CINESTATE_STOP, false);
				}

				m_pPlayer->m_pCinematics = m_pCinematics;
				nReturn = m_pPlayer->Cine_Play(nNewState, bRelative);
				m_saveMinTween = m_pPlayer->m_applyAutoMinTween;
				m_pPlayer->m_applyAutoMinTween = m_applyAutoMinTween;
			}
			break;
		}
	}

	return nReturn;
}

void ICinematicsPlayer::Cine_Tick(float fElapsed) // FUNCTION: SHH 0x1075d630 // FUNCTION: SHH360 0x826c7868
{
	if (m_pPlayer && m_pPlayer->m_pCinematics == m_pCinematics && m_pPlayer->Cine_GetState() == CINESTATE_DIRECTOR_PLAYING)
	{
		m_pPlayer->Cine_Tick(fElapsed);
	}
	else
	{
		Parent::Cine_Tick(fElapsed);
	}
}

bool ICinematicsPlayer::Cine_IsPlaying() // FUNCTION: SHH 0x1075dba0 // FUNCTION: SHH360 0x826c7cc8
{
	return m_pPlayer ? m_pPlayer->Cine_IsPlaying() : 0;
}

void ICinematicsPlayer::GatherSequences(TSequenceUsageTracker* pSequences) // FUNCTION: SHH 0x1075d6c0 // FUNCTION: SHH360 0x826c78a8
{
	IObject::GatherSequences(pSequences);
	if (m_pCinematics && TGO::GetPlayer())
	{
		pSequences->Mesh_Begin((ICharacter*)TGO::GetPlayer());
		m_pCinematics->GatherSequences(pSequences);
		pSequences->Mesh_End();
	}

}





void ICinematicsPlayer::Prop_Serialize() // FUNCTION: SHH 0x1075d720 // FUNCTION: SHH360 0x826c7920
{
	IObject::Prop_Serialize();
	GetClassScriptDef()->Prop_AddBool("Apply min anim tween?", m_applyAutoMinTween, 0);

	if (TGO::RunningEditor())
	{
		TString script;
		if (TGCoreInterface::GetGCoreInterface()->GetDefaultPlayerScript(script))
			m_animPreview.Prop_Serialize(GetClassScriptDef(), script);
	}

}

void ICinematicsPlayer::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x1075d210
{
	TFileName file;
	if (TGCoreInterface::GetGCoreInterface()->GetDefaultPlayerMeshPath(file))
	{
		dList.Add(new TInstRenderDataMesh(file.GetPath(), file.GetFile(REMOVE_EXT), false, 0));
		if (dList.Length() == 0)
			dList.Add(new TInstRenderDataDefault());
	}
	IObject::SlayEd_QueryDrawInfo(dList);
}




// Compiler-generated in this object:
// FUNCTION: SHH 0x1075db60 ??_EICinematicsPlayer@@UAEPAXI@Z // FUNCTION: SHH360 0x826c7e80
// FUNCTION: SHH 0x1075df50 ??_E?$TScriptDefTemplate@UICinematicsPlayer@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826c7af8
// FUNCTION: SHH 0x1075dc00 ?CreateInstance@?$TScriptDefTemplate@UICinematicsPlayer@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x826c7a20
// FUNCTION: SHH 0x1075dd80 ?GetTypeInfo@?$TScriptDefTemplate@UICinematicsPlayer@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826c7b48
// FUNCTION: SHH 0x1075ddb0 ?CreateDefaultInstance@?$TScriptDefTemplate@UICinematicsPlayer@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x826c7ed0
// FUNCTION: SHH 0x1075db40 ?GetAnimPreview@ICinematicsPlayer@@UAEPAUTAnimPreview@@XZ // FUNCTION: SHH360 0x826c7cc0

int ICinematicsPlayer::SlayEd_Tick(float fElapsed) // FUNCTION: SHH 0x1075d7e0
{
	Parent::SlayEd_Tick(fElapsed);
	m_animPreview.Tick(fElapsed);
	return 0;
}

// FUNCTION: SHH360 0x826c7640 ??1?$TScriptDefTemplate@UICinematicsPlayer@@@@UAA@XZ
// FUNCTION: SHH360 0x826c79d8 ??0?$TScriptDefTemplate@UICinematicsPlayer@@@@QAA@PBD0IH@Z

// FUNCTION: SHH360 0x83192fd0 static ??__E__s_ICinematicsPlayerScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832df480 static ??__F__s_ICinematicsPlayerScriptDef@@YAXXZ
