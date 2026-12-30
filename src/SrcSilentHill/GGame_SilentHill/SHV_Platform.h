#ifndef SHV_PLATFORM_H
#define SHV_PLATFORM_H

// Reconstructed platform guards for statements on adjacent source lines.
// Each build keeps its own call site for diagnostics that use __LINE__.
#ifdef _XBOX
#define SHV_XBOX_ONLY(statement) statement
#define SHV_PC_ONLY(statement)
#else
#define SHV_XBOX_ONLY(statement)
#define SHV_PC_ONLY(statement) statement
#endif

#endif
