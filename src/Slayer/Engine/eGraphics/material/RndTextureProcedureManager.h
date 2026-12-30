#ifndef RNDTEXTUREPROCEDUREMANAGER_H
#define RNDTEXTUREPROCEDUREMANAGER_H

#include "StdAssert.h"
#include "StdDynArray.h"
#include "StdIDString.hpp"
#include "StdPlatformGuard.h"
struct TRndRenderable;
struct TRndTextureProcedureList;
class TRndTextureProcedure;
struct TRndMaterial;
struct TRndModel;

class TRndTextureProcedureManager
{
public:
	static void Initialize();
	static void Deinitialize();
	static TRndTextureProcedureList* AddNewTextureProcedureList(TRndRenderable* renderable);
	static void AttachSharedTextureProcedureList(TRndTextureProcedureList* list, TRndRenderable* renderable);
	static void RemoveTextureProcedureList(TRndRenderable* renderable, TRndTextureProcedureList* list);
	static TRndTextureProcedureList* GetTextureProcedureList(const TRndRenderable* renderable, TRndTextureProcedureList* searchStart);
	static void LoadTextureProcedureXMLTemplate(const char* filename, TRndMaterial* ownerMaterial);
	static void ReleaseTextureProcedureXMLTemplate(TRndMaterial* ownerMaterial);
	static void RegisterTextureProcedure(TRndTextureProcedure* pProcedure);
	static void InstantiateTemplatesForModel(TRndModel* renderable);
	static void OnMapUnload();
	static void SynchronizeForMultithreading() { GetInstance().SynchronizeForMultithreadingInternal(); } // FUNCTION: SHH360 0x82964678
	static void BeginFrame() { GetInstance().BeginFrameInternal(); } // FUNCTION: SHH360 0x829646a0 ?BeginFrame@TRndTextureProcedureManager@@SAXXZ
	static void Update() { GetInstance().UpdateInternal(); } // FUNCTION: SHH360 0x82942b88 ?Update@TRndTextureProcedureManager@@SAXXZ

private:
	static TRndTextureProcedureManager s_Instance;
	static TRndTextureProcedureManager& GetInstance();
	TRndTextureProcedureManager();
	~TRndTextureProcedureManager();

	struct Association
	{
		Association() : renderable(0), list(0), deleteMe(false) {}
		TRndRenderable* renderable;
		TRndTextureProcedureList* list;
		bool deleteMe;
	};

	struct ProcedureListTemplate
	{
		TRndMaterial* m_OwnerMaterial;
		TIDString m_SourceFilenameID;
		TRndTextureProcedureList* m_List;
	};

	bool m_bInitialized;
	TArray<Association> m_Associations;
	TArray<TRndTextureProcedure*> m_Procedures;
	TArray<TRndTextureProcedureList*> m_Lists;
#ifdef _XBOX
	TArray<TRndTextureProcedure*> m_NewProcedures;
	TArray<TRndTextureProcedureList*> m_NewLists;
	TArray<Association> m_NewAssociations;
#endif
	TArray<ProcedureListTemplate> m_TemplateLists;

	void UpdateInternal();
	void BeginFrameInternal();
	void SynchronizeForMultithreadingInternal();
};









inline TRndTextureProcedureManager& TRndTextureProcedureManager::GetInstance() // FUNCTION: SHH 0x11071bb0 // FUNCTION: SHH360 0x82885cb8
{
	STD_XBOX_ONLY(ASSERTMSG(s_Instance.m_bInitialized, "Accessing TRndTextureProcedureManager without it being initialised. Horrible things will happen now.");)
	STD_PC_ONLY(ASSERTMSG(s_Instance.m_bInitialized, "Accessing TRndTextureProcedureManager without it being initialised. Horrible things will happen now.");)
	return s_Instance;
}

#endif
