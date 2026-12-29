#include <StdGlobalResource.h>
#include "IStripFX.h"
#include "InstanceManager.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXStripInstance.h"
#include "../../../Slayer/Engine/eGraphics/particles/FXStripTemplate.h"
#include "GO.h"
#include "TFXStripTracer.h"
// include: c:\slayer\pc\slayer\stdglobal









INSTANCE_IMPLEMENT(IStripFX, IEntity) // FUNCTION: SHH 0x1073b240 // FUNCTION: SHH 0x1073b250 // FUNCTION: SHH 0x1073b260 // FUNCTION: SHH 0x1073b270 // FUNCTION: SHH 0x1073b280 // FUNCTION: SHH360 0x826af1a8 // FUNCTION: SHH360 0x826af1b8 // FUNCTION: SHH360 0x826af1c8 // FUNCTION: SHH360 0x826af1d0 // FUNCTION: SHH360 0x826af1e0


IStripFX::IStripFX() // FUNCTION: SHH 0x1073b2c0 // FUNCTION: SHH360 0x826af650
{

	m_pInstance = 0;
	managerFlags |= MANAGERFLAG_UNK8;
	m_timerGroup = 0x0e;
	Sleep_Allow(false);




}



IStripFX::~IStripFX() // FUNCTION: SHH 0x1073b360 // FUNCTION: SHH360 0x826afe20
{
	IStripFX::DumpData();
}



void IStripFX::Event_Delete() // FUNCTION: SHH 0x1073b3c0 // FUNCTION: SHH360 0x826af210
{
	Parent::Event_Delete();
	DumpData();
}



void IStripFX::Object_Remove() // FUNCTION: SHH 0x1073b3f0 // FUNCTION: SHH360 0x826af250
{
	Parent::Object_Remove();
	DumpData();
}



void IStripFX::DumpData() // FUNCTION: SHH 0x1073b420 // FUNCTION: SHH360 0x826afd90
{
	if (m_pTemplate.IsPtrValid())
		m_pTemplate.Free(false);
	delete m_pInstance;
	m_pInstance = 0;
}



bool IStripFX::Init() // FUNCTION: SHH 0x1073b4c0 // FUNCTION: SHH360 0x826af740
{
	if (!Parent::Init())
		return false;

	ASSERTMSG(m_pTemplate.IsPtrValid(), TString("Template was not set before calling IStripFX::Init"));
	ASSERTMSG(m_pInstance, TString("Template was not set before calling IStripFX::Init"));

	return m_pInstance->Init(reinterpret_cast<TResource<TFXTemplate>&>(m_pTemplate));
}



void IStripFX::Tick(const TGTickParams& params) // FUNCTION: SHH 0x1073b6a0 // FUNCTION: SHH360 0x826af290
{
	Parent::Tick(params);

	m_pInstance->Tick(params.elapsed, Mtx_GetWorld());
}



void IStripFX::RenderSetup(const TGTickParams& params) // FUNCTION: SHH 0x1073b6f0 // FUNCTION: SHH360 0x826af2d8
{
	if (m_pInstance)
		m_pInstance->Render(m4Identity, m4Identity, 0.0f);
}




void IStripFX::Trigger() // FUNCTION: SHH 0x1073b740 // FUNCTION: SHH360 0x826af310
{
	m_pInstance->Trigger();
}




void IStripFX::UnTrigger() // FUNCTION: SHH 0x1073b770 // FUNCTION: SHH360 0x826af328
{
	m_pInstance->UnTrigger();
}




bool IStripFX::PreCache(const char* texturePath, int frames) // FUNCTION: SHH 0x1073b7a0 // FUNCTION: SHH360 0x826af340
{
	return true;


























}



IStripFX* IStripFX::SpawnBegin(TResource<TFXStripTemplate>& pTemplate) // FUNCTION: SHH 0x1073b7b0 // FUNCTION: SHH360 0x826af858
{
	IStripFX* pStrip = static_cast<IStripFX*>(TGO::Object_SpawnBegin(GetClassScriptDef()));
	pStrip->m_pTemplate = pTemplate;
	pStrip->m_pInstance = pTemplate->CreateInstance(pTemplate);
	return pStrip;
}



