// NetworkImplement.cpp -- networking interface for builds with networking disabled.
#include "NetworkImplement.h"
#include "../../Standard/StdString.h"

namespace RakNet
{
	void GET_BASE_OBJECT_FROM_ID();
}





































void RakNet::GET_BASE_OBJECT_FROM_ID() // FUNCTION: SHH 0x10f6b7e0 // FUNCTION: SHH360 0x829da598
{
}



void TNetwork::LogPackets() // FUNCTION: SHH 0x10f6b7f0 // FUNCTION: SHH360 0x829da5a0
{
}








void TNetwork::Allocate() // FUNCTION: SHH 0x10f6b800 // FUNCTION: SHH360 0x829da5a8
{
}










































void TNetwork::Deallocate() // FUNCTION: SHH 0x10f6b810 // FUNCTION: SHH360 0x829da5b0
{
}






















unsigned int TNetwork::GetNetworkTime() // FUNCTION: SHH 0x10f6b820 // FUNCTION: SHH360 0x829da5b8
{




	return 0;
}

TNetwork::TNetwork() // FUNCTION: SHH 0x10f6b830 // FUNCTION: SHH360 0x829da5c0
{
}




TNetwork::~TNetwork() // FUNCTION: SHH 0x10f6b840 // FUNCTION: SHH360 0x829da5c8
{
}



void TNetwork::InitializeSecurity(unsigned char* pubKeyE, unsigned char* pubKeyN, unsigned char* privKeyP, unsigned char* privKeyQ) // FUNCTION: SHH 0x10f6b850 // FUNCTION: SHH360 0x829da5d0
{
}






bool TNetwork::Initialize(unsigned short maximumNumberOfPeers, unsigned short maximumNumberOfIncomingConnections, unsigned short localPort) // FUNCTION: SHH 0x10f6b860 // FUNCTION: SHH360 0x829da5d8
{





	return false;
}

bool TNetwork::Connect(TString, unsigned short) // FUNCTION: SHH 0x10f6b870 // FUNCTION: SHH360 0x829da5e0
{







	return false;
}

bool TNetwork::IsActive() // FUNCTION: SHH 0x10f6b890 // FUNCTION: SHH360 0x829da608
{




	return false;
}

bool TNetwork::Send(TBitStream* bitStream, int priority, int reliability, unsigned char orderingChannel, int playerId) // FUNCTION: SHH 0x10f6b8a0 // FUNCTION: SHH360 0x829da610
{







	return false;
}

void TNetwork::Disconnect() // FUNCTION: SHH 0x10f6b8b0 // FUNCTION: SHH360 0x829da618
{
}




int* TNetwork::Receive() // FUNCTION: SHH 0x10f6b8c0 // FUNCTION: SHH360 0x829da620
{




	return 0;
}

void TNetwork::DeallocatePacket(int* packet) // FUNCTION: SHH 0x10f6b8d0 // FUNCTION: SHH360 0x829da628
{
}




int* const TNetwork::GetStatistics(int playerId) // FUNCTION: SHH 0x10f6b8e0 // FUNCTION: SHH360 0x829da630
{




	return 0;
}

unsigned short TNetwork::GetMaximumNumberOfPeers() // FUNCTION: SHH 0x10f6b8f0 // FUNCTION: SHH360 0x829da638
{




	return 0;
}

unsigned short TNetwork::GetMaximumIncomingConnections() // FUNCTION: SHH 0x10f6b900 // FUNCTION: SHH360 0x829da640
{




	return 0;
}

bool TNetwork::GetConnectionList(int* remoteSystems, unsigned short* numberOfSystems) // FUNCTION: SHH 0x10f6b910 // FUNCTION: SHH360 0x829da648
{




	return false;
}

int TNetwork::GetPlayerIDFromIndex(int index) // FUNCTION: SHH 0x10f6b920 // FUNCTION: SHH360 0x829da650
{




	return 0;
}

const unsigned char* TNetwork::PlayerIDToDottedIP(int playerId) // FUNCTION: SHH 0x10f6b930 // FUNCTION: SHH360 0x829da658
{




	return 0;
}

bool TNetwork::ValidID(int playerId) // FUNCTION: SHH 0x10f6b940 // FUNCTION: SHH360 0x829da660
{




	return false;
}
int TNetwork::GetAveragePing(int playerId) // FUNCTION: SHH 0x10f6b950 // FUNCTION: SHH360 0x829da668
{




	return 0;
}

int TNetwork::GetLastPing(int playerId) // FUNCTION: SHH 0x10f6b960 // FUNCTION: SHH360 0x829da670
{




	return 0;
}

int TNetwork::GetLowestPing(int playerId) // FUNCTION: SHH 0x10f6b970 // FUNCTION: SHH360 0x829da678
{




	return 0;
}
void TNetwork::RegisterStaticRPC(const char* uniqueID, void (*functionPointer)(TRPCParameters*)) // FUNCTION: SHH 0x10f6b980 // FUNCTION: SHH360 0x829da680
{
}




void TNetwork::RegisterClassMemberRPC(const char* uniqueID, void* functionPointer) // FUNCTION: SHH 0x10f6b990 // FUNCTION: SHH360 0x829da688
{
}




bool TNetwork::RPC(const char* uniqueID, const char* data, unsigned int bitLength, int priority, int reliability, unsigned char orderingChannel, int playerId, bool broadcast, bool shiftTimestamp, int objectID, TBitStream* reply) // FUNCTION: SHH 0x10f6b9a0 // FUNCTION: SHH360 0x829da690
{




	return true;
}

