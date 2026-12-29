#include "ScriptTimer.h"

// GLOBAL: SHH 0x11eb36cc
float ScriptTimer::elapsed;







ScriptTimer ScriptTimer::operator++(int __formal) // FUNCTION: SHH 0x111ac2f0 // FUNCTION: SHH360 0x828002f0
{
	return *this = ScriptTimer(time + elapsed);

}

ScriptTimer ScriptTimer::operator--(int __formal) // FUNCTION: SHH 0x111ac360 // FUNCTION: SHH360 0x82800340
{
	return *this = ScriptTimer(time - elapsed);

}




ScriptTimer ScriptTimer::operator=(int i) // FUNCTION: SHH 0x111ac3d0 // FUNCTION: SHH360 0x82800390
{
	ScriptTimer t(i);
	return *this = t;
}

ScriptTimer ScriptTimer::operator=(float f) // FUNCTION: SHH 0x111ac410 // FUNCTION: SHH360 0x828003e8
{
	return *this = ScriptTimer(f);

}

ScriptTimer ScriptTimer::operator=(ScriptTimer t) // FUNCTION: SHH 0x111ac460 // FUNCTION: SHH360 0x827ff5b8
{
	ScriptTimer timer(t.time);
	ticks = timer.ticks;
	time = timer.time;
	return *this;
}




ScriptTimer ScriptTimer::operator+(int i) // FUNCTION: SHH 0x111ac4c0 // FUNCTION: SHH360 0x827ff600
{
	ScriptTimer result(time + TTickTime::TicksToTime(i));
	return result;
}

ScriptTimer ScriptTimer::operator+(float f) // FUNCTION: SHH 0x111ac540 // FUNCTION: SHH360 0x827ff650
{
	ScriptTimer result(time + f);
	return result;
}

ScriptTimer ScriptTimer::operator+(ScriptTimer t) // FUNCTION: SHH 0x111ac5a0 // FUNCTION: SHH360 0x827ff688
{
	ScriptTimer result(time + t.time);
	return result;
}




ScriptTimer ScriptTimer::operator+=(int i) // FUNCTION: SHH 0x111ac600 // FUNCTION: SHH360 0x827ff6c8
{
	ScriptTimer result(time + TTickTime::TicksToTime(i));
	return *this = result;
}

ScriptTimer ScriptTimer::operator+=(float f) // FUNCTION: SHH 0x111ac690 // FUNCTION: SHH360 0x827ff728
{
	ScriptTimer result(time + f);
	return *this = result;
}

ScriptTimer ScriptTimer::operator+=(ScriptTimer t) // FUNCTION: SHH 0x111ac700 // FUNCTION: SHH360 0x827ff770
{
	ScriptTimer result(time + t.time);
	return *this = result;
}




ScriptTimer ScriptTimer::operator-(int i) // FUNCTION: SHH 0x111ac770 // FUNCTION: SHH360 0x827ff7c0
{
	ScriptTimer result(time - TTickTime::TicksToTime(i));
	return result;
}

ScriptTimer ScriptTimer::operator-(float f) // FUNCTION: SHH 0x111ac7f0 // FUNCTION: SHH360 0x827ff810
{
	ScriptTimer result(time - f);
	return result;
}

ScriptTimer ScriptTimer::operator-(ScriptTimer t) // FUNCTION: SHH 0x111ac850 // FUNCTION: SHH360 0x827ff848
{
	ScriptTimer result(time - t.time);
	return result;
}




ScriptTimer ScriptTimer::operator-=(int i) // FUNCTION: SHH 0x111ac8b0 // FUNCTION: SHH360 0x827ff888
{
	ScriptTimer result(time - TTickTime::TicksToTime(i));
	return *this = result;
}

ScriptTimer ScriptTimer::operator-=(float f) // FUNCTION: SHH 0x111ac940 // FUNCTION: SHH360 0x827ff8e8
{
	ScriptTimer result(time - f);
	return *this = result;
}

ScriptTimer ScriptTimer::operator-=(ScriptTimer t) // FUNCTION: SHH 0x111ac9b0 // FUNCTION: SHH360 0x827ff930
{
	ScriptTimer result(time - t.time);
	return *this = result;
}




ScriptTimer ScriptTimer::operator*(int i) // FUNCTION: SHH 0x111aca20 // FUNCTION: SHH360 0x827ff980
{
	ScriptTimer result(ticks * i);
	return result;
}

ScriptTimer ScriptTimer::operator*(float f) // FUNCTION: SHH 0x111aca60 // FUNCTION: SHH360 0x827ff9d0
{
	ScriptTimer result(time * f);
	return result;
}

ScriptTimer ScriptTimer::operator*(ScriptTimer t) // FUNCTION: SHH 0x111acac0 // FUNCTION: SHH360 0x827ffa08
{
	ScriptTimer result(ticks * t.ticks);
	return result;
}




ScriptTimer ScriptTimer::operator*=(int i) // FUNCTION: SHH 0x111acb00 // FUNCTION: SHH360 0x827ffa60
{
	ScriptTimer result(ticks * i);
	return *this = result;
}

ScriptTimer ScriptTimer::operator*=(float f) // FUNCTION: SHH 0x111acb40 // FUNCTION: SHH360 0x827ffac0
{
	ScriptTimer result(time * f);
	return *this = result;
}

ScriptTimer ScriptTimer::operator*=(ScriptTimer t) // FUNCTION: SHH 0x111acbb0 // FUNCTION: SHH360 0x827ffb08
{
	ScriptTimer result(ticks * t.ticks);
	return *this = result;
}




