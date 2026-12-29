#include "PackageUtilities.h"

namespace
{
#ifdef _XBOX
	const char pc[16] = "pc";
	const char xenon[16] = "xenon";
	const char ps3[16] = "ps3";
#else
	const char pc[] = "pc";
	const char xenon[] = "xenon";
	const char ps3[] = "ps3";
#endif
}















const char* const PackageSystem::GetPlatformString(const TTargetPlatform platform) // FUNCTION: SHH 0x10bed3f0 // FUNCTION: SHH360 0x82eb72f8
{
	switch (platform)
	{
	case PLATFORM_USEDEFAULT:
	case PLATFORM_PC:
		return pc;

	case PLATFORM_XENON:
		return xenon;

	case PLATFORM_PS3:
		return ps3;
	}
	return 0;
}