IStripFX* IStripFX::Spawn(TResource<TFXStripTemplate>& pTemplate) // FUNCTION: SHH 0x1073b810 // FUNCTION: SHH360 0x826af8c8
{
	IStripFX* pStrip = static_cast<IStripFX*>(TGO::Object_SpawnBegin(GetClassScriptDef()));
	pStrip->m_pTemplate = pTemplate;
	pStrip->m_pInstance = pTemplate->CreateInstance(pTemplate);
	if (TGO::Object_SpawnEnd(pStrip, 0, m4Identity, true))
		return pStrip;
	return 0;
}



IStripFX* IStripFX::SpawnCustom(TResource<TFXStripTemplate>& pTemplate, TFXStripInstance* pInstance) // FUNCTION: SHH 0x1073b890 // FUNCTION: SHH360 0x826af348
{
	IStripFX* pStrip = static_cast<IStripFX*>(TGO::Object_SpawnBegin(GetClassScriptDef()));
	pStrip->m_pTemplate = pTemplate;
	pStrip->m_pInstance = pInstance;
	if (TGO::Object_SpawnEnd(pStrip, 0, m4Identity, true))
		return pStrip;
	return 0;
}

void IStripFX::MoveToNewPositions(const TVector& startPos, const TVector& endPos) // FUNCTION: SHH 0x1073b8f0 // FUNCTION: SHH360 0x826afb00
{
	TFXStripTracer* pTracer = rtti_cast<TFXStripTracer>(m_pInstance);
	ASSERT(pTracer); if (!pTracer) return;

	ASSERT(pTracer->m_tracerProps.IsPtrValid()); if (!pTracer->m_tracerProps.IsPtrValid()) return;

	pTracer->m_tracerProps->m_startPos = startPos;
	pTracer->m_tracerProps->m_endPos = endPos;
	pTracer->Reset();
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1073bce0 ??_EIStripFX@@UAEPAXI@Z // FUNCTION: SHH360 0x826afe60
// FUNCTION: SHH 0x1073c4e0 ??_G?$TScriptDefTemplate@UIStripFX@@@@UAEPAXI@Z // FUNCTION: SHH360 0x826af5c8
// FUNCTION: SHH 0x1073c190 ?CreateInstance@?$TScriptDefTemplate@UIStripFX@@@@UAEPAUIInstance@@XZ // FUNCTION: SHH360 0x826af4f0
// FUNCTION: SHH 0x1073c310 ?GetTypeInfo@?$TScriptDefTemplate@UIStripFX@@@@UAE?AUTTypeInfoPrim@@XZ // FUNCTION: SHH360 0x826af960
// FUNCTION: SHH 0x1073c340 ?CreateDefaultInstance@?$TScriptDefTemplate@UIStripFX@@@@MAEPAUIInstance@@XZ // FUNCTION: SHH360 0x826af998

// FUNCTION: SHH 0x1073bd20 ??C?$TResource@UTFXStripTemplate@@@@QAEPAUTFXStripTemplate@@XZ // FUNCTION: SHH360 0x826af3d8
template TFXStripTemplate* TResource<TFXStripTemplate>::operator->();

// FUNCTION: SHH 0x1073be80 ?Free@?$TResource@UTFXStripTemplate@@@@QAE_N_N@Z // STUB: SHH360 0x826afc40
template bool TResource<TFXStripTemplate>::Free(bool);
// FUNCTION: SHH 0x1073c120 ??$rtti_cast@UTFXStripTracer@@@@YAPAUTFXStripTracer@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x826afa90

// FUNCTION: SHH360 0x826af190 ?GetRTTIName@TFXStripTracer@@SAPBDXZ
// FUNCTION: SHH360 0x826af1a0 ??1?$TScriptDefTemplate@UIStripFX@@@@UAA@XZ
// FUNCTION: SHH360 0x826af3a8 ??0?$TResource@UTFXStripTemplate@@@@QAA@PAUTResource_Base@@@Z
// FUNCTION: SHH360 0x826af3b0 ?IsPtrValid@?$TResource@UTFXStripTemplate@@@@QBA_NXZ
// FUNCTION: SHH360 0x826af4a8 ??0?$TScriptDefTemplate@UIStripFX@@@@QAA@PBD0IH@Z
// FUNCTION: SHH360 0x826af618 ?GetRTTI@TFXStripTracer@@SA?AUTTypeInfoPrim@@XZ

// FUNCTION: SHH360 0x83192d30 static ??__E__s_IStripFXScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832df420 static ??__F__s_IStripFXScriptDef@@YAXXZ
