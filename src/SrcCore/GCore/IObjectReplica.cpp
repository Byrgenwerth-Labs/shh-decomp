#include "IObjectReplica.h"

// The PC build keeps the callbacks but does not transfer replica data.














int IObjectReplica::SendConstruction(int currentTime, int playerId, RakNet::BitStream* outBitStream, bool* includeTimestamp) // FUNCTION: SHH 0x102519c0 // FUNCTION: SHH360 0x82345e90
{
	return 0;




}
void IObjectReplica::SendDestruction(RakNet::BitStream* outBitStream, int playerId) // FUNCTION: SHH 0x102519d0 // FUNCTION: SHH360 0x82345e98
{



}
int IObjectReplica::ReceiveDestruction(RakNet::BitStream* inBitStream, int playerId) // FUNCTION: SHH 0x102519e0 // FUNCTION: SHH360 0x82345ea0
{
	return 0;




}
int IObjectReplica::SendScopeChange(bool inScope, RakNet::BitStream* outBitStream, int currentTime, int playerId) // FUNCTION: SHH 0x102519f0 // FUNCTION: SHH360 0x82345ea8
{
	return 0;




}
int IObjectReplica::ReceiveScopeChange(RakNet::BitStream* inBitStream, int playerId) // FUNCTION: SHH 0x10251a00 // FUNCTION: SHH360 0x82345eb0
{
	return 0;




}
int IObjectReplica::Serialize(bool* sendTimestamp, RakNet::BitStream* outBitStream, int lastSendTime, int* priority, int* reliability, int currentTime, int playerId) // FUNCTION: SHH 0x10251a10 // FUNCTION: SHH360 0x82345eb8
{
	return 0;




}
int IObjectReplica::Deserialize(RakNet::BitStream* inBitStream, int timestamp, int lastDeserializeTime, int playerId) // FUNCTION: SHH 0x10251a20 // FUNCTION: SHH360 0x82345ec0
{
	return 0;




}
bool IObjectReplica::IsNetworkIDAuthority() const // FUNCTION: SHH 0x10251a30 // FUNCTION: SHH360 0x82345ec8
{
	return false;




}
bool IObjectReplica::RequiresSetParent() const // FUNCTION: SHH 0x10251a40 // FUNCTION: SHH360 0x82345ed0
{
	return true;

}
