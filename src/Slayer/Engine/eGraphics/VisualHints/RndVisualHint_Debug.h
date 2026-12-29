#ifndef RNDVISUALHINT_DEBUG_H
#define RNDVISUALHINT_DEBUG_H

#include "RndVisualHint.h"
#include "../system/RndMemory.h"

template <class T> struct TResource;
struct TRndTexture;
struct TRndVisualHintP_Debug : public TRndVisualHint
{
private:
	bool m_WireFrame;
	bool m_NoTexture;
	bool m_NoLight;
	static TResource<TRndTexture> m_pWhiteTexture;
public:
	TRndVisualHintP_Debug();
	virtual ~TRndVisualHintP_Debug();
	static void Init();
	static void ShutDown();
	static TResource<TRndTexture>& GetDebugTexture();
	void SetWireFrame(bool w);
	bool IsWireFrame() { return m_WireFrame; } // FUNCTION: SHH360 0x82877118 ?IsWireFrame@TRndVisualHintP_Debug@@QAA_NXZ
	void SetNoTexture(bool t);
	bool IsNoTexture() { return m_NoTexture; } // FUNCTION: SHH360 0x82877120 ?IsNoTexture@TRndVisualHintP_Debug@@QAA_NXZ
	void SetNoLight(bool l);
	bool IsNoLight() { return m_NoLight; } // FUNCTION: SHH360 0x82877128 ?IsNoLight@TRndVisualHintP_Debug@@QAA_NXZ
};

inline void TRndVisualHintP_Debug::SetWireFrame(bool w) { m_WireFrame = w; } // FUNCTION: SHH360 0x829739e0 ?SetWireFrame@TRndVisualHintP_Debug@@QAAX_N@Z
inline void TRndVisualHintP_Debug::SetNoTexture(bool t) { m_NoTexture = t; } // FUNCTION: SHH360 0x829739e8 ?SetNoTexture@TRndVisualHintP_Debug@@QAAX_N@Z
inline void TRndVisualHintP_Debug::SetNoLight(bool l) { m_NoLight = l; } // FUNCTION: SHH360 0x829739f0 ?SetNoLight@TRndVisualHintP_Debug@@QAAX_N@Z

struct TRndVisualHintT_Debug : public TRndVisualHintP_Debug
{
	TRndVisualHintT_Debug() { m_lifespan = RND_VISUALHINTLIFE_TEMPORARY; }
	virtual ~TRndVisualHintT_Debug() {}
	static void* operator new(size_t size) { return TRndStackPool::Push(size, RND_MEM_ALIGN_16); }
	static void operator delete(void*) {} // FUNCTION: SHH 0x1115b360 // FUNCTION: SHH360 0x82973a58
};

#endif
