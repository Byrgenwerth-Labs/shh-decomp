#include "comb.hpp"












StdAudio::comb::comb() // FUNCTION: SHH 0x10c75af0 // FUNCTION: SHH360 0x82be7be0
{
	filterstore = 0.0f;
	bufidx = 0;
}

void StdAudio::comb::setbuffer(float* buf, int size) // FUNCTION: SHH 0x10c75b20 // FUNCTION: SHH360 0x82be7bf8
{
	buffer = buf;
	bufsize = size;
}

void StdAudio::comb::mute() // FUNCTION: SHH 0x10c75b40 // FUNCTION: SHH360 0x82be7c08
{
	for (int i = 0; i < bufsize; i++)
		buffer[i] = 0.0f;
}

void StdAudio::comb::setdamp(float val) // FUNCTION: SHH 0x10c75b90 // FUNCTION: SHH360 0x82be7c48
{
	damp1 = val;
#ifdef _XBOX
	damp2 = 1.0f - val;
#else
	damp2 = 1.0 - val;
#endif
}

float StdAudio::comb::getdamp() // FUNCTION: SHH 0x10c75bd0 // FUNCTION: SHH360 0x82be7c60
{
	return damp1;
}

void StdAudio::comb::setfeedback(float val) // FUNCTION: SHH 0x10c75bf0 // FUNCTION: SHH360 0x82be7c68
{
	feedback = val;
}

float StdAudio::comb::getfeedback() // FUNCTION: SHH 0x10c75c10 // FUNCTION: SHH360 0x82be7c70
{
	return feedback;
}
