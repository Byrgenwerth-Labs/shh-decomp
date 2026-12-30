#include "IStreamBucket.h"
#include "InstanceManager.h"
#include "TInstRenderData.h"
#include <limits.h>
INSTANCE_IMPLEMENT(IStreamBucket, IEntity) // FUNCTION: SHH 0x102b6c10 // FUNCTION: SHH 0x102b6c20 // FUNCTION: SHH 0x102b6c30 // FUNCTION: SHH 0x102b6c40 // FUNCTION: SHH 0x102b6c50 // FUNCTION: SHH360 0x823951f8 // FUNCTION: SHH360 0x82395208 // FUNCTION: SHH360 0x82395218 // FUNCTION: SHH360 0x82395220 // FUNCTION: SHH360 0x82395230




IStreamBucket::IStreamBucket() // FUNCTION: SHH 0x102b6c90 // FUNCTION: SHH360 0x82395260
{
	m_index = -1;
	m_bucketSize = 0.0f;
	m_triggered = false;
}



IStreamBucket::~IStreamBucket() // FUNCTION: SHH 0x102b6ce0 // FUNCTION: SHH360 0x823952d0
{
}



void IStreamBucket::Trigger() // FUNCTION: SHH 0x102b6d00 // FUNCTION: SHH360 0x823952e0
{
	Parent::Trigger();

	m_triggered = true;
}



void IStreamBucket::Prop_Serialize() // FUNCTION: SHH 0x102b6d20 // FUNCTION: SHH360 0x82395318
{
	Parent::Prop_Serialize();

	GetClassScriptDef()->Prop_AddFlt("Bucket Size (in MB)", m_bucketSize, 0, 1.0f, 200.0f);
	GetClassScriptDef()->Prop_AddInt("__BucketIndex", m_index, 2, INT_MIN, INT_MAX);
}




void IStreamBucket::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) // FUNCTION: SHH 0x102b6da0 // FUNCTION: SHH360 0x823953b8
{
#ifndef _XBOX
	dList.Add(new TInstRenderDataSprite("StreamBucket", 32.0f));
	Parent::SlayEd_QueryDrawInfo(dList);
#endif
}
// Compiler-generated in this object:
// FUNCTION: SHH 0x102b7080 ??_GIStreamBucket@@UAEPAXI@Z // FUNCTION: SHH360 0x82395750
// FUNCTION: SHH 0x102b7410 ??_E?$TScriptDefTemplate@UIStreamBucket@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82395600

// FUNCTION: SHH360 0x823951f0 ??1?$TScriptDefTemplate@UIStreamBucket@@@@UAA@XZ
// FUNCTION: SHH360 0x823953c0 ??0?$TScriptDefTemplate@UIStreamBucket@@@@QAA@PBD0IH@Z

// FUNCTION: SHH360 0x8318de78 static ??__E__s_IStreamBucketScriptDef@@YAXXZ
// FUNCTION: SHH360 0x832de100 static ??__F__s_IStreamBucketScriptDef@@YAXXZ
