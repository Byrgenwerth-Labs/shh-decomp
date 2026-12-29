#ifndef STDAUDIOENDIAN_H
#define STDAUDIOENDIAN_H

namespace StdAudio
{
































































template <class T>
void LittleEndianToLocal(T& thingToConvert)
{
#ifdef _XBOX
	char* pbSwap1;
	char* pbSwap2;
	if (sizeof(T) == 1)
		return;

	char bTemp;
	for (unsigned int i = 0; i < sizeof(T) / 2; ++i)
	{
		pbSwap1 = reinterpret_cast<char*>(&thingToConvert) + i;
		pbSwap2 = reinterpret_cast<char*>(&thingToConvert) + (sizeof(T) - (i + 1));
		bTemp = *pbSwap1;
		*pbSwap1 = *pbSwap2;
		*pbSwap2 = bTemp;
	}
#endif
}
}

#endif
