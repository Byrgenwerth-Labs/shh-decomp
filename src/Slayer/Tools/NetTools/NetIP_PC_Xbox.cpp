#ifdef _XBOX
#include <xtl.h>
#else
#include <winsock2.h>
#endif
#include <stdlib.h>
#include "NetTools.h"
// flags-x360: /Od /Ob0 /EHsc /GS-
// flags: /GS /Ob0






net_tools::TIPAddress net_tools::ip::GetHostByName(const char* hostName) // FUNCTION: SHH 0x111b8570 // FUNCTION: SHH360 0x829f5d20
{
#ifdef _XBOX
	return None();
#else
	hostent* host = gethostbyname(hostName);
	if (!host)
		return None();

	return TIPAddress(*reinterpret_cast<unsigned int*>(host->h_addr_list[0]));
#endif



}

TString net_tools::ip::GetHostByAddress(const net_tools::TIPAddress& addr) // FUNCTION: SHH 0x111b85c0 // FUNCTION: SHH360 0x829f5d50
{
#ifdef _XBOX
	return TString("");
#else
	TString strAddr = TIPAddress::GenerateIPString(addr);
	hostent* host = gethostbyaddr(*strAddr, strAddr.Length(), AF_INET);
	if (!host)
		return TString("");



	return TString(static_cast<const char*>(host->h_name));
#endif

}
