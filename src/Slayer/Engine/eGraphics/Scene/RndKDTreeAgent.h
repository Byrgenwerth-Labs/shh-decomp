#ifndef RNDKDTREEAGENT_H
#define RNDKDTREEAGENT_H

#include "RndAgent.h"

struct TRndPortalAgent;
struct TRndKDTreeAgent : public TRndAgent
{
private:
	TRndPortalAgent* m_pPortalAgent;
public:
	TRndKDTreeAgent();
	virtual ~TRndKDTreeAgent();
	void SetPortalAgent(TRndPortalAgent* pPortalAgent) { m_pPortalAgent = pPortalAgent; } // FUNCTION: SHH360 0x829343f8 ?SetPortalAgent@TRndKDTreeAgent@@QAAXPAUTRndPortalAgent@@@Z
	virtual void Execute();
};

#endif
