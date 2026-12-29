#ifndef SURFACEMATERIAL_H
#define SURFACEMATERIAL_H

#include "../../Standard/StdIDString.hpp"
#include "../../Standard/StdString.h"
#include "../../Standard/StdDynArray.h"

struct TXMLPropertyFormatter;
struct TBaseProperty;

enum ePropertyType
{
	PROPERTY_BASE,
	PROPERTY_FACE_BASE,
	PROPERTY_FACE_HAVOK,
	PROPERTY_FACE_GAME,
	PROPERTY_FACE_NAVMESH,
	PROPERTY_EDGE_BASE,
	PROPERTY_EDGE_NAVMESH_FLAGS1,
	PROPERTY_EDGE_NAVMESH_COST1,
	PROPERTY_EDGE_NAVMESH_ASSOC1,
	PROPERTY_FACE_SPECIAL,
	PROPERTY_COUNT
};

enum ePropertyGroupType
{
	GROUP_BASE,
	FACE_GROUP_NAVMESH,
	FACE_GROUP_NAVMESH_DISALLOWCHARS,
	EDGE_PROP_GROUP_NAVMESH,
	EDGE_FLAG_GROUP_NAVMESH,
	GROUP_COUNT
};

struct TBasePropertyController
{
	TBaseProperty* operator()(TXMLPropertyFormatter& f, const char* name) const;
};

struct TBaseProperty
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x108b9450 // FUNCTION: SHH360 0x827b72f0
	static const char* XML_GetName() { return "BaseProp"; }
	TIDString m_name;
	unsigned int m_type;
	TBaseProperty(unsigned int type = PROPERTY_BASE) { m_type = type; } // FUNCTION: SHH 0x108b9470 // FUNCTION: SHH360 0x827b72a0
	unsigned int GetType() const { return m_type; }
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
};

struct TBaseEdgeProperty : public TBaseProperty
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x108b94b0 // FUNCTION: SHH360 0x827b7d40
	static const char* XML_GetName() { return "BaseEdgeProp"; }
	TBaseEdgeProperty(unsigned int type) : TBaseProperty(type) {}
};

struct TNavMeshEdgeFlag1 : public TBaseEdgeProperty
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x108b94d0 // FUNCTION: SHH360 0x827b7db0
	static const char* XML_GetName() { return "NavMeshEdgeFlag1"; }
	TNavMeshEdgeFlag1(unsigned int type) : TBaseEdgeProperty(type) {}
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
};

struct TNavMeshEdgeCost1 : public TBaseEdgeProperty
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x108b9510 // FUNCTION: SHH360 0x827b7e28
	static const char* XML_GetName() { return "NavMeshEdgeCost1"; }
	float m_fVal;
	TNavMeshEdgeCost1(unsigned int type) : TBaseEdgeProperty(type), m_fVal(1.0f) {}
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
};

struct TNavMeshEdgeAssoc1 : public TBaseEdgeProperty
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x108b9530 // FUNCTION: SHH360 0x827b7ea8
	static const char* XML_GetName() { return "NavMeshEdgeAssoc1"; }
	TString m_String;
	TNavMeshEdgeAssoc1(unsigned int type) : TBaseEdgeProperty(type), m_String("") {}
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
};

struct TBaseFaceProperty : public TBaseProperty
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x108b9550 // FUNCTION: SHH360 0x827b73c0
	static const char* XML_GetName() { return "BaseFaceProp"; }
	TBaseFaceProperty(unsigned int type) : TBaseProperty(type) {}
};

struct THavokFaceProperty : public TBaseFaceProperty
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x108b9690 // FUNCTION: SHH360 0x827b7f58
	static const char* XML_GetName() { return "HavokFaceProp"; }
	TString m_bulletImpactSound;
	TIDString m_idsBulletImpactVFX;
	TString m_shotgunImpactSound;
	TIDString m_idsShotgunImpactVFX;
	TString m_rifleImpactSound;
	TIDString m_idsRifleImpactVFX;
	TString m_laserImpactSound;
	TIDString m_idsLaserImpactVFX;
	THavokFaceProperty(unsigned int type);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
};

