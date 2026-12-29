SA_ERROR StdAudioPlayer::DestroyDependents() // FUNCTION: SHH 0x10c4f6a0
{
	return StdAudioGroup::DeleteDependents();
}



SA_ERROR StdAudioPlayer::DeleteDependents() // FUNCTION: SHH 0x10c4f6c0
{
	StdAudioStream* pStream = static_cast<StdAudioStream*>(m_pSource);
	if (m_pSource && m_pSource->m_Type == SA_ITEM_STREAM)
	{
		pStream->m_bIsDetaching.Set(true);
		{
			StdAudioLockAuto autoLock(pStream->m_Lock);
			if (pStream->m_bIsOpening.Get() || pStream->m_bIsReadPending.Get())
			{
				StdAudioDecoder* pDecoder;
				{
					StdAudioLockAuto readLock(pStream->m_lReadIssue);
					unk7C.Set(true); // The I/O thread completes the deferred destruction.














					STDAUDIO_DEBUG("Scheduling destroy from I/O thread:");
					DumpToDebug();
					pDecoder = m_pDecoder;
					if (pDecoder)
					{
						SA_ERROR eResult = pDecoder->LockTurn();
						if (IsError(eResult))
						{



							STDAUDIO_DEBUG("Decoder not lockable during scheduled destroy");
							return SA_INFORMATION_ALREADY_INITIALIZED;
						}
						pDecoder->Stop();
						pDecoder->Detach();
						pDecoder->Unlock();
					}
				}
				pStream->Stop();
				pStream->Detach();
				return SA_INFORMATION_ALREADY_INITIALIZED;
			}
		}
		Detach();
		return DestroyDependents();
	}
	Detach();
	return DestroyDependents();
}
