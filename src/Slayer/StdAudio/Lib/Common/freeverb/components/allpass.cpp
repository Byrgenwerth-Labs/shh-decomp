#include "allpass.hpp"












StdAudio::allpass::allpass() // FUNCTION: SHH 0x10c75a00 // FUNCTION: SHH360 0x82be7b70
{
	bufidx = 0;
}

void StdAudio::allpass::setbuffer(float* buf, int size) // FUNCTION: SHH 0x10c75a20 // FUNCTION: SHH360 0x82be7b80
{
	buffer = buf;
	bufsize = size;
}

void StdAudio::allpass::mute() // FUNCTION: SHH 0x10c75a40 // FUNCTION: SHH360 0x82be7b90
{
	for (int i = 0; i < bufsize; i++)
		buffer[i] = 0.0f;
}

void StdAudio::allpass::setfeedback(float val) // FUNCTION: SHH 0x10c75a90 // FUNCTION: SHH360 0x82be7bd0
{
	feedback = val;
}

float StdAudio::allpass::getfeedback() // FUNCTION: SHH 0x10c75ab0 // FUNCTION: SHH360 0x82be7bd8
{
	return feedback;
}
