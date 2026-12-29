#ifndef GCOREREAL_H
#define GCOREREAL_H

// Reconstructed spelling for real literals that differ between platforms.
// The Xbox build uses single precision here, the PC build double precision.
#ifdef _XBOX
#define GCORE_REAL(value) (value##f)
#else
#define GCORE_REAL(value) (value)
#endif

#endif
