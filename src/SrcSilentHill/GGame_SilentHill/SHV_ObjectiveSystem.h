#ifndef SHV_OBJECTIVESYSTEM_H
#define SHV_OBJECTIVESYSTEM_H

#include "IEntity.h"
#include "StdIDString.hpp"
#include "StdDynArray.hpp"

struct TXMLPropertyFormatter;
struct TArchive;

enum EObjectiveState {
	ObjectiveState_Off = 0,
	ObjectiveState_On = 1,
	ObjectiveState_Complete = 2,
	ObjectiveState_Failed = 3,
	Objectivestate_Count = 4,
};

struct ISilentHillObjectiveTrigger : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(ISilentHillObjectiveTrigger, IEntity, true) // FUNCTION: SHH 0x10d80e30 // FUNCTION: SHH 0x10d80e60 // FUNCTION: SHH 0x10d80ef0 // FUNCTION: SHH 0x10d80f20 // FUNCTION: SHH 0x10d80f40 // FUNCTION: SHH360 0x82abb028 // FUNCTION: SHH360 0x82abb060 // FUNCTION: SHH360 0x82abb0f0 // FUNCTION: SHH360 0x82aba228 // FUNCTION: SHH360 0x82aba238
	ISilentHillObjectiveTrigger();
	virtual void Prop_Serialize();
	virtual void Trigger();
private:
	TIDString m_entryName; /* +0x220 */
	EObjectiveState m_eObjectiveState; /* +0x22c */
	bool m_bShowUIElement; /* +0x230 */
};

struct TSilentHillObjective {
	TSilentHillObjective();
	TSilentHillObjective(const TIDString& entryName, const TIDString& textTag);
	static const char* XML_GetName() { return "Entry"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d80fd0 // FUNCTION: SHH360 0x82aba2d8
	void XML_Serialize(TXMLPropertyFormatter& f);
	bool SerializePersistentData(TArchive& aArchive);
	void SetObjectiveState(EObjectiveState eState) { m_eObjectiveState = eState; }
	EObjectiveState GetObjectiveState() const { return m_eObjectiveState; }
	TIDString GetEntryName() const { return m_entryName; } // FUNCTION: SHH 0x10d81010 // FUNCTION: SHH360 0x82aba120
	TIDString GetTextTag() const { return m_textTag; }
private:
	TIDString m_entryName; /* +0x004 */
	TIDString m_textTag; /* +0x010 */
	EObjectiveState m_eObjectiveState; /* +0x01c */
};

struct TSilentHillObjectiveDatabase {
	TSilentHillObjectiveDatabase();
	static const char* XML_GetName() { return "ObjectiveList"; }
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x10d80ff0 // FUNCTION: SHH360 0x82abbfa8
	void XML_Serialize(TXMLPropertyFormatter& f);
	bool SerializePersistentData(TArchive& aArchive);
	void SetObjectiveState(TIDString entryName, EObjectiveState eState);
	EObjectiveState GetObjectiveState(TIDString entryName) const;
	void SlayEd_GetObjectiveNameList(TArray<TIDString>& dObjectiveNameList);
	void GetObjectiveList(TArray<TSilentHillObjective>& dObjectiveList);
	void Reset();
private:
	TArray<TSilentHillObjective> m_dObjectiveList; /* +0x004 */
};

struct ISilentHillObjectiveManager : public IEntity /* +0x0 */ {
	INSTANCE_DECLARE(ISilentHillObjectiveManager, IEntity, false) // FUNCTION: SHH 0x10d81060 // FUNCTION: SHH 0x10d81090 // FUNCTION: SHH 0x10d81120 // FUNCTION: SHH 0x10d81150 // FUNCTION: SHH 0x10d81170 // FUNCTION: SHH360 0x82abb160 // FUNCTION: SHH360 0x82abb198 // FUNCTION: SHH360 0x82abb228 // FUNCTION: SHH360 0x82aba468 // FUNCTION: SHH360 0x82aba478
	ISilentHillObjectiveManager();
	virtual bool Init();
	virtual bool SerializePersistentData(TArchive& aArchive);
	virtual void Object_Remove();
	virtual void PreCache();
	static void SlayEd_GetObjectiveNameList(TArray<TIDString>& dObjectiveNameList);
	TSilentHillObjectiveDatabase* GetDatabase() const { return m_pDatabase; }
	void ResetDatabase();
protected:
	static void LoadXMLFile();
private:
	static TSilentHillObjectiveDatabase* m_pDatabase;
};

#endif
