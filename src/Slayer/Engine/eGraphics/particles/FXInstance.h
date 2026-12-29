#ifndef FXINSTANCE_H
#define FXINSTANCE_H

#include "FXTemplate.h"
#include "StdMatrixList.h"
#include "../../../StdGlobal/StdGlobalResource.h"

struct TFXInstance : public TRTTI
{
	RTTI_DECLARE_NO_ID(TFXInstance, TRTTI) // FUNCTION: SHH 0x10ffa8f0 // FUNCTION: SHH 0x10ffa920 // FUNCTION: SHH 0x10ffa950 // FUNCTION: SHH360 0x82834260 // FUNCTION: SHH360 0x82834298 // FUNCTION: SHH360 0x82834248
	typedef unsigned char TFXState;
	enum
	{
		FXNONE = 0,
		FXCHANGED,
		FXACTIVATE,
		FXDEACTIVATE,
		FXFINISH,
		FXACTIVE,
		FXINACTIVE,
		FXFINISHED
	};
protected:
	TResource<TFXTemplate> m_pTemplate;
	TMatrix4* m_ptmOffset;
	TMatrix4 m_tmActive;
	TMatrix4List::TMatrix4Data* m_ptmFrozen;
private:
	unsigned char m_aCurrentState;
protected:
	unsigned char m_aNextState;
	float m_fNextStateTime;
	float m_fScale;
	float m_fTimeToFreeze;
	bool m_bPropUpdated;
#ifndef _XBOX
	bool m_bHidden;
#endif
	unsigned char UpdateState(float fTimeElapsed);
public:
	TFXInstance();
	virtual ~TFXInstance();
	void Cleanup();
#ifndef _XBOX
	virtual void FreeData() {}
#endif
	virtual TFXType GetType() const = 0;
	virtual bool Init(TResource<TFXTemplate>&) { return true; } // FUNCTION: SHH 0x10ffa970 // FUNCTION: SHH360 0x82834258
	unsigned char GetState() const { return m_aCurrentState; } // FUNCTION: SHH360 0x82835de0 ?GetState@TFXInstance@@QBAEXZ
	virtual bool SetTemplate(TResource<TFXTemplate>& pTemplate);
	virtual void Reset(const TMatrix4& ptmParent);
	virtual void SetRenderOptions(unsigned int) {}
	virtual void ChangeState(unsigned char aState, float fTimeToChange);
	virtual void Finish(float fTimeToFinish);
	virtual bool IsFinished() const;
	virtual bool IsActive() const = 0;
	virtual void FreeDependents() {}
	virtual int Tick(float fTimeElapsed, const TMatrix4& ptmParent);
	virtual int Render(const TMatrix4&, const TMatrix4&, float) = 0;
	void SetActiveMatrix(const TMatrix4&);
	const TMatrix4& GetActiveMatrix() const;
	void SetOffset(TMatrix4* ptmOffset) { m_ptmOffset = ptmOffset; m_bPropUpdated = true; } // FUNCTION: SHH360 0x8282cc08 ?SetOffset@TFXInstance@@QAAXPAUTMatrix4@@@Z
	TMatrix4* GetOffset();
	void Scale(float fScaleAmount, bool bAbsolute);
	void SetLockInstanceTime(float fTime) { m_fTimeToFreeze = fTime; } // FUNCTION: SHH360 0x8282cc40 ?SetLockInstanceTime@TFXInstance@@QAAXM@Z
	TResource<TFXTemplate>& GetTemplate();
	const TResource<TFXTemplate>& GetTemplate() const;
	static const char* GetStateName(unsigned char aState);
	virtual TString toString() const;
	void Hide();
	void Unhide();
	virtual void GetOptionsList(TOptionsList&) = 0;
	virtual float GetAge() = 0;
	virtual float GetNormalizedAge() = 0;
private:
	void ApplyNextState(unsigned char state);
protected:
	unsigned short m_sPrevIndex;
	unsigned short m_sNextIndex;
#ifdef _XBOX
	bool m_bHidden;
#endif
public:
	void SetIndices(unsigned short sPrev, unsigned short sNext);
	unsigned short GetPrev();
	unsigned short GetNext();
};

inline TResource<TFXTemplate>& TFXInstance::GetTemplate() { return m_pTemplate; }
inline const TResource<TFXTemplate>& TFXInstance::GetTemplate() const { return m_pTemplate; }

inline void TFXInstance::Scale(float fScaleAmount, bool bAbsolute) // FUNCTION: SHH360 0x8282cc18 ?Scale@TFXInstance@@QAAXM_N@Z
{
	m_fScale = bAbsolute ? fScaleAmount : m_fScale * fScaleAmount;
	m_bPropUpdated = true;
}

#ifdef _XBOX
inline void TFXInstance::SetIndices(unsigned short sPrev, unsigned short sNext) // FUNCTION: SHH360 0x828347d8
{
	m_sPrevIndex = sPrev;
	m_sNextIndex = sNext;
}

inline unsigned short TFXInstance::GetPrev() { return m_sPrevIndex; } // FUNCTION: SHH360 0x828347e8
inline unsigned short TFXInstance::GetNext() { return m_sNextIndex; } // FUNCTION: SHH360 0x828347f0
#endif

#endif
