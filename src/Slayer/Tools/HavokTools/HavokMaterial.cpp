#include "HavokMaterial.h"
#include "HavokReflection.h"
#include "HavokSystemApi.h"
#include "../../../SrcCore/GHavokPhysics/HavokShapeClasses.h"







struct TPhysicsMeshMaterial : public hkpMeshMaterial
{
	const TBaseProperty* m_pMaterial;
};

int hkpMeshShape::getMaterialIndex(unsigned int key) const // FUNCTION: SHH 0x10076180 // FUNCTION: SHH360 0x827b2050
{
	int partIndex = key >> (32 - m_numBitsForSubpartIndex);
	const Subpart& part = m_subparts[partIndex];
	if (part.m_materialIndexBase)
	{
		int triangleIndex = key & (0xffffffff >> m_numBitsForSubpartIndex);
		const char* basePtr = reinterpret_cast<const char*>(part.m_materialIndexBase) + triangleIndex * part.m_materialIndexStriding;
		int materialIndex = (part.m_materialIndexStridingType == MATERIAL_INDICES_INT8) ? *reinterpret_cast<const unsigned char*>(basePtr) : *reinterpret_cast<const unsigned short*>(basePtr);
		return materialIndex;
	}
	return -1;
}

const hkpMeshMaterial* hkpMeshShape::getMeshMaterial(unsigned int key) const // FUNCTION: SHH 0x10076100 // FUNCTION: SHH360 0x827b20b0
{
	int matIdx = getMaterialIndex(key);
	if (matIdx != -1)
	{
		int partIndex = key >> (32 - m_numBitsForSubpartIndex);
		const Subpart& part = m_subparts[partIndex];
		return reinterpret_cast<const hkpMeshMaterial*>(reinterpret_cast<const char*>(part.m_materialBase) + part.m_materialStriding * matIdx);
	}
	return 0;
}

bool physics::IsTypeOf(const hkBaseObject* obj, const hkClass& c) // FUNCTION: SHH 0x10075f40 // FUNCTION: SHH360 0x827b2128
{
	const hkClass* type = hkBuiltinTypeRegistry::getInstance().getVtableClassRegistry()->getClassFromVirtualInstance(obj);
	return c.isSuperClass(*type);
}

const hkpMeshShape* physics::GetMeshShape(const hkpCdBody* c) // FUNCTION: SHH 0x10075fa0 // FUNCTION: SHH360 0x827b21b0
{
	if (!c) return 0;
	const hkpShape* shape = c->m_shape;
	if (!shape) return 0;
	if (shape->getType() == HK_SHAPE_MOPP)
	{
		const hkpMoppBvTreeShape* mopp = static_cast<const hkpMoppBvTreeShape*>(shape);
		const hkpShape* child = mopp->getChild();
		if (child->getType() == HK_SHAPE_MESH && IsTypeOf(child, hkpMeshShapeClass))
		{
			return static_cast<const hkpMeshShape*>(child);
		}
	}
	else if (shape->getType() == HK_SHAPE_MESH)
	{
		return static_cast<const hkpMeshShape*>(shape);
	}
	return 0;
}

const TBaseProperty* physics::GetSurfaceMaterial(const hkpCdBody* phkCdBody, unsigned int shapeKey) // FUNCTION: SHH 0x10076030 // FUNCTION: SHH360 0x827b2248
{
	if (shapeKey == 0xffffffff) return 0;
	const hkpMeshShape* meshShape = GetMeshShape(phkCdBody);
	if (!meshShape) return 0;
	if (meshShape->m_subparts.isEmpty()) return 0;
	const hkpMeshMaterial* pMat = meshShape->getMeshMaterial(shapeKey);
	const TPhysicsMeshMaterial* pPhysMat = static_cast<const TPhysicsMeshMaterial*>(pMat);
	return pPhysMat->m_pMaterial;
}

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x827b1fd8 ?getChild@hkpSingleShapeContainer@@QBAPBVhkpShape@@XZ
// FUNCTION: SHH360 0x827b1fe8 ??8?$hkEnum@W4MaterialIndexStridingType@hkpMeshShape@@C@@QBA?AVhkBool@@W4MaterialIndexStridingType@hkpMeshShape@@@Z
// FUNCTION: SHH360 0x827b2008 ?getInstance@?$hkSingleton@VhkBuiltinTypeRegistry@@@@SAAAVhkBuiltinTypeRegistry@@XZ
// FUNCTION: SHH360 0x827b2018 ??A?$hkArray@USubpart@hkpMeshShape@@@@QBAABUSubpart@hkpMeshShape@@H@Z
// FUNCTION: SHH360 0x827b2028 ?isEmpty@?$hkArray@USubpart@hkpMeshShape@@@@QBA?AVhkBool@@XZ