struct TSpecialFaceProperty : public TBaseFaceProperty
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x108b96d0 // FUNCTION: SHH360 0x827b7458
	static const char* XML_GetName() { return "SpecialFaceProp"; }
	TSpecialFaceProperty(unsigned int type) : TBaseFaceProperty(type) {}
};

struct TGameFaceProperty : public TBaseFaceProperty
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x108b96f0 // FUNCTION: SHH360 0x827b74d8
	static const char* XML_GetName() { return "GameFaceProp"; }
	TGameFaceProperty(unsigned int type) : TBaseFaceProperty(type) {}
};

struct TNavMeshFaceFlag : public TBaseFaceProperty
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x108b9710 // FUNCTION: SHH360 0x827b7558
	static const char* XML_GetName() { return "NavMeshFaceFlag"; }
	TNavMeshFaceFlag(unsigned int type) : TBaseFaceProperty(type) {}
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
};

struct TBasePropertyGroup
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x108bb4e0 // FUNCTION: SHH360 0x827b9000
	static const char* XML_GetName() { return "BasePropGroup"; }
	TIDString m_name;
	unsigned int m_type;
	TArray<TBaseProperty *> m_properties;
	TBasePropertyGroup(unsigned int type = GROUP_BASE) : m_type(type) {} // FUNCTION: SHH 0x108bb500 // FUNCTION: SHH360 0x827b8f90
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	unsigned int GetType() const { return m_type; }
};

struct TNavMeshFacePropertyGroup : public TBasePropertyGroup
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x108bb580 // FUNCTION: SHH360 0x827b98f0
	static const char* XML_GetName() { return "NavFacePropGroup"; }
	TNavMeshFacePropertyGroup(unsigned int type) : TBasePropertyGroup(type) {}
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
};

struct TNavMeshFacePropertyGroupDisallowChars : public TNavMeshFacePropertyGroup
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x108bb5a0 // FUNCTION: SHH360 0x827b9ce8
	static const char* XML_GetName() { return "NavFacePropGroupDisallowChars"; }
	TNavMeshFacePropertyGroupDisallowChars(unsigned int type) : TNavMeshFacePropertyGroup(type) {}
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
};

struct TNavMeshEdgePropertyGroup : public TBasePropertyGroup
{
	virtual const char* XML_GetInstName() const { return XML_GetName(); } // FUNCTION: SHH 0x108bb5c0 // FUNCTION: SHH360 0x827b99d0
	static const char* XML_GetName() { return "NavEdgePropGroup"; }
	TNavMeshEdgePropertyGroup(unsigned int type) : TBasePropertyGroup(type) {}
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
};

struct TSurfaceEdgePropertyManager
{
	struct TPropertyGroupList
{
		TArray<TBasePropertyGroup *> m_dGroups;
		void XML_Serialize(TXMLPropertyFormatter& f);
	};
	TSurfaceEdgePropertyManager::TPropertyGroupList m_SurfaceMaterials;
	TSurfaceEdgePropertyManager::TPropertyGroupList m_NavMeshProps;
	TBaseProperty m_DefaultMaterial;
#ifndef _XBOX
	TArray<const char*> unk54;
#endif
	static TSurfaceEdgePropertyManager* GetInstance();
	static TSurfaceEdgePropertyManager* GetToolInstance();
	static void CreateInstance();
	static void DeleteInstance();
	static void PreCache();
	bool Init();
	const TBaseProperty* Find(const TString& propertyName) const { return Find(TIDString(propertyName)); }
	const TBaseProperty* Find(const TIDString& propertyName) const { return FindMaterial(propertyName); }
	const TBaseProperty* GetBaseProperty(unsigned int MaterialId) const;
	const TPropertyGroupList& GetNavMeshProps() const { return m_NavMeshProps; }
private:
	TBaseProperty* FindMaterial(const TIDString& propertyName) const;
	static TSurfaceEdgePropertyManager* m_instance;
	TSurfaceEdgePropertyManager();
	~TSurfaceEdgePropertyManager();
};

struct TPropertyGroupController
{
	TBasePropertyGroup* operator()(TXMLPropertyFormatter& f, const char* name) const;
};

void PreCacheXML(const char* szFilename);
void SerializeXML(const char* szFilename, const char* szNodeName, TSurfaceEdgePropertyManager::TPropertyGroupList& groupList);

#endif