ScriptTimer ScriptTimer::operator/(int i) // FUNCTION: SHH 0x111acbf0 // FUNCTION: SHH360 0x827ffb70
{
	ScriptTimer result(ticks / i);
	return result;
}

ScriptTimer ScriptTimer::operator/(float f) // FUNCTION: SHH 0x111acc30 // FUNCTION: SHH360 0x827ffbd8
{
	ScriptTimer result(time / f);
	return result;
}

ScriptTimer ScriptTimer::operator/(ScriptTimer t) // FUNCTION: SHH 0x111acc90 // FUNCTION: SHH360 0x827ffc10
{
	ScriptTimer result(ticks / t.ticks);
	return result;
}




ScriptTimer ScriptTimer::operator/=(int i) // FUNCTION: SHH 0x111accd0 // FUNCTION: SHH360 0x827ffc80
{
	ScriptTimer result(ticks / i);
	return *this = result;
}

ScriptTimer ScriptTimer::operator/=(float f) // FUNCTION: SHH 0x111acd10 // FUNCTION: SHH360 0x827ffcf8
{
	ScriptTimer result(time / f);
	return *this = result;
}

ScriptTimer ScriptTimer::operator/=(ScriptTimer t) // FUNCTION: SHH 0x111acd80 // FUNCTION: SHH360 0x827ffd40
{
	ScriptTimer result(ticks / t.ticks);
	return *this = result;
}




bool ScriptTimer::operator!() // FUNCTION: SHH 0x111acdc0 // FUNCTION: SHH360 0x827ffdc0
{
	return !ticks;
}

bool ScriptTimer::operator!=(int i) // FUNCTION: SHH 0x111acde0 // FUNCTION: SHH360 0x827ffdd0
{
	ScriptTimer t(i);
	return ticks != t.ticks;
}

bool ScriptTimer::operator!=(float f) // FUNCTION: SHH 0x111ace10 // FUNCTION: SHH360 0x827ffe30
{
	return time != ScriptTimer(f).time;

}

bool ScriptTimer::operator!=(ScriptTimer t) // FUNCTION: SHH 0x111ace70 // FUNCTION: SHH360 0x827ffe50
{
	return ticks != ScriptTimer(t.time).ticks;

}




bool ScriptTimer::operator>(int i) // FUNCTION: SHH 0x111acec0 // FUNCTION: SHH360 0x827ffea0
{
	ScriptTimer t(i);
	return ticks > t.ticks;
}

bool ScriptTimer::operator>(float f) // FUNCTION: SHH 0x111acef0 // FUNCTION: SHH360 0x827fff08
{
	return time > ScriptTimer(f).time;

}

bool ScriptTimer::operator>(ScriptTimer t) // FUNCTION: SHH 0x111acf50 // FUNCTION: SHH360 0x827fff28
{
	return ticks > ScriptTimer(t.time).ticks;

}




bool ScriptTimer::operator<(int i) // FUNCTION: SHH 0x111acfa0 // FUNCTION: SHH360 0x827fff80
{
	ScriptTimer t(i);
	return ticks < t.ticks;
}

bool ScriptTimer::operator<(float f) // FUNCTION: SHH 0x111acfd0 // FUNCTION: SHH360 0x827fffe8
{
	return time < ScriptTimer(f).time;

}

bool ScriptTimer::operator<(ScriptTimer t) // FUNCTION: SHH 0x111ad030 // FUNCTION: SHH360 0x82800008
{
	return ticks < ScriptTimer(t.time).ticks;

}




bool ScriptTimer::operator>=(int i) // FUNCTION: SHH 0x111ad080 // FUNCTION: SHH360 0x82800060
{
	ScriptTimer t(i);
	return ticks >= t.ticks;
}

bool ScriptTimer::operator>=(float f) // FUNCTION: SHH 0x111ad0b0 // FUNCTION: SHH360 0x828000c8
{
	return time >= ScriptTimer(f).time;

}

bool ScriptTimer::operator>=(ScriptTimer t) // FUNCTION: SHH 0x111ad110 // FUNCTION: SHH360 0x828000e8
{
	return ticks >= ScriptTimer(t.time).ticks;

}




bool ScriptTimer::operator<=(int i) // FUNCTION: SHH 0x111ad160 // FUNCTION: SHH360 0x82800140
{
	ScriptTimer t(i);
	return ticks <= t.ticks;
}

bool ScriptTimer::operator<=(float f) // FUNCTION: SHH 0x111ad190 // FUNCTION: SHH360 0x828001a8
{
	return time <= ScriptTimer(f).time;

}

bool ScriptTimer::operator<=(ScriptTimer t) // FUNCTION: SHH 0x111ad1f0 // FUNCTION: SHH360 0x828001c8
{
	return ticks <= ScriptTimer(t.time).ticks;

}




bool ScriptTimer::operator==(int i) // FUNCTION: SHH 0x111ad240 // FUNCTION: SHH360 0x82800220
{
	ScriptTimer t(i);
	return ticks == t.ticks;
}

bool ScriptTimer::operator==(float f) // FUNCTION: SHH 0x111ad270 // FUNCTION: SHH360 0x82800280
{
	return time == ScriptTimer(f).time;

}

bool ScriptTimer::operator==(ScriptTimer t) // FUNCTION: SHH 0x111ad2d0 // FUNCTION: SHH360 0x828002a0
{
	return ticks == ScriptTimer(t.time).ticks;

}

// Inline and compiler-generated functions emitted in this object.
// FUNCTION: SHH360 0x827ff528 ??0ScriptTimer@@QAA@H@Z
// FUNCTION: SHH360 0x827ff588 ??0ScriptTimer@@QAA@M@Z
