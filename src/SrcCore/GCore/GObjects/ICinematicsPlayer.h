#ifndef ICINEMATICSPLAYER_H
#define ICINEMATICSPLAYER_H

#include "IEntity.h"
#include "AnimPreview.h"

struct TSequenceUsageTracker;
struct ICharacter;

struct ICinematicsPlayer : public IEntity
{
	INSTANCE_DECLARE(ICinematicsPlayer, IEntity, true) // FUNCTION: SHH 0x1075da20 // FUNCTION: SHH 0x1075da50 // FUNCTION: SHH 0x1075dae0 // FUNCTION: SHH 0x1075db10 // FUNCTION: SHH 0x1075db30 // FUNCTION: SHH360 0x826c7d20 // FUNCTION: SHH360 0x826c7d58 // FUNCTION: SHH360 0x826c7de8 // FUNCTION: SHH360 0x826c7ca8 // FUNCTION: SHH360 0x826c7cb8
	ICinematicsPlayer();
	virtual ~ICinematicsPlayer();
	virtual bool Init();
	virtual bool Cine_IsEventTypeSupported(int nType);
	virtual CINESTATE Cine_Play(CINESTATE nNewState, bool bRelative);
	virtual void Tick(const TGTickParams& params);
	virtual void Cine_Tick(float fElapsed);
	virtual bool Cine_IsPlaying();
	virtual void GatherSequences(TSequenceUsageTracker* pSequences);
	virtual void Prop_Serialize();
	virtual TAnimPreview* GetAnimPreview() { return &m_animPreview; }
protected:
	ICharacter* m_pPlayer;
	TAnimPreview m_animPreview;
	bool m_applyAutoMinTween;
	bool m_saveMinTween;
public:
#ifdef _XBOX
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	int SlayEd_Tick(float fElapsed);
#else
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	virtual int SlayEd_Tick(float fElapsed);
#endif
};

#endif
