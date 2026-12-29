#ifndef NETSTREAM_HPP
#define NETSTREAM_HPP

#include "../../Standard/StdArchive.h"
#include "../../Standard/StdMem_Helper.h"

namespace net_tools
{
struct TSocket;

enum TStreamMode
{
	MODE_Read,
	MODE_Write
};

struct TNetStream : public TArchive
{
	int Read(void* dst, unsigned int len);
	virtual int Write(const void* src, unsigned int len);
	bool IsDataAvailable() const;
	int GetAvailableSize() const;
	virtual bool IsReading() { return m_mode == MODE_Read; } // FUNCTION: SHH 0x111bb460 // FUNCTION: SHH360 0x829f8b10
	void SetMode(TStreamMode);
	virtual void Serialize(void* buffer, int len) // FUNCTION: SHH 0x111bb480 // FUNCTION: SHH360 0x829f8b30
	{
		if (m_mode == MODE_Write)
			Write(buffer, len);
		else
			Read(buffer, len);
	}
	virtual TArchive& operator<<(bool& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb4d0 // FUNCTION: SHH360 0x829f8ba0
	virtual TArchive& operator<<(int& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb500 // FUNCTION: SHH360 0x829f8be8
	virtual TArchive& operator<<(unsigned int& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb530 // FUNCTION: SHH360 0x829f8c30
	virtual TArchive& operator<<(char& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb560 // FUNCTION: SHH360 0x829f8c78
	virtual TArchive& operator<<(unsigned char& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb590 // FUNCTION: SHH360 0x829f8cc0
	virtual TArchive& operator<<(short& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb5c0 // FUNCTION: SHH360 0x829f8d08
	virtual TArchive& operator<<(unsigned short& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb5f0 // FUNCTION: SHH360 0x829f8d50
	virtual TArchive& operator<<(float& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb620 // FUNCTION: SHH360 0x829f8d98
	virtual TArchive& operator<<(double& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb650 // FUNCTION: SHH360 0x829f8de0
	virtual TArchive& operator<<(unsigned __int64& v) { Serialize(&v, sizeof(v)); return *this; } // FUNCTION: SHH 0x111bb680 // FUNCTION: SHH360 0x829f8e28
	virtual TArchive& operator<<(char*& v) { Serialize(v, StrLen(v)); return *this; } // FUNCTION: SHH 0x111bb6b0 // FUNCTION: SHH360 0x829f8e70
	virtual const char* GetName() { return "<network>"; } // FUNCTION: SHH 0x111bb6f0 // FUNCTION: SHH360 0x829f8ec8
	virtual void Flush() {} // FUNCTION: SHH 0x111bb710 // FUNCTION: SHH360 0x829f8ed8
	virtual bool Tag(const char*) { return false; } // FUNCTION: SHH 0x111bb720 // FUNCTION: SHH360 0x829f8ee0
	virtual void LabelBegin(const char*) {} // FUNCTION: SHH 0x111bb740 // FUNCTION: SHH360 0x829f8ef0
	virtual void LabelEnd() {} // FUNCTION: SHH 0x111bb750 // FUNCTION: SHH360 0x829f8f00
	virtual unsigned int Pos() { return 0; } // FUNCTION: SHH 0x111bb760 // FUNCTION: SHH360 0x829f8f08
	virtual unsigned int Length() { return 0; } // FUNCTION: SHH 0x111bb770 // FUNCTION: SHH360 0x829f8f18
	virtual bool SeekPosition(int) { return false; } // FUNCTION: SHH 0x111bb780 // FUNCTION: SHH360 0x829f8f28
	virtual bool IsFileEIFF() { return false; } // FUNCTION: SHH 0x111bb7a0 // FUNCTION: SHH360 0x829f8f38
	virtual void BeginEIFFMode() {} // FUNCTION: SHH 0x111bb7b0 // FUNCTION: SHH360 0x829f8f48
	virtual void ChunkBegin(const char*, unsigned int, unsigned char, bool) {} // FUNCTION: SHH 0x111bb7c0 // FUNCTION: SHH360 0x829f8f50
	virtual void ChunkEnd(const char*) {} // FUNCTION: SHH 0x111bb7d0 // FUNCTION: SHH360 0x829f8f68
	virtual void EndEIFFMode() {} // FUNCTION: SHH 0x111bb7e0 // FUNCTION: SHH360 0x829f8f78
	virtual void FileDependencies(int&, TEIFFFileDependency*&) {} // FUNCTION: SHH 0x111bb7f0 // FUNCTION: SHH360 0x829f8f80
	virtual int SizePush() { return 0; } // FUNCTION: SHH 0x111bb800 // FUNCTION: SHH360 0x829f8f90
	virtual int SizePop() { return 0; } // FUNCTION: SHH 0x111bb810 // FUNCTION: SHH360 0x829f8fa0
	virtual void MarkPushLocation() {} // FUNCTION: SHH 0x111bb820 // FUNCTION: SHH360 0x829f8fb0
	virtual void MarkPopLocation() {} // FUNCTION: SHH 0x111bb830 // FUNCTION: SHH360 0x829f8fb8
	virtual void MarkSkip(bool) {} // FUNCTION: SHH 0x111bb840 // FUNCTION: SHH360 0x829f8fc0
	TNetStream(TSocket* socket, TStreamMode mode);
	virtual ~TNetStream();
private:
	TStreamMode m_mode;
	TSocket* m_socket;
};

struct TNetBufferedStreamWriter : public TNetStream
{
	TNetBufferedStreamWriter(TSocket* socket, int bufferSize);
	virtual ~TNetBufferedStreamWriter();
	virtual bool IsReading() const { return false; } // FUNCTION: SHH 0x111bb890 // FUNCTION: SHH360 0x829f9018
	virtual void Flush();
	virtual int Write(const void* src, unsigned int len);
	virtual TArchive& operator<<(const char* v) { Serialize(&v, StrLen(v)); return *this; } // FUNCTION: SHH 0x111bb8a0 // FUNCTION: SHH360 0x829f9028

private:
	int m_pos;
	unsigned char* m_buffer;
	int m_bufferSize;
};
}

#endif
