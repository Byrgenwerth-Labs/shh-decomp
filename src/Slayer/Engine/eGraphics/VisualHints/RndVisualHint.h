#ifndef RNDVISUALHINT_H
#define RNDVISUALHINT_H
#include "../../../Standard/StdAssert.h"
#include "../RndAccess.h"
enum eRndVisualHintLife
{
	RND_VISUALHINTLIFE_PERSISTENT = 0,
	RND_VISUALHINTLIFE_TEMPORARY = 1,
	RND_VISUALHINTLIFE_INVALID = 2,
	RND_VISUALHINTLIFE_MAX = 2,
};
enum eRndVisualHintType
{
	RND_VISUALHINT_NONE = 0,
	RND_VISUALHINT_ADDLIGHT = 1,
	RND_VISUALHINT_STATES = 2,
	RND_VISUALHINT_TEXTURE = 3,
	RND_VISUALHINT_TINT = 4,
	RND_VISUALHINT_UVMOD = 5,
	RND_VISUALHINT_SORTINGHINTS = 6,
	RND_VISUALHINT_DEBUG = 7,
	RND_VISUALHINT_LERP = 8,
	RND_VISUALHINT_GROUND_FOG_HOLE = 9,
	RND_VISUALHINT_BEAUTYLIGHT_TINT = 10,
	RND_VISUALHINT_WEATHER_DATA = 11,
	RND_VISUALHINT_MOTIONBLURNUDGE = 12,
	RND_VISUALHINT_LIGHTBATCH = 13,
	RND_VISUALHINT_NUMTYPES = 14,
};

struct TRndVisualHintQueue;

struct TRndVisualHintManagerLink
{
	TRndVisualHintQueue* m_pQueue;
	TRndVisualHintManagerLink* m_pNext;
};

struct TRndVisualHint
{
protected:
	TRndVisualHint() { m_type = RND_VISUALHINT_NONE; m_lifespan = RND_VISUALHINTLIFE_INVALID; m_pNext = 0; }
	eRndVisualHintType m_type;
	eRndVisualHintLife m_lifespan;
RND_HINT_PROTECTED:
	virtual TRndVisualHint* Duplicate() { return this; }
	virtual ~TRndVisualHint() {}
public:
	eRndVisualHintType GetType();
	eRndVisualHintLife GetLifespan();
	TRndVisualHint* m_pNext;
};
struct TRndVisualHintQueue : public TRndVisualHint
{
	const TRndVisualHint* m_pParent;
	TRndVisualHintQueue() { m_pNext = 0; m_pParent = 0; } // FUNCTION: SHH 0x10fe9920 // FUNCTION: SHH360 0x82826068
	virtual ~TRndVisualHintQueue() { m_pNext = 0; m_pParent = 0; m_type = RND_VISUALHINT_NUMTYPES; } // FUNCTION: SHH 0x10fe9990 // FUNCTION: SHH360 0x82826090
	void Clean();
	TRndVisualHint* GetHead() const;
	void Remove(eRndVisualHintType hintType);
	void Remove(TRndVisualHint* pDeadHint);
private:
	friend struct TRndVisualHintManager;
	void Add(TRndVisualHint* pHint);
};














RND_FORCEINLINE void TRndVisualHintQueue::Clean() // FUNCTION: SHH 0x10fe8e40 // FUNCTION: SHH360 0x828260b8
{
	ASSERTMSG(m_type == RND_VISUALHINT_NONE, "Deleted!");
	m_pNext = const_cast<TRndVisualHint*>(m_pParent);
}






RND_FORCEINLINE void TRndVisualHintQueue::Add(TRndVisualHint* pHint) // FUNCTION: SHH 0x1115b0c0 // FUNCTION: SHH360 0x829737b8
{
	ASSERT(pHint);
	ASSERTMSG(m_type == RND_VISUALHINT_NONE, "Deleted!");

	pHint->m_pNext = m_pNext;
	m_pNext = pHint;
}

