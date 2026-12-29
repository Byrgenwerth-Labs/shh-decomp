#ifndef RNDACCESS_H
#define RNDACCESS_H

// The XDK expands these renderer helpers even in large callers. Macro name inferred.
// Renderer constants use single precision on Xbox 360. Type name inferred.
#ifdef _XBOX
#define RND_FORCEINLINE __forceinline
typedef float TRndScalar;
#else
#define RND_FORCEINLINE inline
typedef double TRndScalar;
#endif

// The renderer keeps separate game and render thread buffers on Xbox 360.
#ifdef _XBOX
enum { RND_THREAD_BUFFER_COUNT = 2, RndOutBufferIndex = 1 };
#else
enum { RND_THREAD_BUFFER_COUNT = 1, RndOutBufferIndex = 0 };
#endif

// The access of the renderer classes' protected and private sections (TRndRenderable, TRndVisualHint and its
// hint types). Retail mangles those members public in the renderer's own objects (RndFont, FXMeshInstance) and
// with their declared access in the game's objects (GameExec, WpnComHighlight); the X360 PDB keeps both forms
// of each class. A unit outside the renderer compiles with `// flags: /D RND_EXTERNAL`.
#ifdef RND_EXTERNAL
#define RND_PROTECTED protected
#define RND_PRIVATE private
#else
#define RND_PROTECTED public
#define RND_PRIVATE public
#endif

// The X360 linker kept the game-side hint vtables from GameExec, IMovieTrigger and
// the other hint users. The queue, debug, light and weather tables instead inherit
// the public Duplicate from RndFont. RND_HINT_INTERNAL selects the renderer view
// in the objects supplying those tables and the public virtual functions.
// Texture and UV overrides have their own public copies in RndFont and
// FXMeshInstance. Other units use the protected overrides from the game.
#if defined(_XBOX) && !defined(RND_HINT_INTERNAL)
#define RND_HINT_PROTECTED protected
#else
#define RND_HINT_PROTECTED RND_PROTECTED
#endif
#if defined(_XBOX) && !defined(RND_HINT_OVERRIDE_INTERNAL)
#define RND_HINT_OVERRIDE_PROTECTED protected
#else
#define RND_HINT_OVERRIDE_PROTECTED RND_PROTECTED
#endif

#endif
