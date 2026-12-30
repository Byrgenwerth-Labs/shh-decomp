#ifndef STD_PLATFORM_GUARD_H
#define STD_PLATFORM_GUARD_H

// Reconstructed guards for diagnostics on adjacent source lines.
// Keep each build's __LINE__ at the original call site.
#ifdef _XBOX
#define STD_XBOX_ONLY(statement) statement
#define STD_PC_ONLY(statement)
#else
#define STD_XBOX_ONLY(statement)
#define STD_PC_ONLY(statement) statement
#endif

#endif
