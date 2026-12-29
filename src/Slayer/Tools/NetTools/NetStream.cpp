// NetStream.cpp -- socket-backed archives and buffered writes.
#include "../../Standard/StdMem_Track.h"
#include "NetStream.hpp"
#include "NetSocket.hpp"
#include "../../Standard/StdAssert.h"
net_tools::TNetStream::TNetStream(net_tools::TSocket* socket, net_tools::TStreamMode mode) : m_mode(mode), m_socket(socket) // FUNCTION: SHH 0x111bad70 // FUNCTION: SHH360 0x829f8430
{
}
// flags: /GS /Ob0 /GR
net_tools::TNetStream::~TNetStream() // FUNCTION: SHH 0x111badb0 // FUNCTION: SHH360 0x829f8490
{
}
// flags-x360: /Od /Ob0 /EHsc /GS-
int net_tools::TNetStream::Read(void* dst, unsigned int len) // FUNCTION: SHH 0x111badd0 // FUNCTION: SHH360 0x829f84d0
{
	ASSERTMSG(m_socket, "No socket for read");
	int bytes = m_socket->Receive(static_cast<char*>(dst), 0, len, 0);
	return bytes;
}

int net_tools::TNetStream::Write(const void* src, unsigned int len) // FUNCTION: SHH 0x111bae90 // FUNCTION: SHH360 0x829f85b0
{
	ASSERTMSG(m_socket, "No socket for write");
	int bytes = m_socket->Send(static_cast<const char*>(src), 0, len, 0);
	return bytes;
}

bool net_tools::TNetStream::IsDataAvailable() const // FUNCTION: SHH 0x111baf50 // FUNCTION: SHH360 0x829f8690
{
	ASSERTMSG(m_socket, "No socket to check data for");
	return m_socket->Poll(TSocket::SELECT_Read, 0);
}

int net_tools::TNetStream::GetAvailableSize() const // FUNCTION: SHH 0x111bb000 // FUNCTION: SHH360 0x829f8758
{
	ASSERTMSG(m_socket, "No socket to check data size for");
	return m_socket->GetAvailable();
}

net_tools::TNetBufferedStreamWriter::TNetBufferedStreamWriter(net_tools::TSocket* socket, int bufferSize) : TNetStream(socket, MODE_Write), m_buffer(0), m_bufferSize(bufferSize) // FUNCTION: SHH 0x111bb0b0 // FUNCTION: SHH360 0x829f8818
{
	ASSERT(m_bufferSize > 4);
	m_buffer = new unsigned char[m_bufferSize];
	m_pos = 0;
}

net_tools::TNetBufferedStreamWriter::~TNetBufferedStreamWriter() // FUNCTION: SHH 0x111bb180 // FUNCTION: SHH360 0x829f8908
{
	Flush();
	delete[] m_buffer;
}

int net_tools::TNetBufferedStreamWriter::Write(const void* src, unsigned int len) // FUNCTION: SHH 0x111bb200 // FUNCTION: SHH360 0x829f8990
{
	if (m_pos + len >= m_bufferSize)
	{
		Flush();
	}
	int size = len;

	while (len >= m_bufferSize)
	{
		// The original reuses the start of src for each full chunk.
		MemCpy(m_buffer + m_pos, src, m_bufferSize);
		m_pos += m_bufferSize;
		Flush();
		len -= m_bufferSize;
	}

	MemCpy(m_buffer + m_pos, src, len);
	m_pos += len;

	return size;
}

void net_tools::TNetBufferedStreamWriter::Flush() // FUNCTION: SHH 0x111bb2c0 // FUNCTION: SHH360 0x829f8ab8
{
	if (m_pos)
	{
		TNetStream::Write(m_buffer, m_pos);
		m_pos = 0;
	}
}

// Compiler-generated in this object.
// FUNCTION: SHH 0x111bb850 ??_ETNetStream@net_tools@@UAEPAXI@Z // FUNCTION: SHH360 0x829f8fd0
// FUNCTION: SHH 0x111bb8e0 ??_ETNetBufferedStreamWriter@net_tools@@UAEPAXI@Z // FUNCTION: SHH360 0x829f9078
