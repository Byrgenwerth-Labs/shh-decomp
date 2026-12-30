// include: c:\slayer\PC
#ifdef _XBOX
#include "Slayer/Standard/TXMLPropertyFormatter.h" // FUNCTION: SHH360 0x82bd8f40 static ValidateName
#endif
#include "../../StdAudioPlayer.h"
#include "../../StdAudioEvent.h"
#include "../../StdAudioContext.h"
#include "../../StdAudioPatch.h"
#include "../../StdAudioPlug.h"
#include "StdAudioDebug.h"
#include "StdAudioLockAuto.h"
#include "../../../Standard/StdFileRequest.h"
#include "../../../StdGlobal/EGInterface.h"
#include <TXMLPropertyFormatter.hpp>
#include "../../StdAudioFilter.h"
using namespace StdAudio;
namespace StdAudio {
unsigned int s_nStreams = 0; // GLOBAL: SHH 0x11b7ce74
StdAudioLock s_lStreamCount; } // GLOBAL: SHH 0x11b7ce88
StdAudio::StdAudioStream::StdAudioStream() // FUNCTION: SHH 0x10c5f930 // FUNCTION: SHH360 0x82bd9df0
{
	m_Length = 0;
	m_hFile = 0;
	m_pbOutput = 0;
	m_Size = sizeof(StdAudioStream);
	m_Type = SA_ITEM_STREAM;
	m_cQualifiedFileAndPathBuffer[0] = '\0';
	m_sQualifiedFileAndPath = m_cQualifiedFileAndPathBuffer;
	m_bIsCounted = false;
	m_bIsReadPending.Set(false);
	m_bIsOpening.Set(false);
	m_bIsDetaching.Set(false);
#ifndef _XBOX
	unk5C.Set(false);
#endif
	StdAudioStream::Reset();
}
StdAudio::StdAudioStream::~StdAudioStream() // FUNCTION: SHH 0x10c5fab0 // FUNCTION: SHH360 0x82bd90f0
{
#ifndef _XBOX
	unk5C.Set(true);
	if (m_bIsAttached)
	{



		STDAUDIO_DEBUG("Stream is attached at destroy time!");
		DumpToDebug();
	}
#endif
	while ((m_bIsOpening.Get() || m_bIsReadPending.Get()) && !m_pContext->IsDying())
	{
		STD_PC_ONLY(STDAUDIO_DEBUG("Read or opening pending during object destruction; waiting");)
		StdAudioRest::Rest();
	}
	STD_PC_ONLY(StdAudioLockAuto autoLock(m_lReadIssue);)
	if (m_hFile)
	{



		STD_PC_ONLY(STDAUDIO_DEBUG("Closing file");)
		StdFile::AsyncClose(m_hFile, 0, 0, 0);
	}
	{
		StdAudioLockAuto autoLock(s_lStreamCount);
		if (m_bIsCounted)
		{
			s_nStreams--;
			m_bIsCounted = false;
		}
	}
}




#ifdef _XBOX
StdAudio::SA_ERROR StdAudio::StdAudioStream::Reset() // FUNCTION: SHH360 0x82bd9230
{ while (m_bIsReadPending.Get() && !m_pContext->IsDying()) {
	STDAUDIO_DEBUG("Read or opening pending during stream reset; waiting");
	StdAudioRest::Rest(); } m_nReadHead = 0; return StdAudioProcess::Reset(); }
