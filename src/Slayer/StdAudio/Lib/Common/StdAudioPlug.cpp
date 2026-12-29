#include "../../StdAudioPlug.h"
#include "../../StdAudioContext.h"
#include "../../StdAudioProcess.h"
#include "../../StdAudioFilter.h"














int StdAudio::StdAudioPlug::MoveToContext(StdAudio::StdAudioContext& context, THashMulti<int>& idHash) // FUNCTION: SHH 0x10c50710 // FUNCTION: SHH360 0x82bced50
{




	StdAudioContext* pNewContext = &context;
	StdAudioContext* pOldContext = m_pContext;
	if (pOldContext != pNewContext)
	{

		StdAudioItem::MoveToContext(context, idHash);


		pNewContext->MapUniqueId(m_Process, idHash);
		pNewContext->MapUniqueId(m_Patch, idHash);
	}
	return m_Id;
}

StdAudio::SA_ERROR StdAudio::StdAudioPlug::CanConnectTo(const StdAudio::StdAudioPlug* otherPlug) const // FUNCTION: SHH 0x10c50780 // FUNCTION: SHH360 0x82bceda8
{

	if (otherPlug->m_bIsInput == m_bIsInput)
		return SA_ERROR_CANNOT_ATTACH;

	if (m_MajorType != otherPlug->m_MajorType)
		return SA_ERROR_CANNOT_ATTACH;

	if (m_MinorType != otherPlug->m_MinorType)
	{
		StdAudioProcess* pDownstreamProcess;
		int idProcess = otherPlug->m_Process;
		if (m_bIsInput)
			idProcess = m_Process;
		pDownstreamProcess = m_pContext->LockTurn<StdAudioProcess>(idProcess);
		if (!IsError(pDownstreamProcess))
		{
			pDownstreamProcess->Unlock();





			const SA_ITEM_TYPE itProcess = pDownstreamProcess->m_Type;
			if (itProcess == SA_ITEM_SPEAKER)
				return SA_ERROR_CANNOT_ATTACH;
		}
	}
	return SA_ERROR_OK;
}

StdAudio::SA_ERROR StdAudio::StdAudioPlug::ConnectTo(StdAudio::StdAudioPlug* otherPlug) // FUNCTION: SHH 0x10c50860 // FUNCTION: SHH360 0x82bcee88
{
	SA_ERROR result = CanConnectTo(otherPlug);
	if (result == SA_ERROR_OK)
	{

		StdAudioPlug* popOutput;
		StdAudioPlug* pipInput;
		if (m_bIsInput)
		{
			pipInput = this;
			popOutput = otherPlug;
		}
		else
		{
			pipInput = otherPlug;
			popOutput = this;
		}




		if (pipInput->m_MinorType != popOutput->m_MinorType)
		{
			StdAudioProcess* pDownstreamProcess = m_pContext->LockTurn<StdAudioProcess>(pipInput->m_Process);
			if (!IsError(pDownstreamProcess))
			{
				pDownstreamProcess->Unlock();




				const SA_ITEM_TYPE itProcess = pDownstreamProcess->m_Type;
				if (itProcess != SA_ITEM_SPEAKER)
				{
					pDownstreamProcess->ChangeImpedance(&popOutput->m_MajorType, &popOutput->m_MinorType);
				}
				else
					return SA_ERROR_CANNOT_ATTACH;
			}

			else
			{
				STDAUDIO_DEBUG("Could not lock downstream process for impedance change");
			}
		}


		popOutput->m_Patch = pipInput->m_Patch;
	}

	return result;
}

// FUNCTION: SHH360 0x8319c008 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319c048 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319c088 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319c0c8 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319c108 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1358 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1368 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1378 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1388 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
