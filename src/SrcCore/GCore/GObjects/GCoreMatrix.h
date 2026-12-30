#ifndef GCOREMATRIX_H
#define GCOREMATRIX_H

#include "StdMathMatrix.h"

// Both builds leave the matrix for the caller to fill. The prototype uses
// the boolean constructor even when no identity matrix is requested.
#ifdef _XBOX
#define GCORE_UNINITIALIZED_MATRIX(name) TMatrix4 name(false)
#else
#define GCORE_UNINITIALIZED_MATRIX(name) TMatrix4 name
#endif

#endif