#else
StdAudio::SA_ERROR StdAudio::StdAudioStream::Reset() // FUNCTION: SHH 0x10c5fd10
{
	while (m_bIsReadPending.Get() && !m_pContext->IsDying())
	{
		STDAUDIO_DEBUG("Read or opening pending during stream reset; waiting");
		StdAudioRest::Rest();
	}
	m_nReadHead = 0;
	return StdAudioProcess::Reset();
}
#endif
StdAudio::SA_ERROR StdAudio::StdAudioStream::Prebuffer() // FUNCTION: SHH 0x10c5fda0 // FUNCTION: SHH360 0x82bd9010
{
	return SA_ERROR_OK;
}
StdAudio::SA_ERROR StdAudio::StdAudioStream::Prebuffer(StdAudioString sFileName) // FUNCTION: SHH 0x10c5fdb0 // FUNCTION: SHH360 0x82bd9018
{
	m_FileName = sFileName;
	return Prebuffer();
}
StdAudio::SA_ERROR StdAudio::StdAudioStream::ProcessEvent(StdAudio::StdAudioEvent* pCurrentEvent) // FUNCTION: SHH 0x10c5fe20 // FUNCTION: SHH360 0x82bd9078
{
	switch (pCurrentEvent->m_EventType)
	{
	case SA_EVENT_STOP:
		Detach();
		break;
	}
	return StdAudioProcess::ProcessEvent(pCurrentEvent);
}
namespace StdAudio
{
#ifdef _XBOX
static void StdAudioStreamOpenCallback(StdFileCallbackResults& results, void* pData);
static void StdAudioStreamReadCallback(StdFileCallbackResults& results, void* pData);
static void StdAudioStreamSeekCallback(StdFileCallbackResults& results, void* pData);
}
#else
static bool CheckDeferredDestroy(StdAudioStream* pStream)
{
	StdAudioPlayer* pPlayer = 0;
	if (pStream)
		pPlayer = pStream->m_pParentPlayer;
	if (pPlayer && pPlayer->unk7C.Get())
	{






		STDAUDIO_DEBUG("Deferred destruction of player and dependents occurring on I/O:");
		pPlayer->DumpToDebug();
		pStream->m_bIsOpening.Set(false);
		pStream->m_bIsReadPending.Set(false);
		pPlayer->Detach();
		pPlayer->DestroyDependents();
		delete pPlayer;
		return true;
	}
	return false;
}
static void StdAudioStreamOpenCallback(StdFileCallbackResults& results, void* pData) // FUNCTION: SHH 0x10c61330 static StdAudio::StdAudioStreamOpenCallback
{
	StdAudioStream* pStream = static_cast<StdAudioStream*>(pData);
	if (!pStream->m_pContext || !pStream->m_Id || IsError(pStream->m_Id))
	{













		STDAUDIO_DEBUG("Invalid context callback on open -- audio engine may have been shut down");
		return;
	}
	if (results.ErrorCode)
	{

		STDAUDIO_DEBUG(*TString("Error in AsyncOpen: file name %s: does input stream file exist?", *pStream->m_sQualifiedFileAndPath));
		if (pStream->m_pParentPlayer)
			pStream->m_pParentPlayer->Stop();
		else
			pStream->Stop();
		pStream->m_bIsOpening.Set(false);
		return;
	}
	else
	{
		pStream->m_Length = StdFile::Length(*pStream->m_sQualifiedFileAndPath);
		if (pStream->m_Length <= 0)
		{











			STDAUDIO_DEBUG(*TString("Stream not found: %s", *pStream->m_sQualifiedFileAndPath));
			pStream->m_pbOutput->Unlock();
			if (pStream->m_pParentPlayer)
				pStream->m_pParentPlayer->Stop();
			else
				pStream->Stop();
		}
		if (CheckDeferredDestroy(pStream))
			return;
		pStream->m_bIsOpening.Set(false);
	}
}
static void StdAudioStreamReadCallback(StdFileCallbackResults& results, void* pData) // FUNCTION: SHH 0x10c60530 static StdAudio::StdAudioStreamReadCallback
{
	StdAudioStream* pStream = static_cast<StdAudioStream*>(pData);
	if (!pStream->m_pContext || !pStream->m_Id || IsError(pStream->m_Id))
	{
#endif
#ifdef _XBOX
StdAudio::SA_ERROR StdAudio::StdAudioStream::Heartbeat(const double& timeToWork) // FUNCTION: SHH360 0x82bd9f30
{
	unsigned int nRequestedSamples;
	StdAudioLockAuto autoLock(m_lReadIssue);
	if (m_bIsOpening.Get() || m_bIsReadPending.Get() || m_bIsDetaching.Get()
		|| !m_hFile || !m_Length || !m_bIsAttached)
		return StdAudioProcess::Heartbeat(timeToWork);
	if (m_pbOutput && m_pbOutput->IsReceivingInput())
		m_pbOutput->Heartbeat(0.0);
	if (m_nReadHead >= static_cast<unsigned int>(m_Length) && m_pParentPlayer && m_pParentPlayer->WillLoop())
	{
		m_bIsReadPending.Set(true);
		m_nReadHead = 0;
		int sfErr = StdFile::AsyncSeek(m_hFile, SeekPosStart, 0, StdAudioStreamSeekCallback, 0, this);
		if (sfErr)
		{
#else






		STDAUDIO_DEBUG("Invalid context callback on read -- engine may have been shut down");
		return;
	}
	if (results.ErrorCode)
	{

		STDAUDIO_DEBUG("Error in AsyncRead: does input stream file exist?");
		pStream->Stop();
		return;
	}
	StdAudioPatchByte* ppbOutput = pStream->m_pbOutput;
	if (ppbOutput)
	{
		if (IsError(ppbOutput->m_Id))
		{





			STDAUDIO_DEBUG("Async callback received after outgoing patch was destroyed!");
			return;
		}
		SA_ERROR eResult;
		while (IsError(eResult = ppbOutput->Lock()))
		{
			if (eResult == SA_ERROR_CANNOT_LOCK)
				StdAudioRest::Rest();
			else


				STDAUDIO_DEBUG("Could not lock downstream patch for release of buffer");
		}
		ppbOutput->unk5C.Set(false);
		ppbOutput->ReleaseInputBuffer();
		ppbOutput->Unlock();
	}
	else
	{

#endif
			STD_XBOX_ONLY(STDAUDIO_DEBUG("Async seek request rejected"); Stop(); return SA_ERROR_PATCH_EMPTY; })
		STD_PC_ONLY(STDAUDIO_DEBUG("Input buffer vanished -- was stream detached?");)
#ifndef _XBOX
	}
	if (!ppbOutput->m_bBufferEnabled.Get())
	{
		STDAUDIO_DEBUG("Buffer disabled at conclusion of read!");
		pStream->DumpToDebug();
	}
	if (CheckDeferredDestroy(pStream))
		return;
	pStream->m_bIsReadPending.Set(false);
}
static void StdAudioStreamSeekCallback(StdFileCallbackResults& results, void* pData) // FUNCTION: SHH 0x10c608c0 static StdAudio::StdAudioStreamSeekCallback
{
	StdAudioStream* pStream = static_cast<StdAudioStream*>(pData);
	if (results.ErrorCode)
	{








		STDAUDIO_DEBUG("Error in AsyncSeek: does input stream file exist?");
		pStream->Stop();
	}
	else
	{
		pStream->m_bIsReadPending.Set(false);
	}
}
}
StdAudio::SA_ERROR StdAudio::StdAudioStream::Heartbeat(const double& timeToWork) // FUNCTION: SHH 0x10c5fe60
{
	unsigned int nRequestedSamples;
	StdAudioLockAuto autoLock(m_lReadIssue);
	if (m_bIsOpening.Get() || m_bIsReadPending.Get() || m_bIsDetaching.Get() || !m_pParentPlayer || (m_pParentPlayer && m_pParentPlayer->unk7C.Get()) || !m_hFile || !m_Length || !m_bIsAttached)
		return StdAudioProcess::Heartbeat(timeToWork);
	if (m_pbOutput && m_pbOutput->IsReceivingInput())
		m_pbOutput->Heartbeat(0.0);
	if (m_nReadHead >= static_cast<unsigned int>(m_Length) && m_pParentPlayer && m_pParentPlayer->WillLoop())
	{
		m_bIsReadPending.Set(true);
		m_nReadHead = 0;
		int sfErr = StdFile::AsyncSeek(m_hFile, SeekPosStart, 0, StdAudioStreamSeekCallback, 0, this);
		if (sfErr)
		{
#endif
#ifdef _XBOX
		return StdAudioProcess::Heartbeat(timeToWork);
	}
	if (m_nReadHead >= static_cast<unsigned int>(m_Length))
		return StdAudioProcess::Heartbeat(timeToWork);
	nRequestedSamples = 0x30000;
	if (!m_pbOutput)
		return SA_ERROR_CANNOT_ATTACH;
	if (m_pbOutput->IsReceivingInput())
		return StdAudioProcess::Heartbeat(timeToWork);
	if (IsError(m_pbOutput->Lock()))
		return SA_ERROR_CANNOT_LOCK;
	if (m_nReadHead + 0x30000 > static_cast<unsigned int>(m_Length))
		nRequestedSamples = m_Length - m_nReadHead;
	if (m_nReadHead + 0x2000 >= static_cast<unsigned int>(m_Length))
	{
		m_pbOutput->SetInputAlignment(1);
		nRequestedSamples = m_Length - m_nReadHead;
		if (m_nReadHead >= static_cast<unsigned int>(m_Length))
		{
			m_pbOutput->Unlock();
			return StdAudioProcess::Heartbeat(timeToWork);
		}
	}
	unsigned int nActualSamples;
	m_pbOutput->AcquireInputBuffer(nRequestedSamples, &m_pReadBuffer, nActualSamples);
	if (nActualSamples)
	{
		m_bIsReadPending.Set(true);
		m_nReadHead += nActualSamples;
		int sfErr = StdFile::AsyncRead(m_hFile, nActualSamples, m_pReadBuffer, StdAudioStreamReadCallback, 0, this);
		if (sfErr)
		{
			STDAUDIO_DEBUG("Async read request rejected");
			Stop();
			m_pbOutput->ReleaseInputBuffer();
			m_pbOutput->Unlock();
			return SA_ERROR_PATCH_EMPTY;
		}
	}
	else
	{
		m_pbOutput->ReleaseInputBuffer();
	}
	m_pbOutput->Unlock();
	return StdAudioProcess::Heartbeat(timeToWork);
}
unsigned int StdAudio::StdAudioStream::GetDataLength() // FUNCTION: SHH360 0x82bd90d8
{
	if (m_Length)
		return m_Length;
	return SA_ERROR_UNKNOWN_LENGTH;
}
#else



			STDAUDIO_DEBUG("Async seek request rejected");
			Stop();
			return SA_ERROR_PATCH_EMPTY;
		}
		return StdAudioProcess::Heartbeat(timeToWork);
	}
	if (m_nReadHead >= static_cast<unsigned int>(m_Length))
		return StdAudioProcess::Heartbeat(timeToWork);
	nRequestedSamples = 0x30000;
