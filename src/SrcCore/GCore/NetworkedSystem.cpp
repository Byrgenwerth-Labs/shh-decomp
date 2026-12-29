#include "NetworkedSystem.h"














TNetworkedSystem::TNetworkedSystem() // FUNCTION: SHH 0x10251a70 // FUNCTION: SHH360 0x82345ed8
{

	m_playerId = 0;

}
TNetworkedSystem::~TNetworkedSystem() // FUNCTION: SHH 0x10251aa0 // FUNCTION: SHH360 0x82345ef0
{


}

void TNetworkedSystem::OnAllocation() // FUNCTION: SHH 0x10251ac0 // FUNCTION: SHH360 0x82345f00
{
}

void TNetworkedSystem::OnConnectionRequestAccepted() // FUNCTION: SHH 0x10251ad0 // FUNCTION: SHH360 0x82345f08
{
}

void TNetworkedSystem::OnNewIncomingConnection() // FUNCTION: SHH 0x10251ae0 // FUNCTION: SHH360 0x82345f10
{
}

void TNetworkedSystem::OnDisconnectionNotification() // FUNCTION: SHH 0x10251af0 // FUNCTION: SHH360 0x82345f18
{
}

void TNetworkedSystem::OnConnectionLost() // FUNCTION: SHH 0x10251b00 // FUNCTION: SHH360 0x82345f20
{
}

int TNetworkedSystem::GetPlayerID() const // FUNCTION: SHH 0x10251b10 // FUNCTION: SHH360 0x82345f28
{
	return m_playerId;
}

void TNetworkedSystem::FrameUpdate(float elapsed) // FUNCTION: SHH 0x10251b30 // FUNCTION: SHH360 0x82345f30
{
}

void TNetworkedSystem::NetSerialize(TBitStream* bitStream) // FUNCTION: SHH 0x10251b40 // FUNCTION: SHH360 0x82345f38
{
}

bool TNetworkedSystem::NetDeserialize(TBitStream* bitStream) // FUNCTION: SHH 0x10251b50 // FUNCTION: SHH360 0x82345f40
{
	return false;
}
