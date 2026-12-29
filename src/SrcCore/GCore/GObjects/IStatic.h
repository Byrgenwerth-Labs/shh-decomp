#ifndef ISTATIC_H
#define ISTATIC_H

#include "IMesh.h"

struct TVector;
struct TRGB;











struct IStatic : public IMesh /* +0x0 */ {
	INSTANCE_DECLARE(IStatic, IMesh, true) // FUNCTION: SHH 0x1042c2c0 // FUNCTION: SHH 0x1042c2f0 // FUNCTION: SHH 0x1042c390 // FUNCTION: SHH 0x1042c3c0 // FUNCTION: SHH 0x1042c3e0 // FUNCTION: SHH360 0x824969e0 // FUNCTION: SHH360 0x82496a18 // FUNCTION: SHH360 0x82496aa8 // FUNCTION: SHH360 0x824966a0 // FUNCTION: SHH360 0x824966b0
	IStatic(); // istatic.cpp:21
	virtual ~IStatic(); // override, istatic.cpp:36
	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, unsigned int mode, TVector& worldOrigin); // override, istatic.cpp:41
	virtual bool Init(); // override, istatic.cpp:58
	virtual void Prop_Serialize(); // override, istatic.cpp:77



	virtual TRGB QueryWireColor() const { return TRGB(1.0f, 1.0f, 1.0f); } // FUNCTION: SHH 0x1042c3f0 // FUNCTION: SHH360 0x824966b8

	virtual bool AcceptDefaultGIN() const { return false; } // FUNCTION: SHH 0x1042c440 // FUNCTION: SHH360 0x824966d0
	virtual bool SlayEd_CanBeStreamed() { return true; } // FUNCTION: SHH 0x1042c450 // FUNCTION: SHH360 0x824966d8
}; // sizeof 0x390 (X360: 0x380)

#endif
