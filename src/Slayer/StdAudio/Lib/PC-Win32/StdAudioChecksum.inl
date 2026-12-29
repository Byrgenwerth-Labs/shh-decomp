unsigned long StdAudio::StdAudioAdlerChecksum(const char* pData, unsigned int length) // FUNCTION: SHH 0x10c41600
{
	unsigned long a = 1;
	unsigned long b = 0;
	while (length > 0)
	{
		unsigned int n = length > ADLER_BLOCK_LENGTH ? ADLER_BLOCK_LENGTH : length;
		length -= n;
		do
		{
			a += *pData++;
			b += a;
		} while (--n);
		a %= ADLER_MODULUS;
		b %= ADLER_MODULUS;
	}
	return (b << 16) | a;
}

unsigned int StdAudioItem::CalculateChecksum() // FUNCTION: SHH 0x10c416a0
{
	// The original starts the checksum after its own field and uses the recorded item size.
	return StdAudioAdlerChecksum(reinterpret_cast<const char*>(&m_Lock), m_Size);
}

SA_ERROR StdAudioItem::UpdateChecksum() // FUNCTION: SHH 0x10c416d0
{
	m_Checksum = CalculateChecksum();
	return SA_ERROR_OK;
}

SA_ERROR StdAudioItem::VerifyChecksum() // FUNCTION: SHH 0x10c416f0
{
	if (CalculateChecksum() != m_Checksum)
		return SA_ERROR_CHECKSUM_FAILED;
	return SA_ERROR_OK;
}
