#ifndef STDPHONEME_H
#define STDPHONEME_H

struct TPhonemeWord
{
	unsigned short startTime;
	unsigned short finishTime;
	float GetStartTime();
	float GetFinishTime();
};

struct TPhoneme
{
	unsigned short time;
	unsigned char m_viseme;
	unsigned char m_energy;
	float GetTime();
};

// On-disk header, followed by the word and phoneme arrays.
struct TPhonemeHeader
{
	unsigned short m_version;
	unsigned short m_flags;
};

struct TPhonemeData
{
	void SwapEndian();
	unsigned short GetVersion();
	unsigned int GetFlags();
	void* GetDataStart();
	TPhonemeWord* GetWord(unsigned short index);
	TPhoneme* GetPhoneme(unsigned short index);

	unsigned short GetWordCount()
	{
		return *static_cast<unsigned short*>(GetDataStart());
	}

	unsigned short GetSizeOfWordData()
	{
		return static_cast<unsigned short>(sizeof(unsigned short) + GetWordCount() * sizeof(TPhonemeWord));
	}

	unsigned short GetPhonemeCount()
	{
		return *reinterpret_cast<unsigned short*>(static_cast<unsigned char*>(GetDataStart()) + GetSizeOfWordData());
	}

};

inline float TPhonemeWord::GetStartTime()
{
#ifdef _XBOX
	return static_cast<float>(startTime) / 1000.0f;
#else
	return static_cast<float>(static_cast<float>(startTime) / 1000.0);
#endif
}

inline float TPhonemeWord::GetFinishTime()
{
#ifdef _XBOX
	return static_cast<float>(finishTime) / 1000.0f;
#else
	return static_cast<float>(static_cast<float>(finishTime) / 1000.0);
#endif
}

inline float TPhoneme::GetTime()
{
#ifdef _XBOX
	return static_cast<float>(time) / 1000.0f;
#else
	return static_cast<float>(static_cast<float>(time) / 1000.0);
#endif
}

#endif
