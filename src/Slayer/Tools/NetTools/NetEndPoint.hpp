#ifndef NETENDPOINT_HPP
#define NETENDPOINT_HPP

#include "NetIP.hpp"
#include "NetTools.h"

namespace net_tools
{
struct TIPEndPoint
{
	TIPEndPoint();
	TIPEndPoint(const TIPAddress& addr, int port) : m_addr(addr), m_port(port) {} // FUNCTION: SHH 0x111b8000 // FUNCTION: SHH360 0x829f8328
	TIPEndPoint(const TIPEndPoint& source);
	const TIPAddress& GetAddr() const { return m_addr; } // FUNCTION: SHH 0x111b7f40 // FUNCTION: SHH360 0x8230d5a8
	int GetPort() const { return m_port; } // FUNCTION: SHH 0x111bad50 // FUNCTION: SHH360 0x829f8420
	static TIPEndPoint None();

private:
	TIPAddress m_addr;
	int m_port;
};

inline TIPEndPoint TIPEndPoint::None() { return TIPEndPoint(ip::None(), 0); } // FUNCTION: SHH 0x111bac30 // FUNCTION: SHH360 0x829f82e8
}

#endif
