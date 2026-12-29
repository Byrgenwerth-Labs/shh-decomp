#ifndef IAUDIOFERMATA_H
#define IAUDIOFERMATA_H

#include "IAudio.h"

struct IAudioFermata : public IAudio
{
	enum EAudioTriggerType
	{
		ATT_BOUND_TRIGGERED = 0,
		ATT_EVENT_TRIGGERED = 1
	};

	INSTANCE_DECLARE(IAudioFermata, IAudio, true) // FUNCTION: SHH 0x104b6320 // FUNCTION: SHH 0x104b6350 // FUNCTION: SHH 0x104b63f0 // FUNCTION: SHH 0x104b6420 // FUNCTION: SHH 0x104b6440 // FUNCTION: SHH360 0x824f1850 // FUNCTION: SHH360 0x824f1888 // FUNCTION: SHH360 0x824f1918 // FUNCTION: SHH360 0x824f1448 // FUNCTION: SHH360 0x824f1458
	IAudioFermata();
	virtual ~IAudioFermata();
	virtual bool Init();
	virtual void Prop_Serialize();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Ghost();
	virtual void UnGhost();
	bool IsSelected();
	bool IsDisabled() const;
	void Enable();
	void Disable();
	virtual void UpdateTriggers(float fElapsed);
	virtual void DisplayDebugInfo();
	void SetVolume(float fVolume);
	void StopSound();
#ifdef _XBOX
	void SlayEd_Init();
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	void SlayEd_Link(IInstance* pInstance);
#else
	virtual void SlayEd_Init();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual void SlayEd_Select(bool bSelected) { m_bSelected = bSelected; } // FUNCTION: SHH 0x104b6450
	virtual void SlayEd_Link(IInstance* pInstance);
#endif

protected:
	float m_fVelocity;
};

#endif