struct TRndVisualHintManager
{
	enum { RND_VISUALHINT_THREAD_BUFFER_COUNT = RND_THREAD_BUFFER_COUNT };
	TRndVisualHintQueue m_hintQueue[2];
	int m_threadIndex;
	static TRndVisualHintManagerLink* s_pTempLink[2];
	static unsigned int s_bIsValid[2];
	static void Init();
	static void Clean();
private:
	void CopyTemporaryHints(TRndVisualHint* pSrcHint, const TRndVisualHint* pParent);
	void CopyPersistentHints(TRndVisualHint* pSrcHint, const TRndVisualHint* pParent);
public:
	TRndVisualHintManager();
	~TRndVisualHintManager();
	void SetParent(const TRndVisualHintManager* pParent);
	void SynchronizeForMultiThreading(TRndVisualHintManager& original);
	void Add(TRndVisualHint* pHint);
	TRndVisualHint* GetFirstHintOfType(eRndVisualHintType visualHintType, eRndVisualHintLife hintLife);
	void Remove(eRndVisualHintType hintType);
	void Remove(TRndVisualHint*);
	TRndVisualHintQueue& GetQueue(eRndVisualHintLife lifeSpan);
	TRndVisualHint* GetTemporaryHintHead() const { return m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY].m_pNext; }
	void OnMapUnload();
	static void BeginFrame();
	static void EndFrame();
};

RND_FORCEINLINE void TRndVisualHintManager::Remove(eRndVisualHintType hintType) // FUNCTION: SHH360 0x828261a8
{
	m_hintQueue[0].Remove(hintType);
	m_hintQueue[0].Clean();
	m_hintQueue[1].Clean();
}

// The temporary queue's parent is the persistent queue.
inline TRndVisualHintManager::TRndVisualHintManager() // FUNCTION: SHH 0x10fe9880 // FUNCTION: SHH360 0x82826ea0
{
	m_threadIndex = -1;
	m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY].m_pParent = &m_hintQueue[RND_VISUALHINTLIFE_PERSISTENT];
	m_hintQueue[RND_VISUALHINTLIFE_PERSISTENT].Clean();
	m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY].Clean();
}

inline TRndVisualHintManager::~TRndVisualHintManager() // FUNCTION: SHH 0x10fe9a50 // FUNCTION: SHH360 0x82826fb8
{
	Remove(RND_VISUALHINT_NUMTYPES);
	m_threadIndex = -1;
}

inline eRndVisualHintType TRndVisualHint::GetType() // FUNCTION: SHH360 0x82877108 ?GetType@TRndVisualHint@@QAA?AW4eRndVisualHintType@@XZ
{
	return m_type;
}

inline TRndVisualHint* TRndVisualHintQueue::GetHead() const
{
	return m_pNext;
}

inline eRndVisualHintLife TRndVisualHint::GetLifespan() // FUNCTION: SHH360 0x829737b0 ?GetLifespan@TRndVisualHint@@QAA?AW4eRndVisualHintLife@@XZ
{
	return m_lifespan;
}

inline TRndVisualHintQueue& TRndVisualHintManager::GetQueue(eRndVisualHintLife lifeSpan) // FUNCTION: SHH360 0x82942cc0 ?GetQueue@TRndVisualHintManager@@QAAAAUTRndVisualHintQueue@@W4eRndVisualHintLife@@@Z
{
	return m_hintQueue[lifeSpan];
}

inline void TRndVisualHintManager::SetParent(const TRndVisualHintManager* pParent) // FUNCTION: SHH360 0x828664b0
{
	if (pParent)
		m_hintQueue[RND_VISUALHINTLIFE_PERSISTENT].m_pParent = &pParent->m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY];
	else
		m_hintQueue[RND_VISUALHINTLIFE_PERSISTENT].m_pParent = 0;
	m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY].m_pParent = &m_hintQueue[RND_VISUALHINTLIFE_PERSISTENT];
	m_hintQueue[RND_VISUALHINTLIFE_PERSISTENT].Clean();
	m_hintQueue[RND_VISUALHINTLIFE_TEMPORARY].Clean();
}

#endif
