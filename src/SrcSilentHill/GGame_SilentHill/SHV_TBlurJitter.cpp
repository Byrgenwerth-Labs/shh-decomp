#include "SHV_TBlurJitter.h"
#include "IObject.h"
#include "../../SrcCore/GMesh/GMMesh.h"
#include "../../Slayer/Engine/eGraphics/Geometry/RndModel.h"
#include "../../SrcCore/GCore/GObjects/IWeapon.h"
#include "../../SrcCore/GCore/GObjects/WpnComHighlight.h"
#include "StdMathTrig.h"
#include <math.h>
// flags: /D RND_EXTERNAL
#include "GO.h"
#include "GCoreReal.h"
#include "GCoreMatrix.h"


















TBlurJitter::TBlurJitter() // FUNCTION: SHH 0x10df0cf0 // FUNCTION: SHH360 0x82b051e0
	: m_pIMesh(0), m_pTGMMesh(0), m_OrientationMtx(true), m_bOrientToCamera(true),
	  m_AxisDepth(2.0f, 2.0f, 2.0f), m_bDoNotTint(false), m_bUseWeaponGlow(false), m_bUseWeaponGlowTint(false)
{
}
void TBlurJitter::Reset() // FUNCTION: SHH 0x10df0da0 // FUNCTION: SHH360 0x82b050e0
{
	m_pIMesh = 0;
	m_pTGMMesh = 0;
}

void TBlurJitter::Start() // FUNCTION: SHH 0x10df0dc0 // FUNCTION: SHH360 0x82b052d0
{
	TGMMesh* pTGMMesh = GetTGMMesh();

	if (pTGMMesh && pTGMMesh->m_pModel.IsPtrValid())
	{
		pTGMMesh->m_pModel->EnableMotionBlur();

		m_BlurOnOff.Init(2.6f, 2.6f);
	}


	if (m_pIMesh)
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(m_pIMesh);
		if ((m_bUseWeaponGlow || m_bUseWeaponGlowTint) && pWeapon && !pWeapon->GlowDisabled() && pWeapon->Weapon_GeneralComponentQuestion(WEAPON_QUESTION_SUPPORTS_GLOW, 0))
		{
			if (m_bUseWeaponGlow)
				pWeapon->BeginAction(WEAPON_ACTION_GLOW_TOGGLE, 0);

			if (m_bUseWeaponGlowTint)
			{
				TWpnComMsgSetHighlightScale glowscalemsg;
				glowscalemsg.fScale = 0.0f;
				pWeapon->BeginAction(WEAPON_ACTION_GLOW_SET_SCALE, &glowscalemsg);
			}
			m_bDoNotTint = true;
		}
	}
}

void TBlurJitter::Stop(IObject* pIMesh) // FUNCTION: SHH 0x10df0f30 // FUNCTION: SHH360 0x82b055d0
{
	IObject* pOldIMesh = m_pIMesh;
	TGMMesh* pOldTGMMesh = m_pTGMMesh;
#ifdef _XBOX
	SetMesh(pIMesh);
#else
	m_pIMesh = pIMesh;
	m_pTGMMesh = 0;
#endif
	Stop();
	m_pIMesh = pOldIMesh; m_pTGMMesh = pOldTGMMesh;
}

void TBlurJitter::Stop(TGMMesh* pTGMMesh) // FUNCTION: SHH 0x10df0f80 // FUNCTION: SHH360 0x82b05608
{
	IObject* pOldIMesh = m_pIMesh;
	TGMMesh* pOldTGMMesh = m_pTGMMesh;
#ifdef _XBOX
	SetMesh(pTGMMesh);
#else
	m_pTGMMesh = pTGMMesh;
	m_pIMesh = 0;
#endif
	Stop();
	m_pIMesh = pOldIMesh; m_pTGMMesh = pOldTGMMesh;
}

void TBlurJitter::Stop() // FUNCTION: SHH 0x10df0fd0 // FUNCTION: SHH360 0x82b05460
{
	if (m_pIMesh)
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(m_pIMesh);
		if ((m_bUseWeaponGlow || m_bUseWeaponGlowTint) && pWeapon && !pWeapon->GlowDisabled() && pWeapon->Weapon_GeneralComponentQuestion(WEAPON_QUESTION_SUPPORTS_GLOW, 0))
		{
			if (m_bUseWeaponGlow)
				pWeapon->EndAction(WEAPON_ACTION_GLOW_TOGGLE);
			if (m_bUseWeaponGlowTint)
				pWeapon->EndAction(WEAPON_ACTION_GLOW_SET_SCALE);
			m_bDoNotTint = false;
		}
	}



	TGMMesh* pTGMMesh = GetTGMMesh();

	if (pTGMMesh && pTGMMesh->m_pModel.IsPtrValid())
	{
		pTGMMesh->m_pModel->DisableMotionBlur();
	}
	m_pIMesh = 0;
	m_pTGMMesh = 0;
}