#endif
	STD_PC_ONLY(if (!m_pbOutput) return SA_ERROR_CANNOT_ATTACH;) STD_XBOX_ONLY(void StdAudio::StdAudioStream::XML_Serialize(TXMLPropertyFormatter& f) { StdAudioProcess::XML_Serialize(f);) // FUNCTION: SHH360 0x82bda2d0
	STD_PC_ONLY(if (m_pbOutput->IsReceivingInput())) STD_XBOX_ONLY(if (f.XML_IsReading()) { TString fileName; fileName = *m_FileName;)
		STD_PC_ONLY(return StdAudioProcess::Heartbeat(timeToWork);) STD_XBOX_ONLY(STDAUDIO_DEBUG("Serializing into temp name!");)
#ifndef _XBOX
	if (IsError(m_pbOutput->Lock()))
		return SA_ERROR_CANNOT_LOCK;
	if (m_nReadHead + 0x30000 > static_cast<unsigned int>(m_Length))
		nRequestedSamples = m_Length - m_nReadHead;
	if (m_nReadHead + 0x2000 >= static_cast<unsigned int>(m_Length))
	{
		m_pbOutput->SetInputAlignment(1);
		nRequestedSamples = m_Length - m_nReadHead;
		if (m_nReadHead >= static_cast<unsigned int>(m_Length))
		{
			m_pbOutput->Unlock();
#else
		f.XML_Attr("FileName", fileName);
		m_FileName = fileName.GetBufPtr();
	}
	else
	{
		TString fileName;
		if (!m_FileName.IsEmpty())
		{
			TFileName tfnFile(*m_FileName, LOWERCASE); fileName = tfnFile.GetFile(REMOVE_EXT);
		}
		f.XML_Attr("FileName", fileName);
	}
}
StdAudio::SA_ERROR StdAudio::StdAudioStream::Attach() { // FUNCTION: SHH360 0x82bd9688
	StdAudioLockAuto readLock(m_lReadIssue);
	if (m_pContext->GetPreCaching()) return SA_ERROR_CANNOT_ATTACH;
	if (m_FileName == "") return SA_ERROR_CANNOT_ATTACH;
	if (CountOutputPlugs() != 1) return SA_ERROR_CANNOT_ATTACH;
	StdAudioPlug* ppOutput = GetOutputPlug();
	if (ppOutput->m_MajorType != SA_PATCH_AUDIO || ppOutput->m_MinorType.m_Intrinsic != SA_INTRINSIC_BYTE) { ppOutput->Unlock(); return SA_ERROR_CANNOT_ATTACH; }
	ppOutput->Unlock();
	if (m_sQualifiedFileAndPath.IsEmpty())
	{
		strcpy(m_cQualifiedFileAndPathBuffer, *m_FileName);
		if (m_pContext->GetFileAccessMethod() == SA_USING_RESOURCE_MANAGER)
		{
			TFileName tfnInput(*m_sQualifiedFileAndPath, LOWERCASE);
			TFileName tfnOutput;
			if (IStandard->base.pIF->pRes->QueryPath(tfnInput.GetFile(REMOVE_EXT), RESOURCETYPE_OGG_VORBIS, tfnOutput))
				tfnOutput.GetFullFilePath(m_cQualifiedFileAndPathBuffer);
			else
			{
#endif
#ifndef _XBOX
			STDAUDIO_DEBUG("Read head exceeded length");
			return StdAudioProcess::Heartbeat(timeToWork);
		}
	}
	unsigned int nActualSamples;
	m_pbOutput->AcquireInputBuffer(nRequestedSamples, &m_pReadBuffer, nActualSamples);
	if (nActualSamples)
	{
		m_bIsReadPending.Set(true);
		m_pbOutput->unk5C.Set(true);
		m_nReadHead += nActualSamples;
		int sfErr = StdFile::AsyncRead(m_hFile, nActualSamples, m_pReadBuffer, StdAudioStreamReadCallback, 0, this);
		if (sfErr)
		{
#else




				STDAUDIO_DEBUG(*TString("Stream not found: %s", *m_sQualifiedFileAndPath));
				if (true)
					return SA_ERROR_CANNOT_ATTACH;
			}
		}
	}
#endif
	STD_PC_ONLY(STDAUDIO_DEBUG("Async read request rejected");)
#ifndef _XBOX
			Stop();
			m_pbOutput->ReleaseInputBuffer();
			m_pbOutput->Unlock();
			return SA_ERROR_PATCH_EMPTY;
		}
	}
	else
	{
		m_pbOutput->ReleaseInputBuffer();
	}
	m_pbOutput->Unlock();
	return StdAudioProcess::Heartbeat(timeToWork);
}
unsigned int StdAudio::StdAudioStream::GetDataLength() // FUNCTION: SHH 0x10c60940
{
	if (m_Length)
		return m_Length;
	return SA_ERROR_UNKNOWN_LENGTH;
}
void StdAudio::StdAudioStream::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10c60970
{
	StdAudioProcess::XML_Serialize(f);
	if (f.XML_IsReading())
	{
		TString fileName; fileName = *m_FileName;
#else
	if (IsError(Prebuffer())) return SA_ERROR_CANNOT_ATTACH;
	m_pbOutput = GetOutputPatch<StdAudioPatchByte>();
	if (IsError(m_pbOutput)) return SA_ERROR_CANNOT_ATTACH;
	if (m_pbOutput->GetSize() != 0x30000) { m_pbOutput->Resize(0x30000); m_pbOutput->SetInputAlignment(0x2000); }
	if (!m_hFile) { m_bIsOpening.Set(true); m_hFile = StdFile::AsyncOpen(ReadAccess, *m_sQualifiedFileAndPath, StdAudioStreamOpenCallback, 0, this); }
	m_pbOutput->Unlock();
	StdAudioLockAuto streamLock(s_lStreamCount);
	if (!m_bIsCounted) { if (++s_nStreams > 8) { --s_nStreams;
#endif
		STD_PC_ONLY(STDAUDIO_DEBUG("Serializing into temp name!");)
		STD_PC_ONLY(f.XML_Attr("FileName", fileName);)
		STD_PC_ONLY(m_FileName = fileName.GetBufPtr();) STD_XBOX_ONLY(STDAUDIO_DEBUG(*TString("Too many simultaneous streams; refusing request to play %s", *m_sQualifiedFileAndPath)); return SA_ERROR_CANNOT_ATTACH; } } m_bIsCounted = true; return StdAudioProcess::Attach(); })
#ifndef _XBOX
	}
	else
	{
		TString fileName;
		if (!m_FileName.IsEmpty()) { TFileName tfnFile(*m_FileName, LOWERCASE); fileName = tfnFile.GetFile(REMOVE_EXT); }
		f.XML_Attr("FileName", fileName);
	}
}
StdAudio::SA_ERROR StdAudio::StdAudioStream::Attach() // FUNCTION: SHH 0x10c60b10
{
	m_bIsDetaching.Set(false);
	StdAudioLockAuto readLock(m_lReadIssue);
	if (!m_pParentPlayer || (m_pParentPlayer && m_pParentPlayer->unk7C.Get()))
	{
#else
StdAudio::SA_ERROR StdAudio::StdAudioStream::Detach() // FUNCTION: SHH360 0x82bd9a00
{
	StdAudioLockAuto autoLock(m_lReadIssue); m_bIsDetaching.Set(true);
	{ StdAudioLockAuto autoLock(s_lStreamCount); if (m_bIsCounted) { s_nStreams--; m_bIsCounted = false; } }
	while (m_bIsReadPending.Get()) StdAudioRest::Rest();
#endif
#ifndef _XBOX
		STDAUDIO_DEBUG("Can't attach right now; parent player is being destroyed");
		return SA_ERROR_CANNOT_ATTACH;
	}
	if (m_pContext->GetPreCaching()) {
#else
	if (m_bIsReadPending.Get())
#endif
		STD_PC_ONLY(STDAUDIO_DEBUG(*TString("Attempted to attach stream %s during precache phase", *m_FileName));) STD_XBOX_ONLY(STDAUDIO_DEBUG("Pending read somehow set up during detach; memory stomp may occur");)
	STD_PC_ONLY(if (true) return SA_ERROR_CANNOT_ATTACH;)
	STD_PC_ONLY(return SA_ERROR_CANNOT_ATTACH; })
	STD_PC_ONLY(if (m_FileName == "") return SA_ERROR_CANNOT_ATTACH;)
	STD_PC_ONLY(if (CountOutputPlugs() != 1) return SA_ERROR_CANNOT_ATTACH;)
	STD_XBOX_ONLY(if (m_bIsReadPending.Get() && m_pbOutput && IsOK(m_pbOutput->m_Id) && m_pbOutput->IsReceivingInput()) {)
	STD_XBOX_ONLY(if (IsError(m_pbOutput->LockTurn())) {)
	STD_PC_ONLY(StdAudioPlug* ppOutput = GetOutputPlug();)
	STD_PC_ONLY(if (ppOutput->m_MajorType != SA_PATCH_AUDIO || ppOutput->m_MinorType.m_Intrinsic != SA_INTRINSIC_BYTE) { ppOutput->Unlock(); return SA_ERROR_CANNOT_ATTACH; })
	STD_XBOX_ONLY(STDAUDIO_DEBUG("Output of stream not lockable for detach"); })
	STD_PC_ONLY(ppOutput->Unlock();)
#ifdef _XBOX
		else
		{
			m_pbOutput->ReleaseInputBuffer();
			StdAudioPatchByte* ppbOutput = m_pbOutput;
			m_pbOutput = 0; ppbOutput->Unlock();
		}
	}
#endif
#ifndef _XBOX
	if (m_sQualifiedFileAndPath.IsEmpty())
	{
		strcpy(m_cQualifiedFileAndPathBuffer, *m_FileName);
		if (m_pContext->GetFileAccessMethod() == SA_USING_RESOURCE_MANAGER)
		{
			TFileName tfnInput(*m_sQualifiedFileAndPath, LOWERCASE);
			TFileName tfnOutput;
			if (IStandard->base.pIF->pRes->QueryPath(tfnInput.GetFile(REMOVE_EXT), RESOURCETYPE_OGG_VORBIS, tfnOutput))
				tfnOutput.GetFullFilePath(m_cQualifiedFileAndPathBuffer);
			else
			{
#else
	while (m_bIsOpening.Get()) StdAudioRest::Rest();
	if (m_hFile)
	{
		StdFile::AsyncClose(m_hFile, 0, 0, 0);
		m_hFile = 0;
	}
	Reset();
	if (m_bIsReadPending.Get()) {
#endif
	STD_PC_ONLY(STDAUDIO_DEBUG(*TString("Stream not found: %s", *m_sQualifiedFileAndPath));)
	STD_PC_ONLY(if (true))
		STD_PC_ONLY(return SA_ERROR_CANNOT_ATTACH;)
	STD_PC_ONLY(}) STD_XBOX_ONLY(STDAUDIO_DEBUG("Pending read set up somehow during detach; memory stomp may occur"); } m_bIsDetaching.Set(false); Lock(); m_bIsAttached = false; Unlock(); return SA_ERROR_OK; })
#ifndef _XBOX
		}
	}
	if (IsError(Prebuffer()))
		return SA_ERROR_CANNOT_ATTACH;
	m_pbOutput = GetOutputPatch<StdAudioPatchByte>();
	if (IsError(m_pbOutput))
		return SA_ERROR_CANNOT_ATTACH;
	if (m_pbOutput->GetSize() != 0x30000)
	{
		m_pbOutput->Resize(0x30000);
		m_pbOutput->SetInputAlignment(0x2000);
	}
	if (!m_hFile)
	{
		m_bIsOpening.Set(true);
		m_hFile = StdFile::AsyncOpen(ReadAccess, *m_sQualifiedFileAndPath, StdAudioStreamOpenCallback, 0, this);
	}
	m_pbOutput->Unlock();
	StdAudioLockAuto streamLock(s_lStreamCount);
	if (!m_bIsCounted)
	{
		if (++s_nStreams > 8)
		{
			--s_nStreams;

















			STDAUDIO_DEBUG(*TString("Too many simultaneous streams; refusing request to play %s", *m_sQualifiedFileAndPath));
			return SA_ERROR_CANNOT_ATTACH;
		}
	}
	m_bIsCounted = true;
	return StdAudioProcess::Attach();
}
#endif
// Compiler-generated in this object:
// FUNCTION: SHH 0x10c623f0 ??_EStdAudioStream@StdAudio@@UAEPAXI@Z // FUNCTION: SHH360 0x82bd9ee0
#ifndef _XBOX
StdAudio::SA_ERROR StdAudio::StdAudioStream::Detach() // FUNCTION: SHH 0x10c615c0
{
	StdAudioLockAuto autoLock(m_lReadIssue);
	m_bIsDetaching.Set(true);
	{
		StdAudioLockAuto autoLock(s_lStreamCount);
		if (m_bIsCounted)
		{
			s_nStreams--;
			m_bIsCounted = false;
		}
	}
	if (m_hFile)
	{
		StdFile::AsyncClose(m_hFile, 0, 0, 0);
		m_hFile = 0;
	}
	if (m_bIsReadPending.Get() && !m_pContext->IsDying())
	{
		m_pParentPlayer->unk7C.Set(true);





		STDAUDIO_DEBUG("Rejecting read request; can't detach right now");
		DumpToDebug();
		return SA_ERROR_CANNOT_DETACH;
	}
	if (m_bIsOpening.Get())
	{






		STDAUDIO_DEBUG("Closing while opening!");
		StdAudioRest::Rest();
	}
	if (m_bIsReadPending.Get())
	{
		STDAUDIO_DEBUG("Pending read somehow set up during detach; memory stomp may occur");
	}
	Reset();
	if (m_bIsReadPending.Get())
	{






		STDAUDIO_DEBUG("Pending read set up somehow during detach; memory stomp may occur");
	}
	m_bIsAttached = false;
	return SA_ERROR_OK;
}
#endif
StdAudio::SA_ERROR StdAudio::StdAudioStream::CreatePlugs() // FUNCTION: SHH 0x10c61850 // FUNCTION: SHH360 0x82bd9c90
{
	StdAudioGroup* pgOutputs = 0;
	StdAudioPlug* pplOutput = 0;
	unsigned int nOutputs = CountOutputPlugs();
	Mem_PushCategory("Stream plugs", MEMORYGROUP_AUDIO);
	if (!m_OutputPlugs)
	{
		pgOutputs = new StdAudioGroup;
		pgOutputs->Lock();
		InsertToPossessions(pgOutputs->m_Id);
		m_OutputPlugs = pgOutputs->m_Id;
	}
	if (!nOutputs)
	{
		pplOutput = new StdAudioPlug;
		pplOutput->Lock();
		pplOutput->SetName(SA_NAME_OUTPUT);
		InsertToPossessions(pplOutput->m_Id);
		pplOutput->m_Process = m_Id;
		pplOutput->m_bIsInput = false;
		pplOutput->m_MinorType.m_Format = SA_PATCH_RAW;
		pplOutput->m_MinorType.m_Intrinsic = SA_INTRINSIC_BYTE;
		pplOutput->m_MinorType.m_BitsPerSample = 8;
	}
	Mem_PopCategory("Stream plugs");
	if (pgOutputs && pplOutput)
	{
		pgOutputs->InsertLockless(pplOutput->m_Id);
		pgOutputs->Unlock();
		pplOutput->Unlock();
	}
	return StdAudioEmitter::CreatePlugs();
}
#ifdef _XBOX
namespace StdAudio
{
static void StdAudioStreamOpenCallback(StdFileCallbackResults& results, void* pData)
{
	StdAudioStream* pStream = static_cast<StdAudioStream*>(pData);
	if (!pStream->m_pContext || !pStream->m_Id || IsError(pStream->m_Id))
	{
		STDAUDIO_DEBUG("Invalid context callback on open -- audio engine may have been shut down");
		return;
	}
	if (results.ErrorCode)
	{
		STDAUDIO_DEBUG(*TString("Error in AsyncOpen: file name %s: does input stream file exist?", *pStream->m_sQualifiedFileAndPath));
		if (pStream->m_pParentPlayer)
			pStream->m_pParentPlayer->Stop();
		else
			pStream->Stop();
		pStream->m_bIsOpening.Set(false);
		return;
	}
	else
	{
		pStream->m_Length = StdFile::Length(*pStream->m_sQualifiedFileAndPath);
		if (pStream->m_Length <= 0)
		{
			STDAUDIO_DEBUG(*TString("Stream not found: %s", *pStream->m_sQualifiedFileAndPath));
			pStream->m_pbOutput->Unlock();
			if (pStream->m_pParentPlayer)
				pStream->m_pParentPlayer->Stop();
			else
				pStream->Stop();
		}
		pStream->m_bIsOpening.Set(false);
	}
}
static void StdAudioStreamReadCallback(StdFileCallbackResults& results, void* pData)
{
	StdAudioStream* pStream = static_cast<StdAudioStream*>(pData);
	if (!pStream->m_pContext || !pStream->m_Id || IsError(pStream->m_Id))
	{
		STDAUDIO_DEBUG("Invalid context callback on read -- engine may have been shut down");
		return;
	}
	if (results.ErrorCode)
	{
		STDAUDIO_DEBUG("Error in AsyncRead: does input stream file exist?");
		pStream->Stop();
		return;
	}
	StdAudioPatchByte* ppbOutput = pStream->m_pbOutput;
	if (ppbOutput)
	{
		if (IsError(ppbOutput->m_Id))
		{
			STDAUDIO_DEBUG("Async callback received after outgoing patch was destroyed!");
			return;
		}
		SA_ERROR eResult;
		while (IsError(eResult = ppbOutput->Lock()))
		{
			if (eResult == SA_ERROR_CANNOT_LOCK)
				StdAudioRest::Rest();
			else
				STDAUDIO_DEBUG("Could not lock downstream patch for release of buffer");
		}
		ppbOutput->ReleaseInputBuffer();
		ppbOutput->Unlock();
	}
	else
	{
		STDAUDIO_DEBUG("Input buffer vanished -- was stream detached?");
	}
	pStream->m_bIsReadPending.Set(false);
}
static void StdAudioStreamSeekCallback(StdFileCallbackResults& results, void* pData)
{
	StdAudioStream* pStream = static_cast<StdAudioStream*>(pData);
	if (results.ErrorCode)
	{
		STDAUDIO_DEBUG("Error in AsyncSeek: does input stream file exist?");
		pStream->Stop();
	}
	else
	{
		pStream->m_bIsReadPending.Set(false);
	}
}
}
#endif

// FUNCTION: SHH360 0x8319d7a8 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319d7e8 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319d828 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319d868 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319d8a8 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319d958 static ??__Es_lStreamCount@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e16d8 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e16e8 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e16f8 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1708 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1718 static ??__Fs_lStreamCount@StdAudio@@YAXXZ
