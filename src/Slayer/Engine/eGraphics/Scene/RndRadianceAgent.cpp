#include "RndRadianceAgent.h"
#include "RndScene.h"
#include "RndPortalAgent.h"
#include "RndSector.h"
#include "RndRadiance.h"
#include "../Geometry/RndRenderable.h"
#include "../RndColor.h"
#include "../system/RndMemory.h"
#include "../material/RndTexture.h"
// flags-x360: /D RND_HINT_INTERNAL
// Name inferred from the constructor and destructor.
static unsigned int s_refCounter; // GLOBAL: SHH 0x11e55f60
static TMatrix4 s_lightMatrices[6]; // GLOBAL: SHH 0x11e55f70
static TResource<TRndTexture> s_falloffTexture; // GLOBAL: SHH 0x11e55f68
static TRndStructPool<TRndTexture> s_radianceTexturePool; // GLOBAL: SHH 0x11e560f0























































































TRndRadianceAgent::TRndRadianceAgent() // FUNCTION: SHH 0x111231c0 // FUNCTION: SHH360 0x82943000
{
	InitLists(2, 0, 1);
	++s_refCounter;
}


























TRndRadianceAgent::~TRndRadianceAgent() // FUNCTION: SHH 0x11123230 // FUNCTION: SHH360 0x82943060
{
	--s_refCounter;
}








void TRndRadianceAgent::LoadShaders() // FUNCTION: SHH 0x11123260 // FUNCTION: SHH360 0x82943080
{
}














void TRndRadianceAgent::UnloadShaders() // FUNCTION: SHH 0x11123270 // FUNCTION: SHH360 0x82943088
{
}























void TRndRadianceAgent::Init() // FUNCTION: SHH 0x11123280 // FUNCTION: SHH360 0x82943090
{
}


















































































































































void TRndRadianceAgent::CreateCubeMap(TRndTexture* pRadianceTexture, TRndColor* pColors) // FUNCTION: SHH 0x11123290 // FUNCTION: SHH360 0x82943098
{
}














































































void TRndRadianceAgent::FactorInBeautyLightTint(TRndRenderable* pRenderable, TRGB& beautyLightCol) // FUNCTION: SHH 0x111232a0 // FUNCTION: SHH360 0x829430a0
{
}



void TRndRadianceAgent::Execute() // FUNCTION: SHH 0x111232b0 // FUNCTION: SHH360 0x82943230
{
	TRndSceneList* pList = m_pInputLists[1];
	TRndSMData visMask(0);
	visMask.SetBit(0x7f);
	if (pList)
	{
		TRndSceneLink* pLink = pList->m_renderableList.GetHead();
		while (pLink)
		{
			TRndRenderable* pRenderable = static_cast<TRndRenderable*>(pLink->m_pData);
			TRndDynamicRenderable* pDynamic = const_cast<TRndDynamicRenderable*>(pRenderable->GetTransformParent());
			bool bUseRadianceGrid = !pDynamic->IsDisabledRadianceGrid();
			if (bUseRadianceGrid)
			{
				unsigned int beautyLit = 0;
				float beautyStrength = 0.0f;
				TRndVisualHintP_AddLight* pHint = pDynamic->GetRadianceHint();
				if (pDynamic->GetSceneManagementFlags() & visMask)
				{
					bool bGotRadiance = false;
					if (pDynamic->IsRequiringRadianceAndLightingCalc())
					{
						TRndSector* pSector;
						for (unsigned int i = 0; i < 8; ++i)
						{
							pSector = TRndPortalAgent::GetSector(pDynamic->m_currentSectors, i);
							if (!pSector)
								break;
							else if (pSector->m_pRadianceData)
								break;
						}
						if (pSector)
						{
							TRndRadiance* pRadiance = pSector->m_pRadianceData;
							if (pRadiance)
							{
#ifdef _XBOX
								const TBoundSphere& boundSphere = pDynamic->m_boundSphere[RndOutBufferIndex];
#else
								const TBoundSphere& boundSphere = pDynamic->m_boundSphere[0];
#endif
								TRndRadianceNodeHiRes radianceNode;
								float sunlightIntensity;
								if (pRadiance->GetNode(boundSphere.GetCenter(), radianceNode, sunlightIntensity, beautyLit))
								{
									if (!pHint)
									{
										pHint = pDynamic->VisualHintPersist_Light(0, 0, 0.0f, 6);
									}
									pHint->SetSunStrength(sunlightIntensity);
									if (bUseRadianceGrid)
									{
										TRndRadianceColourHiRes* pSrc = radianceNode.m_light;
										TRndColor* pDst = pHint->GetAmbient();
										unsigned int count = 6;
										while (count--)
										{
											*pDst = pSrc->GetRGB();
											++pDst;
											++pSrc;
										}
										bGotRadiance = true;
									}
								}
							}
						}
						pDynamic->ClearCalcRadianceAndLightingFlag();
					}
				}
			}
			pLink = pLink->m_pNext;
		}
	}
}











































































































// FUNCTION: SHH 0x11123a70 // FUNCTION: SHH360 0x829430d0

// FUNCTION: SHH 0x11123ab0 // FUNCTION: SHH360 0x82942cf8

// FUNCTION: SHH 0x11123bf0 // FUNCTION: SHH360 0x82942e18

// FUNCTION: SHH 0x11123cb0 // FUNCTION: SHH360 0x82942f30

// FUNCTION: SHH 0x11123d40 ?Shutdown@?$TRndStructPool@UTRndTexture@@@@QAEXXZ // FUNCTION: SHH360 0x82943598

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82942e08 ?SetSunStrength@TRndVisualHintP_AddLight@@QAAXM@Z
// FUNCTION: SHH360 0x829430a8 ??0?$TRndStructPool@UTRndTexture@@@@QAA@XZ
// FUNCTION: SHH360 0x829430c0 ??1TRndElement@?$TRndStructPool@UTRndTexture@@@@QAA@XZ
// FUNCTION: SHH360 0x829430c8 ??3TRndElement@?$TRndStructPool@UTRndTexture@@@@SAXPAX@Z
// FUNCTION: SHH360 0x82943140 ??_GTRndElement@?$TRndStructPool@UTRndTexture@@@@QAAPAXI@Z
// FUNCTION: SHH360 0x82943618 ??1?$TRndStructPool@UTRndTexture@@@@QAA@XZ

// FUNCTION: SHH360 0x83194fb0 static ??__Es_radianceTexturePool@@YAXXZ
// FUNCTION: SHH360 0x832dfe78 static ??__Fs_radianceTexturePool@@YAXXZ
