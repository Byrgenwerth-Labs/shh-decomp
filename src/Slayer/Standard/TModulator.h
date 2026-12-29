#ifndef TMODULATOR_H
#define TMODULATOR_H

#include "StdString.h"
struct TArchive;

enum ModFunction
{
	MF_PASSTHRU = 0,
	MF_ZERO = 1,
	MF_ONE = 2,
	MF_LINEAR = 3,
	MF_SIN = 4,
	MF_SINSQ = 5,
	MF_SQUARED = 6,
	MF_CUBED = 7,
	MF_ROOTSQ = 8,
	MF_ROOTCUBE = 9,
	MF_ONE_MINUS_INPUT = 10,
	MF_RANDOM = 11,
	MF_TRIANGLE = 12,
	MF_PROGRAM1 = 13,
	MF_PROGRAM2 = 14,
	MF_PROGRAM3 = 15,
	MF_PROGRAM4 = 16,
	MF_COLLISION = 17,
	MF_LAST = 18
};

struct TModulator
{

	TModulator();

	virtual ~TModulator();
	virtual float GetValue(float) = 0;
	virtual void GetValueList(int count, float* list) {} // FUNCTION: SHH 0x100f69a0 // FUNCTION: SHH360 0x82c3c620
	virtual void SetFunction(ModFunction newFunc) {} // FUNCTION: SHH 0x100f69b0 // FUNCTION: SHH360 0x827da688
	virtual ModFunction GetFunction() { return MF_ZERO; } // FUNCTION: SHH 0x100f69c0 // FUNCTION: SHH360 0x827da690
	virtual void SetProgramValue(float) = 0;
	virtual void GenerateTable() {} // FUNCTION: SHH 0x100f69d0 // FUNCTION: SHH360 0x827db080
	virtual void AppendKnot(int nKnot, float x, float y) {} // FUNCTION: SHH 0x100f69e0 // FUNCTION: SHH360 0x827db088
	virtual void ClearKnots() {} // FUNCTION: SHH 0x100f69f0 // FUNCTION: SHH360 0x827db090
	virtual bool SetName(const char* pszName) { return false; } // FUNCTION: SHH 0x100f6a00 // FUNCTION: SHH360 0x82c3c628
	virtual bool SetName(TString) { return false; } // FUNCTION: SHH 0x100f6a10 // FUNCTION: SHH360 0x82c3c630
	virtual const char* GetName() = 0;
	virtual bool IsName(const char* isname) { return false; } // FUNCTION: SHH 0x100f6a30 // FUNCTION: SHH360 0x82c3c658
	virtual int GetType() { return 0; } // FUNCTION: SHH 0x100f6a40 // FUNCTION: SHH360 0x82c3c660
	virtual bool Serialize(TArchive&) = 0;



};

TArchive& operator<<(TArchive& aArchive, TModulator*& pMod);

inline float FindValuesWeight(float value, float min, float max) // FUNCTION: SHH 0x100f6df0 // STUB: SHH360 0x827da5d0
{
	return (value - min) / (max - min);
}

#endif