bool TBlurJitter::IsManagingMesh(IObject* pIMesh) // FUNCTION: SHH 0x10df1110 // FUNCTION: SHH360 0x82b050f0
{
	return m_pIMesh == pIMesh;
}

bool TBlurJitter::IsManagingMesh(TGMMesh* pTGMMesh) // FUNCTION: SHH 0x10df1130 // FUNCTION: SHH360 0x82b05108
{
	return m_pTGMMesh == pTGMMesh || (m_pIMesh && m_pIMesh->Mesh() == pTGMMesh);
}

bool TBlurJitter::IsRunning() // FUNCTION: SHH 0x10df1180 // FUNCTION: SHH360 0x82b05280
{
	return GetTGMMesh() != 0;
}

void TBlurJitter::Tick(float fElapsed) // FUNCTION: SHH 0x10df11a0 // STUB: SHH360 0x82b05640 // Xbox reuses the tint temporary for offsetPos.
{
	TGMMesh* pTGMMesh = GetTGMMesh();

	if (!pTGMMesh || !pTGMMesh->m_pModel.IsResourceValid())
		return;

	bool bBlurOn = (m_BlurOnOff.Tick(fElapsed) == TOnOffCycle::STATE_ON);

	float fPulseScale = 0.42f;
	float fNormalizedPulse = 0.0f;
	if (bBlurOn)
	{
		float fBlurTimeRatio = m_BlurOnOff.CurrentRatio();
		float fRemainder = GCORE_REAL(1.0) - fPulseScale;
		fNormalizedPulse = sinf(fBlurTimeRatio * 3.1415927f);
		fPulseScale += fRemainder * fNormalizedPulse;
		fPulseScale = MClamp(fPulseScale, 0.0f, 1.0f);
	}

	if (m_bDoNotTint && (m_bUseWeaponGlow || m_bUseWeaponGlowTint))
	{
		IWeapon* pWeapon = rtti_cast<IWeapon>(m_pIMesh);
		if (pWeapon && !pWeapon->GlowDisabled() && m_bUseWeaponGlowTint)
		{
			TWpnComMsgSetHighlightScale glowscalemsg;
			glowscalemsg.fScale = GCORE_REAL(1.0) - m_BlurOnOff.RampRatio();
			pWeapon->BeginAction(WEAPON_ACTION_GLOW_SET_SCALE, &glowscalemsg);
		}
	}

	TRGBA colorGold(1.0f, 1.0f, 1.0f, 1.0f);
	colorGold.r += fPulseScale * 0.95f;
	colorGold.g += fPulseScale * 0.75f;
	if (!m_bDoNotTint)
	{
		pTGMMesh->m_pModel->VisualHint_Tint(1.0f, colorGold, TRGBA(0.0f, 0.0f, 0.0f, 0.0f), false);
	}

#ifdef _XBOX
	if (bBlurOn)
	{
		TVector depth = m_AxisDepth;
		float x = sinf(TGO::TimeGetTotalElapsed() * 60.0f);
		float y = sinf(TGO::TimeGetTotalElapsed() * 100.0f);
		float z = sinf(TGO::TimeGetTotalElapsed() * 70.0f);

		depth.x *= x;
		depth.y *= y;
		depth.z *= z;
		fNormalizedPulse *= fNormalizedPulse;
		depth *= fNormalizedPulse;
		if (m_bOrientToCamera && TGO::GetCamera())
		{
			GCORE_UNINITIALIZED_MATRIX(LookAtMtx);
			TVector LookFromPos;

			if (m_pIMesh)
				LookFromPos = m_pIMesh->Mtx_GetPosition();
			else
				LookFromPos = pTGMMesh->GetMeshOrigin();

			TVector LookAtPos = TGO::GetCamera()->Mtx_GetPosition();
			Matrix4LookAt(LookAtMtx, LookFromPos, LookAtPos, g_vY);
			m_OrientationMtx = *LookAtMtx.Get_Matrix3();
		}

		TVector offsetPos = m_OrientationMtx.rx * depth.x
			+ m_OrientationMtx.ry * depth.y
			+ m_OrientationMtx.rz * depth.z;
		pTGMMesh->m_pModel->VisualHint_MotionBlurNudge(offsetPos, TResource<TRndMaterial>::Null);
	}
#endif
}



TGMMesh* TBlurJitter::GetTGMMesh() // FUNCTION: SHH 0x10df1490 // FUNCTION: SHH360 0x82b05170
{
	TGMMesh* pTGMMesh = 0;

	if (m_pIMesh)
		pTGMMesh = m_pIMesh->Mesh();
	else
		pTGMMesh = m_pTGMMesh;
	return pTGMMesh;
}

// FUNCTION: SHH360 0x82b050b8 ?CurrentRatio@TOnOffCycle@@QBAMXZ
// FUNCTION: SHH360 0x82b05198 ??0TMatrix3@@QAA@_N@Z
