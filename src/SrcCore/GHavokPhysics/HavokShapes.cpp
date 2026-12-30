#include "HavokShapes.h"
#include "StdAssert.h"
#include "../../Slayer/Tools/HavokTools/HavokSystemApi.h"
#include "HavokShapeClasses.h"
#include "../../Slayer/Tools/HavokTools/HavokStandard.h"
#include "../../Slayer/Tools/HavokTools/HavokFactory.h"
#include "StdMathTransform.h"
#include "StdMathTrig.h"
static const float CONVEX_RADIUS = 0.025f;




physics::TShape::TShape(hkpShape* shape) : m_shape(shape) // FUNCTION: SHH 0x10f9e290 // FUNCTION: SHH360 0x829c8478
{
}
physics::TShape::~TShape() // FUNCTION: SHH 0x10f9e2b0 // FUNCTION: SHH360 0x829c8480
{
}


physics::TShape physics::CreateShape(const physics::TSphereProps& sphere, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e2c0 // FUNCTION: SHH360 0x829c8e60
{
	float radius = ToHavokUnits(sphere.GetRadius());
	hkpSphereShape* shape = factory::InstantiateHavokClass<hkpSphereShape>(radius);
	return TShape(shape);
}


physics::TShape physics::CreateShape(const physics::TCylinderProps& cylinder, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e320 // FUNCTION: SHH360 0x829c8ed0
{
	hkVector4 ep1 = ToHavokVector(cylinder.GetEndPoint1());
	hkVector4 ep2 = ToHavokVector(cylinder.GetEndPoint2());
	float radius = ToHavokUnits(cylinder.GetRadius());
	hkpCylinderShape* shape = factory::InstantiateHavokClass<hkpCylinderShape>(ep1, ep2, radius);
	return TShape(shape);
}


physics::TShape physics::CreateShape(const physics::TBoxProps& box, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e3c0 // FUNCTION: SHH360 0x829c8fd8
{
	hkVector4 halfExtents = ToHavokVector(box.GetHalfExtents());
	hkpBoxShape* shape = factory::InstantiateHavokClass<hkpBoxShape>(halfExtents);
	shape->setRadius(CONVEX_RADIUS);
	return TShape(shape);
}


physics::TShape physics::CreateShape(const physics::TSphereProps& sphere, const TVector& translation, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e430 // FUNCTION: SHH360 0x829c9098
{
	float radius = ToHavokUnits(sphere.GetRadius());
	hkpSphereShape* sphereShape = factory::InstantiateHavokClass<hkpSphereShape>(radius);
	hkVector4 trans = ToHavokVector(translation);
	hkpConvexTranslateShape* shape = factory::InstantiateHavokClass<hkpConvexTranslateShape>(sphereShape, trans);
	return TShape(shape);
}

physics::TShape physics::CreateShape(const physics::TCylinderProps& cylinder, const TVector& translation, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e4d0 // FUNCTION: SHH360 0x829c9170
{
	hkVector4 ep1 = ToHavokVector(cylinder.GetEndPoint1());
	hkVector4 ep2 = ToHavokVector(cylinder.GetEndPoint2());
	float radius = ToHavokUnits(cylinder.GetRadius());
	hkpCylinderShape* cylinderShape = factory::InstantiateHavokClass<hkpCylinderShape>(ep1, ep2, radius);
	hkVector4 trans = ToHavokVector(translation);
	hkpConvexTranslateShape* shape = factory::InstantiateHavokClass<hkpConvexTranslateShape>(cylinderShape, trans);
	return TShape(shape);
}

physics::TShape physics::CreateShape(const physics::TBoxProps& box, const TVector& translation, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e5a0 // FUNCTION: SHH360 0x829c92d0
{
	hkVector4 halfExtents = ToHavokVector(box.GetHalfExtents());
	hkpBoxShape* boxShape = factory::InstantiateHavokClass<hkpBoxShape>(halfExtents);
	boxShape->setRadius(CONVEX_RADIUS);
	hkVector4 trans = ToHavokVector(translation);
	hkpConvexTranslateShape* shape = factory::InstantiateHavokClass<hkpConvexTranslateShape>(boxShape, trans);
	boxShape->removeReference();
	return TShape(shape);
}


physics::TShape physics::CreateShape(const physics::TCapsuleProps& capsule, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e650 // FUNCTION: SHH360 0x829c9418
{
	hkVector4 ep1 = ToHavokVector(capsule.GetEndPoint1());
	hkVector4 ep2 = ToHavokVector(capsule.GetEndPoint2());
	float radius = ToHavokUnits(capsule.GetRadius());
	hkpCapsuleShape* shape = factory::InstantiateHavokClass<hkpCapsuleShape>(ep1, ep2, radius);
	return TShape(shape);
}
physics::TShape physics::CreateShape(const physics::TTriangleProps& triangle, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e6f0 // FUNCTION: SHH360 0x829c9b20
{
	hkVector4 v0 = ToHavokVector(triangle.GetVertices()[0]);
	hkVector4 v1 = ToHavokVector(triangle.GetVertices()[1]);
	hkVector4 v2 = ToHavokVector(triangle.GetVertices()[2]);
	hkpTriangleShape* shape = factory::InstantiateHavokClass<hkpTriangleShape>(v0, v1, v2);
	shape->setRadius(CONVEX_RADIUS);
	return TShape(shape);
}
physics::TShape physics::CreateShape(const physics::TConvexPolygonProps& poly, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e7a0 // FUNCTION: SHH360 0x829ca548
{
	hkArray<hkVector4> hkVerts;
	const TArray<TVector>& verts = poly.GetVertices();
	for (int i = 0; i < verts.Length(); ++i)
	{
		hkVerts.pushBack(ToHavokVector(verts[i]));
	}
	hkStridedVertices stridedVerts;
	stridedVerts.m_numVertices = hkVerts.getSize();
	stridedVerts.m_striding = sizeof(hkVector4);
	stridedVerts.m_vertices = &(hkVerts[0](0));
	hkArray<hkVector4> planeEquations;
	hkGeometry geo;
	hkpGeometryUtility::createConvexGeometry(stridedVerts, geo, planeEquations);
	stridedVerts.m_numVertices = geo.m_vertices.getSize();
	stridedVerts.m_striding = sizeof(hkVector4);
	stridedVerts.m_vertices = &(geo.m_vertices[0](0));
	hkpConvexVerticesShape* shape = factory::InstantiateHavokClass<hkpConvexVerticesShape>(stridedVerts, planeEquations);
	shape->setRadius(CONVEX_RADIUS);
	return TShape(shape);
}




physics::TShape physics::CreateShape(const physics::TMeshProps& mesh, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9e9e0 // FUNCTION: SHH360 0x829c9c30
{
	const TMeshBoundInfo::TMesh* meshData = mesh.GetMeshData();
	ASSERT(meshData);
	ASSERT(meshData->m_vertices.Length());
	ASSERT(meshData->m_indices.Length());
	hkpMeshShape* shape = factory::InstantiateHavokClass<hkpMeshShape>();
	hkpMeshShape::Subpart part;
	part.m_numVertices = meshData->m_vertices.Length() / 3;
	part.m_vertexStriding = sizeof(float) * 3;
	part.m_vertexBase = &meshData->m_vertices[0];
	part.m_numTriangles = meshData->m_indices.Length() / 3;
	part.m_indexStriding = sizeof(unsigned short) * 3;
	part.m_indexBase = &meshData->m_indices[0];
	part.m_stridingType = hkpMeshShape::INDICES_INT16;
	part.m_materialIndexBase = 0;
	shape->addSubpart(part);
	shape->setRadius(CONVEX_RADIUS);
	return TShape(shape);
}





physics::TShape physics::CreateShape(const physics::TConvexHullProps& hull, const physics::TShapeProps& props) // FUNCTION: SHH 0x10f9eb80 // FUNCTION: SHH360 0x829ca7d8
{
	const TMeshBoundInfo::THull* hullData = hull.GetConvexHullData();
	ASSERT(hullData);
	ASSERT(hullData->m_vertices.Length());
	hkStridedVertices verts;
	verts.m_numVertices = hullData->m_vertices.Length() / 3;
	verts.m_striding = sizeof(float) * 3;
	verts.m_vertices = &hullData->m_vertices[0];
	hkArray<hkVector4> planeEquations;
	hkGeometry* geo = factory::InstantiateHavokClass<hkGeometry>();
	hkpGeometryUtility::createConvexGeometry(verts, *geo, planeEquations);
	hkpConvexVerticesShape* shape = factory::InstantiateHavokClass<hkpConvexVerticesShape>(verts, planeEquations);
	shape->setRadius(CONVEX_RADIUS);
	return TShape(shape);
}



physics::TShapeCreator* physics::BeginCustomShape() // FUNCTION: SHH 0x10f9ece0 // FUNCTION: SHH360 0x829ca948
{
	return new TShapeCreatorImpl();
}




physics::TShape physics::EndCustomShape(physics::TShapeCreator* creator) // FUNCTION: SHH 0x10f9ed80 // FUNCTION: SHH360 0x829caa00
{
	TShapeCreatorImpl* c = rtti_cast<TShapeCreatorImpl>(creator);
	ASSERT(c);
	hkpShape* shape = c->ConstructShape();
	delete c;
	return TShape(shape);
}

hkpShape* physics::ApplyTransform(hkpShape* shape, const TMatrix4& tm) // FUNCTION: SHH 0x10f9ee20 // FUNCTION: SHH360 0x829c9518
{
	if (tm != TMatrix4::IDENTITY)
	{
		if (IsTypeOf(shape, hkpConvexShapeClass))
		{
			hkpConvexShape* convexShape = static_cast<hkpConvexShape*>(shape);
			TRotation rot(*tm.Get_Matrix3());
			if (MathAbs(rot.angle) <= 0.1f)
			{
				hkVector4 trans = ToHavokVector(tm.rl);
				hkpConvexTranslateShape* translateShape = factory::InstantiateHavokClass<hkpConvexTranslateShape>(convexShape, trans);
				return translateShape;
			}
			else
			{
				hkTransform hkTM = ToHavokTransform(tm);
				hkpConvexTransformShape* transformShape = factory::InstantiateHavokClass<hkpConvexTransformShape>(convexShape, hkTM);
				return transformShape;
			}
		}
		else
		{
			hkTransform hkTM = ToHavokTransform(tm);
			hkpTransformShape* transformShape = factory::InstantiateHavokClass<hkpTransformShape>(shape, hkTM);
			return transformShape;
		}
	}
	return shape;
}

hkpShape* physics::TShapeCreatorImpl::ConstructShape() // FUNCTION: SHH 0x10f9ef80 // FUNCTION: SHH360 0x829ca348
{
	if (m_entries.Length() == 0)
		return 0;

	hkArray<hkpShape*> shapeList(m_entries.Length());
	for (int i = 0; i < m_entries.Length(); ++i)
	{
		shapeList[i] = ApplyTransform(m_entries[i].m_shape, m_entries[i].m_transform);
	}

	if (shapeList.getSize() == 1)
		return shapeList[0];

	int size = shapeList.getSize();
	hkpShape** allShapes = &shapeList[0];
	return factory::InstantiateHavokClass<hkpListShape>(allShapes, size);
}


void physics::TShapeCreatorImpl::AddShape(const physics::TShape& shape, const TMatrix4& transform) // FUNCTION: SHH 0x10f9f0e0 // FUNCTION: SHH360 0x829caeb8
{
	TEntry entry;
	entry.m_shape = shape.GetShape();
	entry.m_transform = transform;
	m_entries.Add(entry);
}


// Compiler-generated and template instances in this object:
// FUNCTION: SHH 0x10f9f680 ??_ETShapeCreator@physics@@UAEPAXI@Z // FUNCTION: SHH360 0x829c84b8
// FUNCTION: SHH 0x10f9f7d0 ??_ETShapeCreatorImpl@physics@@UAEPAXI@Z // FUNCTION: SHH360 0x829ca9a0
// FUNCTION: SHH 0x10f9f900 ??0?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@QAE@XZ // FUNCTION: SHH360 0x829c8540
// FUNCTION: SHH 0x10f9f980 ??1?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@UAE@XZ // FUNCTION: SHH360 0x829c9e58
// FUNCTION: SHH 0x10f9fa90 ?OnHeapSwitch@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@UAEXXZ // FUNCTION: SHH360 0x829c8598
// FUNCTION: SHH 0x10f9fad0 ?OnHeapReset@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@UAEXXZ // FUNCTION: SHH360 0x829c9ed0
// FUNCTION: SHH 0x10f9fbb0 ?Add@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@QAEHABUTEntry@TShapeCreatorImpl@physics@@@Z // FUNCTION: SHH360 0x829cad10
// FUNCTION: SHH 0x10fa07c0 ??$rtti_cast@UTShapeCreatorImpl@physics@@@@YAPAUTShapeCreatorImpl@physics@@PAUTRTTI@@@Z // FUNCTION: SHH360 0x829c9890
// FUNCTION: SHH 0x10fa0a00 ??_G?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@UAEPAXI@Z // FUNCTION: SHH360 0x829c9f38
// FUNCTION: SHH 0x10fa0ab0 ?At@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@QAEAAUTEntry@TShapeCreatorImpl@physics@@H@Z // FUNCTION: SHH360 0x829c8948
// FUNCTION: SHH 0x10fa0ba0 ?Expand@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@AAEXH@Z // FUNCTION: SHH360 0x829cac68
// FUNCTION: SHH 0x10fa0c40 ?MoveToNewBuffer@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@AAEXXZ // FUNCTION: SHH360 0x829caaa8
// FUNCTION: SHH 0x10fa0cc0 ?SetAllocLength@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@QAEXH@Z // FUNCTION: SHH360 0x829cab48
// FUNCTION: SHH 0x10fa0e70 ?Allocate@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@CAPAUTEntry@TShapeCreatorImpl@physics@@H@Z // FUNCTION: SHH360 0x829c89e8
// FUNCTION: SHH 0x10fa0ec0 ??$UninitializedCopy@PAUTEntry@TShapeCreatorImpl@physics@@PAU123@@opt@@YAXPAUTEntry@TShapeCreatorImpl@physics@@00@Z // FUNCTION: SHH360 0x829ca4e8
// FUNCTION: SHH 0x10fa0fa0 ?Erase@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@QAEXPAUTEntry@TShapeCreatorImpl@physics@@0@Z // FUNCTION: SHH360 0x829c99c0
// FUNCTION: SHH 0x10fa10b0 ??$Move@PAUTEntry@TShapeCreatorImpl@physics@@PAU123@@opt@@YAXPAUTEntry@TShapeCreatorImpl@physics@@00@Z // FUNCTION: SHH360 0x829ca518

template physics::TShapeCreatorImpl::TEntry& TArray<physics::TShapeCreatorImpl::TEntry>::At(int);

// FUNCTION: SHH 0x10f9f860 ?pushBack@?$hkArray@VhkVector4@@@@QAEXABVhkVector4@@@Z // FUNCTION: SHH360 0x829c9760
template void hkArray<hkVector4>::pushBack(const hkVector4&);

// FUNCTION: SHH 0x10f9fe30 ??$InstantiateHavokClass@VhkpBoxShape@@VhkVector4@@@factory@physics@@YAPAVhkpBoxShape@@AAVhkVector4@@@Z // FUNCTION: SHH360 0x829c85c0
// FUNCTION: SHH 0x10f9fef0 ??$InstantiateHavokClass@VhkpConvexTranslateShape@@PAVhkpSphereShape@@VhkVector4@@@factory@physics@@YAPAVhkpConvexTranslateShape@@AAPAVhkpSphereShape@@AAVhkVector4@@@Z // FUNCTION: SHH360 0x829c8618
// FUNCTION: SHH 0x10f9ffb0 ??$InstantiateHavokClass@VhkpConvexTranslateShape@@PAVhkpCylinderShape@@VhkVector4@@@factory@physics@@YAPAVhkpConvexTranslateShape@@AAPAVhkpCylinderShape@@AAVhkVector4@@@Z // FUNCTION: SHH360 0x829c8678
// FUNCTION: SHH 0x10fa0070 ??$InstantiateHavokClass@VhkpConvexTranslateShape@@PAVhkpBoxShape@@VhkVector4@@@factory@physics@@YAPAVhkpConvexTranslateShape@@AAPAVhkpBoxShape@@AAVhkVector4@@@Z // FUNCTION: SHH360 0x829c86d8
// FUNCTION: SHH 0x10fa0830 ??$InstantiateHavokClass@VhkpConvexTranslateShape@@PAVhkpConvexShape@@VhkVector4@@@factory@physics@@YAPAVhkpConvexTranslateShape@@AAPAVhkpConvexShape@@AAVhkVector4@@@Z // FUNCTION: SHH360 0x829c87f0
// FUNCTION: SHH 0x10fa08f0 ??$InstantiateHavokClass@VhkpConvexTransformShape@@PAVhkpConvexShape@@VhkTransform@@@factory@physics@@YAPAVhkpConvexTransformShape@@AAPAVhkpConvexShape@@AAVhkTransform@@@Z // FUNCTION: SHH360 0x829c8850
// FUNCTION: SHH 0x10fa09b0 ??3hkpConvexTransformShape@@SAXPAX@Z
// FUNCTION: SHH 0x10f9f4d0 ??1hkGeometry@@QAE@XZ // FUNCTION: SHH360 0x829ca0f0
// FUNCTION: SHH 0x10fa0130 ??$InstantiateHavokClass@VhkpTriangleShape@@VhkVector4@@V2@V2@@factory@physics@@YAPAVhkpTriangleShape@@AAVhkVector4@@00@Z // FUNCTION: SHH360 0x829c97d8
// FUNCTION: SHH 0x10fa0590 ??$InstantiateHavokClass@VhkpConvexVerticesShape@@UhkStridedVertices@@V?$hkArray@VhkVector4@@@@@factory@physics@@YAPAVhkpConvexVerticesShape@@AAUhkStridedVertices@@AAV?$hkArray@VhkVector4@@@@@Z // FUNCTION: SHH360 0x829c8738
// FUNCTION: SHH 0x10fa0650 ??$InstantiateHavokClass@VhkpMeshShape@@@factory@physics@@YAPAVhkpMeshShape@@XZ // FUNCTION: SHH360 0x829c87a0
// FUNCTION: SHH 0x10fa0710 ??$InstantiateHavokClass@UhkGeometry@@@factory@physics@@YAPAUhkGeometry@@XZ // FUNCTION: SHH360 0x829ca450
// FUNCTION: SHH 0x10fa0a40 ?releaseMemory@?$hkArray@UTriangle@hkGeometry@@@@IAEXXZ // FUNCTION: SHH360 0x829c9978
// FUNCTION: SHH 0x10fa0430 ??_GhkpShape@@UAEPAXI@Z // FUNCTION: SHH360 0x829c8a78
// FUNCTION: SHH 0x10fa0480 ??_EhkpSphereRepShape@@UAEPAXI@Z // FUNCTION: SHH360 0x829c8b00
// FUNCTION: SHH 0x10fa04d0 ??_EhkpConvexShape@@UAEPAXI@Z // FUNCTION: SHH360 0x829c8b88
// FUNCTION: SHH 0x10fa0540 ??_EhkpTriangleShape@@UAEPAXI@Z // FUNCTION: SHH360 0x829c8c88

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x829c8378 ??1hkpShape@@UAA@XZ
// FUNCTION: SHH360 0x829c8388 ??1hkpSphereRepShape@@UAA@XZ
// FUNCTION: SHH360 0x829c8398 ??1hkpConvexShape@@UAA@XZ
// FUNCTION: SHH360 0x829c83f8 ?GetRadius@TSphereProps@physics@@QBAMXZ
// FUNCTION: SHH360 0x829c8400 ?GetRadius@TCylinderProps@physics@@QBAMXZ
// FUNCTION: SHH360 0x829c8408 ?GetEndPoint1@TCylinderProps@physics@@QBAABUTVector@@XZ
// FUNCTION: SHH360 0x829c8410 ?GetEndPoint2@TCylinderProps@physics@@QBAABUTVector@@XZ
// FUNCTION: SHH360 0x829c8418 ?GetHalfExtents@TBoxProps@physics@@QBAABUTVector@@XZ
// FUNCTION: SHH360 0x829c8420 ?GetEndPoint1@TCapsuleProps@physics@@QBAABUTVector@@XZ
// FUNCTION: SHH360 0x829c8428 ?GetEndPoint2@TCapsuleProps@physics@@QBAABUTVector@@XZ
// FUNCTION: SHH360 0x829c8430 ?GetRadius@TCapsuleProps@physics@@QBAMXZ
// FUNCTION: SHH360 0x829c8438 ?GetVertices@TTriangleProps@physics@@QBAPBUTVector@@XZ
// FUNCTION: SHH360 0x829c8440 ?GetVertices@TConvexPolygonProps@physics@@QBAABU?$TArray@UTVector@@@@XZ
// FUNCTION: SHH360 0x829c8448 ?GetMeshData@TMeshProps@physics@@QBAPBUTMesh@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x829c8450 ?GetConvexHullData@TConvexHullProps@physics@@QBAPBUTHull@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x829c8468 ?GetRTTIName@TShapeCreatorImpl@physics@@SAPBDXZ
// FUNCTION: SHH360 0x829c8488 ??0TShapeCreator@physics@@QAA@XZ
// FUNCTION: SHH360 0x829c8498 ?GetRTTIName@TShapeCreator@physics@@SAPBDXZ
// FUNCTION: SHH360 0x829c8500 ??0TEntry@TShapeCreatorImpl@physics@@QAA@XZ
// FUNCTION: SHH360 0x829c8508 ??0?$hkEnum@W4hkpShapeType@@I@@QAA@XZ
// FUNCTION: SHH360 0x829c8510 ??4?$hkEnum@W4hkpShapeType@@I@@QAAXW4hkpShapeType@@@Z
// FUNCTION: SHH360 0x829c8528 ??0?$hkArray@UTriangle@hkGeometry@@@@QAA@XZ
// FUNCTION: SHH360 0x829c85b8 ?Length@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@QBAHXZ
// FUNCTION: SHH360 0x829c8910 ?IsPtrType@?$type_utils@UTEntry@TShapeCreatorImpl@physics@@@@SA_NXZ
// FUNCTION: SHH360 0x829c8918 ?IsInGlobalHeap@?$type_utils@UTEntry@TShapeCreatorImpl@physics@@@@SA_NABUTEntry@TShapeCreatorImpl@physics@@@Z
// FUNCTION: SHH360 0x829c8920 ?Begin@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@QAAPAUTEntry@TShapeCreatorImpl@physics@@XZ
// FUNCTION: SHH360 0x829c8928 ?End@?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@QAAPAUTEntry@TShapeCreatorImpl@physics@@XZ
// FUNCTION: SHH360 0x829c89d8 ?getCapacity@?$hkArray@UTriangle@hkGeometry@@@@QBAHXZ
// FUNCTION: SHH360 0x829c8a18 ??$DestroyOpt@PAUTEntry@TShapeCreatorImpl@physics@@@detail@opt@@YAXPAUTEntry@TShapeCreatorImpl@physics@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829c8ad8 ??0hkpSphereRepShape@@QAA@W4hkpShapeType@@@Z
// FUNCTION: SHH360 0x829c8c78 ??1hkpTriangleShape@@UAA@XZ
// FUNCTION: SHH360 0x829c8ce8 ?GetRTTI@TShapeCreator@physics@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x829c8e28 ?GetRTTI@TShapeCreatorImpl@physics@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x829c97d0 ??A?$TArray@UTEntry@TShapeCreatorImpl@physics@@@@QAAAAUTEntry@TShapeCreatorImpl@physics@@H@Z
// FUNCTION: SHH360 0x829c9900 ??0TEntry@TShapeCreatorImpl@physics@@QAA@ABU012@@Z
// FUNCTION: SHH360 0x829c99b8 ??$Destroy@PAUTEntry@TShapeCreatorImpl@physics@@@opt@@YAXPAUTEntry@TShapeCreatorImpl@physics@@0@Z
// FUNCTION: SHH360 0x829c9a98 ??$placement_new@UTEntry@TShapeCreatorImpl@physics@@U123@@@YAPAUTEntry@TShapeCreatorImpl@physics@@PAXABU012@@Z
// FUNCTION: SHH360 0x829c9f88 ??$UninitializedCopyOpt@PAUTEntry@TShapeCreatorImpl@physics@@PAU123@@detail@opt@@YAXPAUTEntry@TShapeCreatorImpl@physics@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829ca028 ??$MoveOpt@PAUTEntry@TShapeCreatorImpl@physics@@PAU123@@detail@opt@@YAXPAUTEntry@TShapeCreatorImpl@physics@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829ca0c8 ??0hkGeometry@@QAA@XZ
// FUNCTION: SHH360 0x829ca180 ??0TShapeCreatorImpl@physics@@QAA@XZ
// FUNCTION: SHH360 0x829ca308 ??1TShapeCreatorImpl@physics@@UAA@XZ
// FUNCTION: SHH360 0x829c83b0 ??2hkpConvexTransformShape@@SAPAXI@Z
// FUNCTION: SHH360 0x829c88b0 ??0?$hkArray@PAVhkpShape@@@@QAA@H@Z
// FUNCTION: SHH360 0x829c8a48 ??3hkpShape@@SAXPAX@Z
// FUNCTION: SHH360 0x829c9e18 ??1?$hkArray@UTriangle@hkGeometry@@@@QAA@XZ
// FUNCTION: SHH360 0x829c83a8 ?setWeldingInfo@hkpTriangleShape@@QAAXG@Z
// FUNCTION: SHH360 0x829c8518 ??0?$hkEnum@W4WeldingType@hkpWeldingUtility@@E@@QAA@XZ
// FUNCTION: SHH360 0x829c8520 ??4?$hkEnum@W4WeldingType@hkpWeldingUtility@@E@@QAAXW4WeldingType@hkpWeldingUtility@@@Z
// FUNCTION: SHH360 0x829c8be8 ?setWeldingType@hkpTriangleShape@@QAAXW4WeldingType@hkpWeldingUtility@@@Z
// FUNCTION: SHH360 0x829c8228 ??2hkGeometry@@SAPAXI@Z
