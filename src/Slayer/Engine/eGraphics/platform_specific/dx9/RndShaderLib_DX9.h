#ifndef RNDSHADERLIB_DX9_H
#define RNDSHADERLIB_DX9_H

struct TRndVShader;
struct TRndPShader;

#ifdef _XBOX
struct D3DVertexShader;
#else
struct IDirect3DVertexShader9;
#endif
struct TRndVtxFormat;
struct TRndVShader
{
	const char* m_pFilename;
	const char* m_pFunctionName;
	unsigned short m_numRefs;
#ifdef _XBOX
	D3DVertexShader* m_pDX9Handle;
#else
	IDirect3DVertexShader9* m_pDX9Handle;
#endif
	TRndVtxFormat* m_pVtxFormat;
};

#ifdef _XBOX
struct D3DPixelShader;
#else
struct IDirect3DPixelShader9;
#endif
struct TRndPShader
{
	const char* m_pFilename;
	const char* m_pFunctionName;
	unsigned short m_numRefs;
#ifdef _XBOX
	D3DPixelShader* m_pDX9Handle;
#else
	IDirect3DPixelShader9* m_pDX9Handle;
#endif
	void SetRegisterCount(unsigned char registerCount);
};

struct TRndShaderLib
{
private:
	static unsigned short m_maxDynamicVShaderIdx;
	static unsigned short m_maxDynamicPShaderIdx;
	static TRndVShader m_pVShaders[1024];
	static TRndPShader m_pPShaders[8192];
	static void LoadPixelShaderIntoSlot(int slot, const char* pFilename, const char* pFunctionName);
	static void LoadVertexShaderIntoSlot(int slot, const char* pFilename, const char* pFunctionName);
	TRndShaderLib();
	~TRndShaderLib();
public:
	static void Init();
	static void Shutdown();
	static void Reload();
	static void CleanupUnusedVShaders();
	static void CleanupUnusedPShaders();
	static TRndVShader* GetVShaderByName(const char* pFilename, const char* pFunctionName);
	static void ReleaseVShader(TRndVShader* pVShader);
	static TRndPShader* GetPShaderByName(const char* pFilename, const char* pFunctionName);
	static void ReleasePShader(TRndPShader* pPShader);
};

#endif