bool TNetwork::RPC(const char* uniqueID, TBitStream* bitStream, int priority, int reliability, unsigned char orderingChannel, int playerId, bool broadcast, bool shiftTimestamp, int objectID, TBitStream* reply) // FUNCTION: SHH 0x10f6b9b0 // FUNCTION: SHH360 0x829da698
{




	return true;
}

void TNetwork::EncodeString(const char* input, unsigned int maxCharsToWrite, TBitStream* output) // FUNCTION: SHH 0x10f6b9c0 // FUNCTION: SHH360 0x829da6a0
{
}




bool TNetwork::DecodeString(char* output, unsigned int maxCharsToWrite, TBitStream* input) // FUNCTION: SHH 0x10f6b9d0 // FUNCTION: SHH360 0x829da6a8
{




	return true;
}

int TNetwork::GetInternalID() // FUNCTION: SHH 0x10f6b9e0 // FUNCTION: SHH360 0x829da6b0
{




	return 0;
}

int TNetwork::GetExternalID(int target) // FUNCTION: SHH 0x10f6b9f0 // FUNCTION: SHH360 0x829da6b8
{




	return 0;
}

void TNetwork::IPToPlayerID(const char* host, unsigned short remotePort, int* playerId) // FUNCTION: SHH 0x10f6ba00 // FUNCTION: SHH360 0x829da6c0
{
}



RakPeerInterface* TNetwork::GetPeer() // FUNCTION: SHH 0x10f6ba10 // FUNCTION: SHH360 0x829da6c8
{




	return 0;
}
void TNetwork::ApplyNetworkSimulator(unsigned short maxPacketsOnWire, unsigned short minExtraPing, unsigned short extraPingVariance) // FUNCTION: SHH 0x10f6ba20 // FUNCTION: SHH360 0x829da6d0
{
}




bool TNetwork::IsNetworkSimulatorActive() // FUNCTION: SHH 0x10f6ba30 // FUNCTION: SHH360 0x829da6d8
{




	return false;
}

void TNetwork::AddCommandParser(CommandParserInterface* commandParser) // FUNCTION: SHH 0x10f6ba40 // FUNCTION: SHH360 0x829da6e0
{
}



void TNetwork::RemoveCommandParser(CommandParserInterface* commandParser) // FUNCTION: SHH 0x10f6ba50 // FUNCTION: SHH360 0x829da6e8
{
}



void TNetwork::LogToConsole(const char* channelName, const char* log) // FUNCTION: SHH 0x10f6ba60 // FUNCTION: SHH360 0x829da6f0
{
}




void TNetwork::UpdateConsoleServer() // FUNCTION: SHH 0x10f6ba70 // FUNCTION: SHH360 0x829da6f8
{
}




void TNetwork::Construct(Replica* replica, int playerId, bool broadcast) // FUNCTION: SHH 0x10f6ba80 // FUNCTION: SHH360 0x829da700
{
}



void TNetwork::Destruct(Replica* replica, int playerId, bool broadcast) // FUNCTION: SHH 0x10f6ba90 // FUNCTION: SHH360 0x829da708
{
}



void TNetwork::DereferencePointer(Replica* replica) // FUNCTION: SHH 0x10f6baa0 // FUNCTION: SHH360 0x829da710
{
}



void TNetwork::SetScope(Replica* replica, bool inScope, int playerId, bool broadcast) // FUNCTION: SHH 0x10f6bab0 // FUNCTION: SHH360 0x829da718
{
}



void TNetwork::SignalSerializeNeeded(Replica* replica, int playerId, bool broadcast) // FUNCTION: SHH 0x10f6bac0 // FUNCTION: SHH360 0x829da720
{
}



void TNetwork::SetReceiveConstructionCB(int (*constructionCB)(TBitStream*, unsigned int, int, int, ReplicaManager*)) // FUNCTION: SHH 0x10f6bad0 // FUNCTION: SHH360 0x829da728
{
}



void TNetwork::SetDownloadCompleteCB(int (*sendDownloadCompleteCB)(TBitStream*, unsigned int, int, ReplicaManager*), int (*receiveDownloadCompleteCB)(TBitStream*, int, ReplicaManager*)) // FUNCTION: SHH 0x10f6bae0 // FUNCTION: SHH360 0x829da730
{
}



bool TNetwork::IsConstructed(Replica* replica, int playerId) // FUNCTION: SHH 0x10f6baf0 // FUNCTION: SHH360 0x829da738
{




	return false;
}
bool TNetwork::IsInScope(Replica* replica, int playerId) // FUNCTION: SHH 0x10f6bb00 // FUNCTION: SHH360 0x829da740
{




	return false;
}
unsigned int TNetwork::GetReplicaCount() // FUNCTION: SHH 0x10f6bb10 // FUNCTION: SHH360 0x829da748
{




	return 0;
}
Replica* TNetwork::GetReplicaAtIndex(unsigned int index) // FUNCTION: SHH 0x10f6bb20 // FUNCTION: SHH360 0x829da750
{




	return 0;
}
bool TNetwork::IsReplicationEnabled() // FUNCTION: SHH 0x10f6bb30 // FUNCTION: SHH360 0x829da758
{




	return false;
}
void TNetwork::EnableReplication(bool b) // FUNCTION: SHH 0x10f6bb40 // FUNCTION: SHH360 0x829da760
{
}



