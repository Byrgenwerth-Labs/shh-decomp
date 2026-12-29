// StdPlacementNew.h -- construct an object in storage the caller owns.
#ifndef STDPLACEMENTNEW_H
#define STDPLACEMENTNEW_H

#include <new>


























































template <class T>
inline T* placement_new(void* where) { return new (where) T(); }

template <class T, class A1>
inline T* placement_new(void* where, const A1& a1) { return new (where) T(a1); } // FUNCTION: SHH 0x10097490 // FUNCTION: SHH 0x1009db80 // FUNCTION: SHH360 0x827cac68 // FUNCTION: SHH360 0x82239bc0

#endif
