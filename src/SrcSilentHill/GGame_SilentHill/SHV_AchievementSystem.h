#ifndef SHV_ACHIEVEMENTSYSTEM_H
#define SHV_ACHIEVEMENTSYSTEM_H

#include "StdString.h"
#include "StdDynArray.h"
#include "../../SrcCore/GCore/GObjects/IEntity.h"
#include "../../SrcCore/GCore/IInstancePtr.hpp"
#include "../../Slayer/StdGlobal/StdGlobalMovieSubtitles.h"

struct TXMLPropertyFormatter;
struct TSilentHillAchievementsDatabase;

struct TSilentHillAchievementEntry
{
	TSilentHillAchievementEntry();
	static const char* XML_GetName() { return "Entry"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10e1a8c0 // FUNCTION: SHH360 0x82b1ae60
	void XML_Serialize(TXMLPropertyFormatter& f);
	const char* GetName() { return *Name; }
	const char* GetDesc();
	unsigned int GetId() const { return Id; }
	unsigned int GetValue() const;

	TString Name;
	TString Desc;
	unsigned int Id;
	unsigned int Value;
};

struct TSilentHillAchievementsDatabase
{
	TSilentHillAchievementsDatabase();
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10e1a8e0 // FUNCTION: SHH360 0x82b1d768
	static const char* XML_GetName() { return "Achievements"; }
	void XML_Serialize(TXMLPropertyFormatter& f);
	void SlayEd_GetNameList(TArray<char const *>& dEntryNameList);
	TSilentHillAchievementEntry* GetEntry(unsigned int index);
private:
	TArray<TSilentHillAchievementEntry> m_dEntries;
};

struct ISilentHillAchievement : public IEntity
{
	INSTANCE_DECLARE(ISilentHillAchievement, IEntity, true) // FUNCTION: SHH 0x10e1a760 // FUNCTION: SHH 0x10e1a790 // FUNCTION: SHH 0x10e1a820 // FUNCTION: SHH 0x10e1a850 // FUNCTION: SHH 0x10e1a870 // FUNCTION: SHH360 0x82b1bfe8 // FUNCTION: SHH360 0x82b1c020 // FUNCTION: SHH360 0x82b1c0b0 // FUNCTION: SHH360 0x82b1abe0 // FUNCTION: SHH360 0x82b1abf0
	ISilentHillAchievement();
	virtual ~ISilentHillAchievement();
	virtual void PreCache();
	virtual bool Init();
	virtual void Prop_Serialize();
	virtual void Serialize(TArchive& aArchive);
	virtual void Trigger();
	static void LoadIfNeeded();
	static bool VerifyID(unsigned int Id);
	void SlayEd_QueryDrawInfo(TArray<TInstRenderData *>& dList);
private:
	unsigned int m_achievementId;
	int m_achievementIdxHack;
protected:
	static void LoadXMLFile();
	static void SlayEd_GetNameList(TArray<char const *>& dEntryNameList);
private:
	static TSilentHillAchievementsDatabase* m_pDatabase;
};

struct ISilentHillCostumeUnlockTrigger : public IEntity
{
	INSTANCE_DECLARE(ISilentHillCostumeUnlockTrigger, IEntity, true) // FUNCTION: SHH 0x10e1a900 // FUNCTION: SHH 0x10e1a930 // FUNCTION: SHH 0x10e1a9c0 // FUNCTION: SHH 0x10e1a9f0 // FUNCTION: SHH 0x10e1aa10 // FUNCTION: SHH360 0x82b1c120 // FUNCTION: SHH360 0x82b1c158 // FUNCTION: SHH360 0x82b1c1e8 // FUNCTION: SHH360 0x82b1af88 // FUNCTION: SHH360 0x82b1af98
	ISilentHillCostumeUnlockTrigger();
	virtual void Prop_Serialize();
	virtual void Trigger();
private:
	unsigned int m_costumeIndexToUnlock;
};

struct ISilentHillCreditsTrigger : public IEntity
{
	static ISilentHillCreditsTrigger* m_sCurrentCreditsTrigger;
	INSTANCE_DECLARE(ISilentHillCreditsTrigger, IEntity, true) // FUNCTION: SHH 0x10e1aa60 // FUNCTION: SHH 0x10e1aa90 // FUNCTION: SHH 0x10e1ab20 // FUNCTION: SHH 0x10e1ab50 // FUNCTION: SHH 0x10e1ab70 // FUNCTION: SHH360 0x82b1c440 // FUNCTION: SHH360 0x82b1c478 // FUNCTION: SHH360 0x82b1c508 // FUNCTION: SHH360 0x82b1c428 // FUNCTION: SHH360 0x82b1c438
	ISilentHillCreditsTrigger();
	virtual bool Init();
	virtual void Trigger();
	virtual void Tick(const TGTickParams& params);
	virtual void Prop_Serialize();
	void FinishCredits();
private:
	IInstancePtr<IObject> m_pTriggerWhenFinished;
};

struct ISilentHillTriggerSavePrompt : public IEntity
{
	static ISilentHillTriggerSavePrompt* m_sCurrentTriggerSavePrompt;
	INSTANCE_DECLARE(ISilentHillTriggerSavePrompt, IEntity, true) // FUNCTION: SHH 0x10e1abc0 // FUNCTION: SHH 0x10e1abf0 // FUNCTION: SHH 0x10e1ac80 // FUNCTION: SHH 0x10e1acb0 // FUNCTION: SHH 0x10e1acd0 // FUNCTION: SHH360 0x82b1c5a0 // FUNCTION: SHH360 0x82b1c5d8 // FUNCTION: SHH360 0x82b1c668 // FUNCTION: SHH360 0x82b1c588 // FUNCTION: SHH360 0x82b1c598
	ISilentHillTriggerSavePrompt();
	virtual void Trigger();
	virtual void Prop_Serialize();
	void FinishSavePrompt();
private:
	IInstancePtr<IObject> m_pTriggerWhenFinished;
};

struct ISilentHillSubtitleTrigger : public IEntity
{
	INSTANCE_DECLARE(ISilentHillSubtitleTrigger, IEntity, true) // FUNCTION: SHH 0x10e1ad20 // FUNCTION: SHH 0x10e1ad50 // FUNCTION: SHH 0x10e1ade0 // FUNCTION: SHH 0x10e1ae10 // FUNCTION: SHH 0x10e1ae30 // FUNCTION: SHH360 0x82b1dfc8 // FUNCTION: SHH360 0x82b1e000 // FUNCTION: SHH360 0x82b1e090 // FUNCTION: SHH360 0x82b1dfb0 // FUNCTION: SHH360 0x82b1dfc0
	ISilentHillSubtitleTrigger();
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	virtual void Prop_Serialize();
private:
	TArray<TMovieSubtitleManager::TLineEntry> m_dSubtitleLines;
	IInstancePtr<IObject> m_pTriggerWhenFinished;
	TString m_subtitleEntryName;
	float m_elapsedTime;
	int m_currentSubtitle;
};

#endif
