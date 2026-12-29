#include "HavokDebugger.h"
#include "StdDynArray.hpp"
#include "StdHash.h"
#include "StdMemory.h"
#include "GPhysicsData.h"
#include "HavokPhantom.h"
#include "HavokPhysicsManager.h"
#include "HavokWorld.h"
#include "HavokRigidBodyApi.h"
#include "HavokRigidBody.h"
#include "HavokCollisionSystem.h"
#include "HavokCharacterPhysics.h"
#include "../../Slayer/Tools/HavokTools/HavokFactory.h"
#include "../../Slayer/Engine/eShellManager/console/consolewindows.h"
#include "../../Slayer/Engine/eShellManager/input/input.h"
#include "../GCore/GObjects/GO.h"
#include "../GCore/GObjects/IObject.h"
#include "../../Slayer/Tools/HavokTools/HavokSystemApi.h"
#include "StdMem_Track.h"
#include "HavokCharacterProxyApi.h"
#include "HavokShapeClasses.h"
#include "../../Slayer/Engine/eGraphics/Helpers/Rnd3DPrim.h"
#ifdef _XBOX
inline hkMonitorStream& hkMonitorStream::getInstance() { return *hkMonitorStream__m_instance; }
#else
inline hkMonitorStream& hkMonitorStream::getInstance() { return *hkMonitorStream__m_instance.getData(); }
#endif
namespace physics
{
bool SaveWorldSnapshot(const char* filename, bool binary) // FUNCTION: SHH 0x10f87030 // FUNCTION: SHH360 0x829b7d08
{
	hkOstream out(filename);
	return hkpHavokSnapshot::save(TPhysicsManager::Instance()->GetWorld()->GetHavokWorld(), out.getStreamWriter(), binary, NULL, false);
}

TVisualDebugger::TVisualDebugger(hkpWorld* world) : m_world(world) // FUNCTION: SHH 0x10f87110 // FUNCTION: SHH360 0x829b9338
{
	Mem_PushCategory("Havok_VisualDebugger", MEMORYGROUP_PROGRAMMING);
	m_physicsContext = factory::InstantiateHavokClass<hkpPhysicsContext>();
	hkpPhysicsContext::registerAllPhysicsProcesses();
	m_physicsContext->addWorld(world);
	hkArray<hkProcessContext*> contexts;
	contexts.pushBack(m_physicsContext);
	hkMonitorStream::getInstance().resize(2 * 1024 * 1024);
	hkMonitorStream::getInstance().reset();
	m_debugger = factory::InstantiateHavokClass<hkVisualDebugger>(contexts);
	m_debugger->addDefaultProcess("Phantom");
	m_debugger->serve(25001);
	Mem_PopCategory("Havok_VisualDebugger");
}

void RenderShape(const TMatrix4& tm, const hkpShape* shape, const TRGBA& color, bool wireframe, bool drawOrigin);






































































TVisualDebugger::~TVisualDebugger() // FUNCTION: SHH 0x10f87250 // FUNCTION: SHH360 0x829b7da8
{

	if (m_debugger)
		m_debugger->removeReference();
	m_debugger = 0;


	if (m_physicsContext)
		m_physicsContext->removeReference();
	m_physicsContext = 0;


}


void TVisualDebugger::BeginFrame() // FUNCTION: SHH 0x10f872a0 // FUNCTION: SHH360 0x829b7e70
{
}

inline float ToSlayerScalar(float meters)
{
	static const float METER_TO_INCH = 39.37007874f;
	return meters * METER_TO_INCH;
}

void TVisualDebugger::EndFrame(float elapsed) // FUNCTION: SHH 0x10f872b0 // FUNCTION: SHH360 0x829b8818
{
	const TMatrix4& camMtx = TGO::GetCamera()->Mtx_GetWorld();
	hkVector4 from = ToHavokVector(camMtx.rl);
	hkVector4 to = ToHavokVector(camMtx.rl + camMtx.rz * ToSlayerScalar(50.0f));
	hkVector4 up;
	up.set(camMtx.ry.x, camMtx.ry.y, camMtx.ry.z);
	hkSingleton<hkDebugDisplay>::getInstance().updateCamera(from, to, up, 0.5f, 500.0f, 70.0f, "Slayer Camera");
	m_debugger->step(elapsed);
}
static const float RENDER_OFFSET = 0.125f;
void RenderShape(const TMatrix4& transform, const hkpShape* shape, const TRGBA& color, bool wireframe, bool ignoreZ) // FUNCTION: SHH 0x10f87410 // STUB: SHH360 0x829b9f60
{
	hkpShapeType type = shape->getType();
	switch (type)
	{
		case HK_SHAPE_LIST:
		{
			const hkpListShape* shapeList = static_cast<const hkpListShape*>(shape);
			for (int i = 0; i < shapeList->getNumChildShapes(); i++)
			{
				TRGBA RealColor = color;

				PHYSICS_CLASS PhysicsClass = static_cast<PHYSICS_CLASS>(hkpGroupFilter::getLayerFromFilterInfo(shapeList->m_childInfo[i].m_collisionFilterInfo));

				if (PhysicsClass == PHYSICS_CLASS_NONE)
					continue;
				else if (PhysicsClass == PHYSICS_CLASS_COMBATBOUND)
					RealColor.Set(1.0f, 0.5f, 0.2f, 0.5f);
				else if (PhysicsClass == PHYSICS_CLASS_DYNAMICBOUND)
					RealColor.Set(1.0f, 0.2f, 0.5f, 0.5f);

				RenderShape(transform, shapeList->getChildShapeInl(i), RealColor, wireframe, ignoreZ);
			}
			break;
		}
		case HK_SHAPE_TRANSFORM:
		{
			const hkpTransformShape* tmShape = static_cast<const hkpTransformShape*>(shape);
			TMatrix4 tm = ToSlayerTransform(tmShape->getTransform());
			tm = tm * transform;
			RenderShape(tm, tmShape->getChildShape(), color, wireframe, ignoreZ);
			break;
		}
		case HK_SHAPE_CONVEX_TRANSFORM:
		{
			const hkpConvexTransformShape* tmShape = static_cast<const hkpConvexTransformShape*>(shape);
			TMatrix4 tm = ToSlayerTransform(tmShape->getTransform());
			tm = tm * transform;
			RenderShape(tm, tmShape->getChildShape(), color, wireframe, ignoreZ);
			break;
		}
		case HK_SHAPE_CONVEX_TRANSLATE:
		{
			const hkpConvexTranslateShape* tmShape = static_cast<const hkpConvexTranslateShape*>(shape);
			TVector offset = ToSlayerVector(tmShape->getTranslation());
			TMatrix4 tm = transform;
			tm.rl = tm * offset;
			RenderShape(tm, tmShape->getChildShape(), color, wireframe, ignoreZ);
			break;
		}

		case HK_SHAPE_CYLINDER:
		{
			const hkpCylinderShape* cyl = static_cast<const hkpCylinderShape*>(shape);
			TVector ep1 = ToSlayerVector(cyl->getVertex(0));
			TVector ep2 = ToSlayerVector(cyl->getVertex(1));
			TVector wp1 = transform * ep1;
			TVector wp2 = transform * ep2;
			TVector direction = wp2 - wp1;
			TMatrix4 tm;
			tm.ry = direction;

			float height = tm.ry.Normalize();

			if (MAbs((tm.ry ^ g_vY)) > 0.98f)
				tm.rx = g_vZ % tm.ry;
			else
				tm.rx = g_vY % tm.ry;

			tm.rx.Normalize();
			tm.rz = tm.rx % tm.ry;
			tm.rl = wp1;
			TRnd3DPrim::Cylinder(tm, ToSlayerScalar(cyl->getCylinderRadius()) + RENDER_OFFSET, height + RENDER_OFFSET, color, 2, 8, wireframe, ignoreZ, -1);
			break;
		}
		case HK_SHAPE_SPHERE:
		{
			const hkpSphereShape* sphere = static_cast<const hkpSphereShape*>(shape);
			TRnd3DPrim::Sphere(transform.rl, ToSlayerScalar(sphere->getRadius()), color, 6, 6, wireframe, ignoreZ, -1);
			break;
		}
		case HK_SHAPE_BOX:
		{
			const hkpBoxShape* box = static_cast<const hkpBoxShape*>(shape);
			TVector extents = ToSlayerVector(box->getHalfExtents()) * 2.0f;
			TRnd3DPrim::Box(transform, extents.x, extents.y, extents.z, color, wireframe, ignoreZ, -1);
			break;
		}


		case HK_SHAPE_CAPSULE:
		{
			const hkpCapsuleShape* cap = static_cast<const hkpCapsuleShape*>(shape);
			TMatrix4 tm(true);
			TVector ep1 = ToSlayerVector(cap->getVertex(0));
			TVector ep2 = ToSlayerVector(cap->getVertex(1));
			TVector wp1 = transform * ep1;
			TVector wp2 = transform * ep2;
			TRnd3DPrim::Sphere(wp1, ToSlayerScalar(cap->getRadius()), color, 6, 6, wireframe, ignoreZ, -1);
			TRnd3DPrim::Sphere(wp2, ToSlayerScalar(cap->getRadius()), color, 6, 6, wireframe, ignoreZ, -1);

			TVector direction = wp2 - wp1;
			float height = direction.Normalize();
			tm.ry = direction;

			tm.ry.Normalize();

			if (MAbs((tm.ry ^ g_vY)) > 0.98f)
				tm.rx = g_vZ % tm.ry;
			else
				tm.rx = g_vY % tm.ry;

			tm.rx.Normalize();
			tm.rz = tm.rx % tm.ry;
			tm.rl = wp1;

			TRnd3DPrim::Cylinder(tm, ToSlayerScalar(cap->getRadius()) + RENDER_OFFSET, height, color, 2, 8, wireframe, ignoreZ, -1);
			break;
		}
		case HK_SHAPE_MOPP:
		{
			const hkpMoppBvTreeShape* hull = static_cast<const hkpMoppBvTreeShape*>(shape);
			const hkpShapeCollection* pShapeCollection = hull->getShapeCollection();

			__declspec(align(16)) hkpShapeContainer::ShapeBuffer TempBuffer;

			hkpShapeKey ShapeKey = pShapeCollection->getFirstKey();
			while (ShapeKey != HK_INVALID_SHAPE_KEY)
			{
				const hkpShape* pShape = pShapeCollection->getChildShape(ShapeKey, TempBuffer);
				RenderShape(transform, pShape, color, wireframe, ignoreZ);
				ShapeKey = pShapeCollection->getNextKey(ShapeKey);
			}
			break;
		}
		case HK_SHAPE_CONVEX_VERTICES:
		{
			const hkpConvexVerticesShape* hull = static_cast<const hkpConvexVerticesShape*>(shape);
			hkArray<hkVector4> verts;
			hull->getOriginalVertices(verts);
			static TArray<TVector> lineList;
			lineList.Clear();
			for (int i = 1; i < verts.getSize(); i++)
			{
				lineList.Add(ToSlayerVector(verts[i - 1]));
				lineList.Add(ToSlayerVector(verts[i]));
			}
			TRnd3DPrim::List(transform, lineList, CONTEXTPRIM_VERTLIST, color, 1.0f, ignoreZ, -1);
			break;
		}
		case HK_SHAPE_TRIANGLE_COLLECTION:
		{
			hkTransform tm;
			tm.setIdentity();
			hkAabb aabb;
			shape->getAabb(tm, 0.0f, aabb);
			aabb.m_max.sub4(aabb.m_min); // the original subtracts m_min twice: hkDims below is max - 2 * min
			hkVector4 hkDims;
			hkDims.setSub4(aabb.m_max, aabb.m_min);
			TVector dims = ToSlayerVector(hkDims);
			TRnd3DPrim::Box(transform, dims.x, dims.y, dims.z, color, wireframe, ignoreZ, -1);
			TRnd3DPrim::Matrix(transform, 12.0f, 0.5f);












			break;
		}
		default:
			TRnd3DPrim::Matrix(transform, 12.0f, 1.0f);
			break;
	}

}


void TVisualDebugger::RenderCtrlF1Style() // FUNCTION: SHH 0x10f88720 // FUNCTION: SHH360 0x829badf0
{
	const TMatrix4& cameraMatrix = TGO::GetCamera()->Mtx_GetWorld();

	for (const TEntityNode<TObjectInterface>* pRBListNode = Instance()->GetEntityList().GetNext(); pRBListNode != 0; pRBListNode = pRBListNode->GetNext())
	{
		const TObjectInterface* pObjectInterface = pRBListNode->GetEntityNodeData();

		for (int i = 0, Count = pObjectInterface->GetRigidBodies().Length(); i < Count; ++i)
		{
			const TRigidBody* pRigidBody = pObjectInterface->GetRigidBodies()[i];

			if (!pRigidBody->IsEnabled())
				continue;

			if (!pRigidBody->GetRigidBody() || !pRigidBody->GetOwner() || !pRigidBody->GetRigidBody()->getWorld())
				continue;

			float DistanceSquared = (cameraMatrix.rl - ToSlayerVector(pRigidBody->GetRigidBody()->getPosition())).LengthSquared();
			if (DistanceSquared > IStandard->base.pIF->pDynamicParams->watchRange * IStandard->base.pIF->pDynamicParams->watchRange)
				continue;

			PHYSICS_CLASS PhysClass = static_cast<PHYSICS_CLASS>(hkpGroupFilter::getLayerFromFilterInfo(pRigidBody->GetPhysClass()));
			if (PhysClass != PHYSICS_CLASS_DEFENSIVECAPSULE && PhysClass != PHYSICS_CLASS_RAGDOLL)
				continue;

			TRGBA color(1.0f, 1.0f, 0.1f, 0.1f);
			if (!pRigidBody->GetRigidBody()->isActive())
			{
				color.r = 0.1f;
				color.g = 1.0f;
				color.b = 0.1f;
				color.a = 1.0f;
			}

			if (PhysClass == PHYSICS_CLASS_DEFENSIVECAPSULE)
			{
				if (!IStandard->base.pIF->pDynamicParams->bDrawHavokCapsules)
					continue;
				color.r = 0.1f;
				color.g = 0.1f;
				color.b = 0.9f;
				color.a = 1.0f;
			}

			if (PhysClass == PHYSICS_CLASS_RAGDOLL)
			{
				if (!IStandard->base.pIF->pDynamicParams->bDrawHavokRagdoll)
					continue;
			}

			RenderShape(pRigidBody->GetWorldTransform(), pRigidBody->GetShape(), color, true, true);
		}
	}

	for (const TEntityNode<TCharacterProxy>* pCPListNode = TPhysicsManager::Instance()->GetProxyList().GetNext(); pCPListNode != 0; pCPListNode = pCPListNode->GetNext())
	{
		const TCharacterProxy* pCharacterProxy = pCPListNode->GetEntityNodeData();

		TRGBA outlineColor(1.0f, 0.5f, 0.5f, 0.2f);
		TMatrix4 tm(true);
		tm.rl = pCharacterProxy->GetSlayerPosition();

		if (pCharacterProxy->GetProxyShape())
		{
			float DistanceSquared = (cameraMatrix.rl - tm.rl).LengthSquared();
			if (DistanceSquared > IStandard->base.pIF->pDynamicParams->watchRange * IStandard->base.pIF->pDynamicParams->watchRange)
				continue;

			RenderShape(tm, pCharacterProxy->GetProxyShape(), outlineColor, true, false);
		}
	}
}


void TVisualDebugger::Render(int flags) // FUNCTION: SHH 0x10f88d00 // FUNCTION: SHH360 0x829bb828
{
	if (!flags)
	{
		RenderCtrlF1Style();
		return;
	}

	static TArray<TRenderPrim> renderList;
	renderList.Clear();
	const TMatrix4& cameraMatrix = TGO::GetCamera()->Mtx_GetWorld();
	THash<TCollisionRep*>& instanceTable = TPhysicsManager::Instance()->GetInstanceTable();
	THash<TCollisionRep*>::iterator it;
	for (it = instanceTable.begin(); it != instanceTable.end(); ++it)
	{
		TCollisionRep* rep = it.second();

		if (!rep->IsEnabled())
			continue;

		TRigidBody* rb = rtti_cast<TRigidBody>(rep);

		if (rb)
		{
			PHYSICS_CLASS physClass = static_cast<PHYSICS_CLASS>(hkpGroupFilter::getLayerFromFilterInfo(rb->GetPhysClass()));

			bool bRender = false;

			if (physClass == PHYSICS_CLASS_DEFENSIVECAPSULE)
				continue;

			if (physClass == PHYSICS_CLASS_RAGDOLL)
				continue;

			if ((flags & 8) > 0 && rb->GetShape()->getType() == HK_SHAPE_MOPP)
				bRender = true;
			else if ((flags & 4) > 0 && !rb->GetRigidBody()->isFixed())
				bRender = true;
			else if ((flags & 2) > 0 && rb->GetRigidBody()->isFixed())
				bRender = true;

			if (bRender)
			{
				TRenderPrim prim;
				prim.m_rep = rep;

				TMatrix4 transform = ToSlayerTransform(rb->GetRigidBody()->getTransform());

				float DistanceSquared = (cameraMatrix.rl - transform.rl).LengthSquared();
				if (DistanceSquared > IStandard->base.pIF->pDynamicParams->watchRange * IStandard->base.pIF->pDynamicParams->watchRange)
					continue;

				prim.m_distFromCamera = (transform.rl - cameraMatrix.rl) ^ cameraMatrix.rz;
				renderList.Add(prim);
			}
		}
		else
		{
			TPhantom* phantom = rtti_cast<TPhantom>(rep);

			if (phantom)
			{
				bool bRender = false;

				if ((flags & 1) > 0)
					bRender = true;

				if (bRender)
				{
					TRenderPrim prim;
					prim.m_rep = rep;

					TMatrix4 transform = ToSlayerTransform(phantom->GetPhantom()->getTransform());

					float DistanceSquared = (cameraMatrix.rl - transform.rl).LengthSquared();
					if (DistanceSquared > IStandard->base.pIF->pDynamicParams->watchRange * IStandard->base.pIF->pDynamicParams->watchRange)
						continue;

					prim.m_distFromCamera = (transform.rl - cameraMatrix.rl) ^ cameraMatrix.rz;
					renderList.Add(prim);
				}
			}
		}
	}

	for (int i = 0; i < renderList.Length() - 1; ++i)
	{
		for (int j = i + 1; j < renderList.Length(); ++j)
		{
			if (renderList[i].m_distFromCamera < renderList[j].m_distFromCamera)
			{
				TRenderPrim temp = renderList[i];
				renderList[i] = renderList[j];
				renderList[j] = temp;
			}
		}
	}

	for (int i = 0; i < renderList.Length(); ++i)
	{
		unsigned int hash = reinterpret_cast<unsigned int>(renderList[i].m_rep);
		float r = (hash & 0x3c00) * 0.00000651f;
		float g = (hash & 0x3ff) * 0.0009775f;
		float b = (hash & 0xffc000) * 0.0000000597f;
		TRGBA fillColor(0.15f, r, g, b);
		TRGBA outlineColor(1.0f, r, g, b);

		const TRigidBody* rb = rtti_cast<const TRigidBody>(renderList[i].m_rep);
		if (rb)
		{
			if (!rb->IsEnabled())
				continue;

			if (!rb->IsActive())
			{
				fillColor = TRGBA(0.15f, 0.3f, 0.3f, 0.3f);
				outlineColor = fillColor;
				outlineColor.a = 0.5f;
			}

			RenderShape(rb->GetWorldTransform(), rb->GetShape(), fillColor, false, false);
		}
		else
		{
			const TPhantom* phantom = rtti_cast<const TPhantom>(renderList[i].m_rep);
			if (phantom)
			{
				TMatrix4 tm = ToSlayerTransform(phantom->GetPhantom()->getTransform());
				tm.rl += *tm.Get_Matrix3() * phantom->GetProps().m_offset;
				fillColor.Set(0.3f, 1.0f, 0.5f, 0.25f);
				outlineColor.Set(1.0f, 1.0f, 0.5f, 0.25f);
				RenderShape(tm, phantom->GetShape(), fillColor, false, false);
			}
		}
	}
}


































































void PrintMonitors(hkMonitorStreamAnalyzer::Node* node, int depth, hkMonitorStreamAnalyzer::Node* activeNode, TVector2& offset, const TRectangle& rect, const TVector2& textExtent, void* hDbgWnd) // FUNCTION: SHH 0x10f89d20 // FUNCTION: SHH360 0x829b8980
{
	if (depth != 0)
	{
		bool isActive = (activeNode == node);
		TString line;
		line.Append(isActive ? '>' : ' ');
		for (int i = 0; i < depth; ++i)
		{
			line.Append(' ');
		}
		if (node->m_children.getSize() > 0)
		{
			line.Append((node->m_userFlags & 1) ? '-' : '+');
		}
		else
		{
			line.Append(' ');
		}
		int count = node->m_count[0];
		line.Append(TString("%-12s(%4i): ", node->m_name, count));
		line.Append(TString("%-6.3f", node->m_value[0]));
		IStandard->base.pIF->lpConsole->DrawDebugString(hDbgWnd, *line, offset,
			isActive ? TColor(255, 255, 255, 0) : TColor(255, 255, 255, 255), DBGALIGN_LEFT);
		offset.y += textExtent.y;
	}
	if (node->m_userFlags & 1)
	{
		for (int i = 0; i < node->m_children.getSize(); ++i)
		{
			PrintMonitors(node->m_children[i], depth + 1, activeNode, offset, rect, textExtent, hDbgWnd);
		}
	}
}

bool CheckMonitorStream() // FUNCTION: SHH 0x10f89f70 // FUNCTION: SHH360 0x829b8b80
{
	static bool monitorStreamResized = false;
	if (!monitorStreamResized)
	{
		hkMonitorStream& stream = hkMonitorStream::getInstance();
		enum { MonitorBufferSize = 2 * 1024 * 1024 };
		const int bufferSize = stream.getCapacity() - stream.getStart();
		if (bufferSize < MonitorBufferSize)
			stream.resize(MonitorBufferSize);
		stream.reset();
		monitorStreamResized = true;
	}
	return true;
}














TConsoleDebugDisplayHavokPerf::TConsoleDebugDisplayHavokPerf() // FUNCTION: SHH 0x10f89fe0 // FUNCTION: SHH360 0x829b7e78
	: m_statsTree(0), m_activeNode(0)
{
}

void TConsoleDebugDisplayHavokPerf::Show() // FUNCTION: SHH 0x10f8a060 // FUNCTION: SHH360 0x829b8d80
{

	if (!TGO::FullFrameHasElapsed() || !CheckMonitorStream())
		static_cast<TConsoleWindow*>(m_hDbgWnd)->SetVisible(false);

}


void TConsoleDebugDisplayHavokPerf::Hide() // FUNCTION: SHH 0x10f8a0a0 // FUNCTION: SHH360 0x829b7ed8
{
}

void PrintMonitors(hkMonitorStreamAnalyzer::Node* node, int depth, hkMonitorStreamAnalyzer::Node* activeNode, TVector2& offset, const TRectangle& rect, const TVector2& textExtent, void* hDbgWnd);

void TConsoleDebugDisplayHavokPerf::DrawDebugInfo(const TRectangle& rect, const TVector2& textExtent) // FUNCTION: SHH 0x10f8a0b0 // STUB: SHH360 0x829bb1d0
{
	hkMonitorStreamFrameInfo frameInfo;
	frameInfo.m_indexOfTimer0 = 0;
	frameInfo.m_indexOfTimer1 = -1;
	frameInfo.m_timerFactor0 = static_cast<float>(1000.0 / hkStopwatch::getTicksPerSecond());
	frameInfo.m_timerFactor1 = 1.0f;
	frameInfo.m_absoluteTimeCounter = hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_0;

	char* frameStart = hkMonitorStream::getInstance().getStart();
	char* frameEnd = hkMonitorStream::getInstance().getEnd();

	if (!m_statsTree)
	{
		hkObjectArray<hkString> streamNames;
		streamNames.pushBack("Main");
		m_statsTree = hkMonitorStreamAnalyzer::makeStatisticsTreeForSingleFrame(frameStart, frameEnd, frameInfo, "/", true);
		m_activeNode = 0;
	}
	else
	{
		hkMonitorStreamAnalyzer::Node* currentTree = hkMonitorStreamAnalyzer::makeStatisticsTreeForSingleFrame(frameStart, frameEnd, frameInfo, "/", true);
		hkMonitorStreamAnalyzer::mergeTreesForCombinedThreadSummary(m_statsTree, currentTree, 0, 0, 0.8f);
		delete currentTree;
	}

	hkMonitorStream::getInstance().reset();

	if (!m_activeNode && m_statsTree && m_statsTree->m_children.getSize() > 0)
	{
		m_statsTree->m_userFlags |= 1;
		m_activeNode = m_statsTree->m_children[0];
	}

	hkMonitorStreamAnalyzer::CursorKeys keys;
	keys.m_upPressed = IStandard->base.pIF->pInput->DebugKeyState(0xc8) == 1;
	keys.m_downPressed = IStandard->base.pIF->pInput->DebugKeyState(0xd0) == 1;
	keys.m_leftPressed = IStandard->base.pIF->pInput->DebugKeyState(0xcb) == 1;
	keys.m_rightPressed = IStandard->base.pIF->pInput->DebugKeyState(0xcd) == 1;

	m_activeNode = hkMonitorStreamAnalyzer::navigateMonitors(keys, m_activeNode);

	TVector2 offset;
	offset.x = 0.0f;
	offset.y = 0.0f;
	PrintMonitors(m_statsTree, 0, m_activeNode, offset, rect, textExtent, m_hDbgWnd);
}



























































void CreateMemorySnapshot() // FUNCTION: SHH 0x10f8a610 // FUNCTION: SHH360 0x829b8de0
{
	TString outputName("physicsmem_%s.txt", IStandard->base.pIF->pStaticParams->strLevelName.GetBufPtr());
	hkOstream ostr(outputName.GetBufPtr());
	hkMemory::getInstance().printStatistics(&ostr);
}


TConsoleDebugDisplay* CreatePerformanceDebugDisplay() // FUNCTION: SHH 0x10f8a6c0 // FUNCTION: SHH360 0x829b7f80
{
	return new TConsoleDebugDisplayHavokPerf;
}

// FUNCTION: SHH 0x10f8b900 ??_ETConsoleDebugDisplayHavokPerf@physics@@UAEPAXI@Z // FUNCTION: SHH360 0x829b8d38


TConsoleDebugDisplay* CreateMemoryDebugDisplay() // FUNCTION: SHH 0x10f8a730 // FUNCTION: SHH360 0x829b8000
{
	return 0;
}

}


// FUNCTION: SHH 0x10f8b5b0 ?ToSlayerTransform@physics@@YA?AUTMatrix4@@ABVhkTransform@@@Z // FUNCTION: SHH360 0x829b8770

// FUNCTION: SHH 0x10f8bac0 ??0iterator@?$THash@PAUTCollisionRep@physics@@@@QAE@PBU1@@Z // Verify the iterator constructor and post-increment referent. // FUNCTION: SHH360 0x829b9480
template THash<physics::TCollisionRep*>::iterator::iterator(const THash<physics::TCollisionRep*>*);
// FUNCTION: SHH 0x10f8bb10 ??Eiterator@?$THash@PAUTCollisionRep@physics@@@@QAEAAU01@XZ // FUNCTION: SHH360 0x829b8048
// FUNCTION: SHH 0x10f8bbe0 ??Eiterator@?$THash@PAUTCollisionRep@physics@@@@QAE?AU01@H@Z // FUNCTION: SHH360 0x829b8e58

template THash<physics::TCollisionRep*>::iterator& THash<physics::TCollisionRep*>::iterator::operator++();
template THash<physics::TCollisionRep*>::iterator THash<physics::TCollisionRep*>::iterator::operator++(int);

// FUNCTION: SHH 0x10f8bfb0 ??1?$TArray@UTRenderPrim@physics@@@@UAE@XZ // FUNCTION: SHH360 0x829b94f8
template TArray<physics::TRenderPrim>::~TArray();
// FUNCTION: SHH 0x10f8c0c0 ?Clear@?$TArray@UTRenderPrim@physics@@@@QAEXXZ // FUNCTION: SHH360 0x829b9570
template void TArray<physics::TRenderPrim>::Clear();
// FUNCTION: SHH 0x10f8c160 ?OnHeapSwitch@?$TArray@UTRenderPrim@physics@@@@UAEXXZ // FUNCTION: SHH360 0x829b8370
template void TArray<physics::TRenderPrim>::OnHeapSwitch();
// FUNCTION: SHH 0x10f8c1a0 ?OnHeapReset@?$TArray@UTRenderPrim@physics@@@@UAEXXZ // FUNCTION: SHH360 0x829b95b8
template void TArray<physics::TRenderPrim>::OnHeapReset();
// FUNCTION: SHH 0x10f8c280 ?Add@?$TArray@UTRenderPrim@physics@@@@QAEHABUTRenderPrim@physics@@@Z // FUNCTION: SHH360 0x829bb748
template int TArray<physics::TRenderPrim>::Add(physics::TRenderPrim const&);
// FUNCTION: SHH 0x10f8c8e0 ?At@?$TArray@UTRenderPrim@physics@@@@QAEAAUTRenderPrim@physics@@H@Z // FUNCTION: SHH360 0x829b8440
template physics::TRenderPrim& TArray<physics::TRenderPrim>::At(int);
// FUNCTION: SHH 0x10f8c9d0 ?Expand@?$TArray@UTRenderPrim@physics@@@@AAEXH@Z // FUNCTION: SHH360 0x829b9eb8
template void TArray<physics::TRenderPrim>::Expand(int);
// FUNCTION: SHH 0x10f8ca70 ?MoveToNewBuffer@?$TArray@UTRenderPrim@physics@@@@AAEXXZ // FUNCTION: SHH360 0x829b9908
template void TArray<physics::TRenderPrim>::MoveToNewBuffer();
// FUNCTION: SHH 0x10f8cd90 ?SetAllocLength@?$TArray@UTRenderPrim@physics@@@@QAEXH@Z // FUNCTION: SHH360 0x829b9b38
template void TArray<physics::TRenderPrim>::SetAllocLength(int);
// FUNCTION: SHH 0x10f8cfd0 ?Allocate@?$TArray@UTRenderPrim@physics@@@@CAPAUTRenderPrim@physics@@H@Z // FUNCTION: SHH360 0x829b8530
template physics::TRenderPrim* TArray<physics::TRenderPrim>::Allocate(int);
// FUNCTION: SHH 0x10f8d0b0 ?Erase@?$TArray@UTRenderPrim@physics@@@@QAEXPAUTRenderPrim@physics@@0@Z // FUNCTION: SHH360 0x829b90a0
template void TArray<physics::TRenderPrim>::Erase(physics::TRenderPrim*, physics::TRenderPrim*);
// FUNCTION: SHH 0x10f8c700 ??_G?$TArray@UTRenderPrim@physics@@@@UAEPAXI@Z // FUNCTION: SHH360 0x829b9638

// FUNCTION: SHH 0x10f8c3f0 ??$rtti_cast@$$CBUTPhantom@physics@@@@YAPBUTPhantom@physics@@PBUTRTTI@@@Z // FUNCTION: SHH360 0x829b8f80
template const physics::TPhantom* rtti_cast<const physics::TPhantom>(const TRTTI*);

// FUNCTION: SHH 0x10f8b500 ?sub4@hkVector4@@QAEXABV1@@Z // FUNCTION: SHH360 0x829b7b38







class hkProcessContext;

inline hkString::hkString(const char* s) // FUNCTION: SHH 0x10f8b950 // STUB: SHH360 0x829b9250
{
	if (s)
	{
		setLength(strLen(s));
		memCpy(m_string.begin(), s, m_string.getSize());
	}
	else
	{
		setLength(0);
		m_string[0] = 0;
	}
}

inline hkString::~hkString() // FUNCTION: SHH 0x10f8ba40 // FUNCTION: SHH360 0x829b9308
{
}

// FUNCTION: SHH 0x10f8bda0 // InstantiateHavokClass<hkpPhysicsContext> // FUNCTION: SHH360 0x829b8280
// FUNCTION: SHH 0x10f8be50 // hkpPhysicsContext::operator delete
// FUNCTION: SHH 0x10f8bea0 // InstantiateHavokClass<hkVisualDebugger, hkArray<hkProcessContext*>> // FUNCTION: SHH360 0x829b82c0
// FUNCTION: SHH 0x10f8bf60 // hkVisualDebugger::operator delete
// FUNCTION: SHH 0x10f8bc50 ??1?$hkArray@D@@QAE@XZ // FUNCTION: SHH360 0x829b8ea8
template hkArray<char>::~hkArray();
// FUNCTION: SHH 0x10f8bc70 ?setSize@?$hkArray@D@@QAEXH@Z // FUNCTION: SHH360 0x829b8198
template void hkArray<char>::setSize(int);
// FUNCTION: SHH 0x10f8bcf0 ??1?$hkArray@VhkVector4@@@@QAE@XZ // FUNCTION: SHH360 0x829b94c8
template hkArray<hkVector4>::~hkArray();
// FUNCTION: SHH 0x10f8bd10 ??1?$hkArray@PAVhkProcessContext@@@@QAE@XZ // FUNCTION: SHH360 0x829b8ed8
template hkArray<hkProcessContext*>::~hkArray();
// FUNCTION: SHH 0x10f8bd30 ?pushBack@?$hkArray@PAVhkProcessContext@@@@QAEXABQAVhkProcessContext@@@Z // FUNCTION: SHH360 0x829b8f08
template void hkArray<hkProcessContext*>::pushBack(hkProcessContext* const&);
// FUNCTION: SHH 0x10f8c7a0 ?releaseMemory@?$hkArray@D@@IAEXXZ // FUNCTION: SHH360 0x829b83a8
template void hkArray<char>::releaseMemory();
// FUNCTION: SHH 0x10f8c800 ?releaseMemory@?$hkArray@VhkVector4@@@@IAEXXZ // FUNCTION: SHH360 0x829b8ff0
template void hkArray<hkVector4>::releaseMemory();
// FUNCTION: SHH 0x10f8c870 ?releaseMemory@?$hkArray@PAVhkProcessContext@@@@IAEXXZ // FUNCTION: SHH360 0x829b83e8
template void hkArray<hkProcessContext*>::releaseMemory();

inline hkString::hkString(const hkString& other) // FUNCTION: SHH 0x10f8c630 // FUNCTION: SHH360 0x829b91e8
{
	setLength(other.getLength());
	memCpy(m_string.begin(), other.m_string.begin(), other.m_string.getSize());
}

// FUNCTION: SHH 0x10f8cd70 ??1?$hkArray@VhkString@@@@QAE@XZ // FUNCTION: SHH360 0x829b9028
template hkArray<hkString>::~hkArray();
// FUNCTION: SHH 0x10f8d040 ?releaseMemory@?$hkArray@VhkString@@@@IAEXXZ // FUNCTION: SHH360 0x829b85b8
template void hkArray<hkString>::releaseMemory();
// FUNCTION: SHH 0x10f8d1c0 ?swap@?$hkArray@VhkString@@@@QAEXAAV1@@Z // FUNCTION: SHH360 0x829b85f8
template void hkArray<hkString>::swap(hkArray<hkString>&);
// FUNCTION: SHH 0x10f8ba60 ??_GNode@hkMonitorStreamAnalyzer@@QAEPAXI@Z // FUNCTION: SHH360 0x829b7ee0
// FUNCTION: SHH 0x10f8c740 ??_GhkString@@QAEPAXI@Z // FUNCTION: SHH360 0x829b9688
// FUNCTION: SHH 0x10f8c620 ??3hkString@@SAXPAX0@Z
// FUNCTION: SHH 0x10f8c460 ??1?$hkObjectArray@VhkString@@@@QAE@XZ // FUNCTION: SHH360 0x829b9860
// FUNCTION: SHH 0x10f8cb50 ?reserve@?$hkObjectArray@VhkString@@@@QAEXH@Z // STUB: SHH360 0x829b99c0
// FUNCTION: SHH 0x10f8d020 ?swap@?$hkObjectArray@VhkString@@@@QAEXAAV1@@Z // FUNCTION: SHH360 0x829b9068
// FUNCTION: SHH 0x10f8c500 ?pushBack@?$hkObjectArray@VhkString@@@@QAEXABVhkString@@@Z // STUB: SHH360 0x829b9cb8

// Inline and compiler-generated functions emitted by this object.
// FUNCTION: SHH360 0x829b7b28 ??0hkBool@@QAA@XZ
// FUNCTION: SHH360 0x829b7b30 ?getStreamWriter@hkOstream@@QAAPAVhkStreamWriter@@XZ
// FUNCTION: SHH360 0x829b7b50 ?getColumn@hkTransform@@QBAABVhkVector4@@H@Z
// FUNCTION: SHH360 0x829b7b60 ?getTranslation@hkTransform@@QBAABVhkVector4@@XZ
// FUNCTION: SHH360 0x829b7b68 ??2hkString@@SAPAXIPAX@Z
// FUNCTION: SHH360 0x829b7b70 ?getInstance@hkMemory@@SAAAV1@XZ
// FUNCTION: SHH360 0x829b7be8 ?getPosition@hkpRigidBody@@QBAABVhkVector4@@XZ
// FUNCTION: SHH360 0x829b7bf0 ?getTransform@hkpShapePhantom@@QBAABVhkTransform@@XZ
// FUNCTION: SHH360 0x829b7bf8 ?getHalfExtents@hkpBoxShape@@QBAABVhkVector4@@XZ
// FUNCTION: SHH360 0x829b7c00 ?getChildShape@hkpTransformShape@@QBAPBVhkpShape@@XZ
// FUNCTION: SHH360 0x829b7c08 ?getTransform@hkpTransformShape@@QBAABVhkTransform@@XZ
// FUNCTION: SHH360 0x829b7c10 ?getChildShape@hkpConvexTranslateShape@@QBAPBVhkpConvexShape@@XZ
// FUNCTION: SHH360 0x829b7c18 ?getTranslation@hkpConvexTranslateShape@@QBAABVhkVector4@@XZ
// FUNCTION: SHH360 0x829b7c20 ?getChildShape@hkpConvexTransformShape@@QBAPBVhkpConvexShape@@XZ
// FUNCTION: SHH360 0x829b7c28 ?getTransform@hkpConvexTransformShape@@QBAABVhkTransform@@XZ
// FUNCTION: SHH360 0x829b7c30 ?getLayerFromFilterInfo@hkpGroupFilter@@SAHI@Z
// FUNCTION: SHH360 0x829b7cc8 ?GetRigidBodies@TObjectInterface@physics@@QBAABU?$TArray@PAUTRigidBody@physics@@@@XZ
// FUNCTION: SHH360 0x829b7cd0 ?GetEntityList@TPhysicsManager@physics@@QBAABU?$TEntityNode@UTObjectInterface@physics@@@@XZ
// FUNCTION: SHH360 0x829b7cd8 ?GetProxyList@TPhysicsManager@physics@@QBAABU?$TEntityNode@UTCharacterProxy@physics@@@@XZ
// FUNCTION: SHH360 0x829b7ce0 ?GetInstanceTable@TPhysicsManager@physics@@QAAAAU?$THash@PAUTCollisionRep@physics@@@@XZ
// FUNCTION: SHH360 0x829b7ce8 ?GetProps@TPhantom@physics@@QBAABUTPhantomProps@2@XZ
// FUNCTION: SHH360 0x829b7cf0 ?GetShape@TPhantom@physics@@QBAPAVhkpShape@@XZ
// FUNCTION: SHH360 0x829b7cf8 ?GetListShape@TBoundShapeManager@physics@@IBAPAVhkpShape@@XZ
// FUNCTION: SHH360 0x829b7ea8 ?GetRTTIName@TConsoleDebugDisplayHavokPerf@physics@@SAPBDXZ
// FUNCTION: SHH360 0x829b7ec8 ??1TConsoleDebugDisplayHavokPerf@physics@@UAA@XZ
// FUNCTION: SHH360 0x829b7f78 ??0CursorKeys@hkMonitorStreamAnalyzer@@QAA@XZ
// FUNCTION: SHH360 0x829b8018 ?GetNext@?$TEntityNode@UTObjectInterface@physics@@@@QBAPAU1@XZ
// FUNCTION: SHH360 0x829b8020 ?GetEntityNodeData@?$TEntityNode@UTObjectInterface@physics@@@@QBAPAUTObjectInterface@physics@@XZ
// FUNCTION: SHH360 0x829b8028 ?GetNext@?$TEntityNode@UTCharacterProxy@physics@@@@QBAPAU1@XZ
// FUNCTION: SHH360 0x829b8030 ?GetEntityNodeData@?$TEntityNode@UTCharacterProxy@physics@@@@QBAPAUTCharacterProxy@physics@@XZ
// FUNCTION: SHH360 0x829b8038 ?second@iterator@?$THash@PAUTCollisionRep@physics@@@@QBAAAPAUTCollisionRep@physics@@XZ
// FUNCTION: SHH360 0x829b80d8 ??9iterator@?$THash@PAUTCollisionRep@physics@@@@QBA_NU01@@Z
// FUNCTION: SHH360 0x829b8108 ??0iterator@?$THash@PAUTCollisionRep@physics@@@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x829b8128 ??0?$hkArray@D@@QAA@XZ
// FUNCTION: SHH360 0x829b8140 ??A?$hkArray@D@@QAAAADH@Z
// FUNCTION: SHH360 0x829b8150 ?getSize@?$hkArray@D@@QBAHXZ
// FUNCTION: SHH360 0x829b8158 ?getCapacity@?$hkArray@D@@QBAHXZ
// FUNCTION: SHH360 0x829b8168 ?reserve@?$hkArray@D@@QAAXH@Z
// FUNCTION: SHH360 0x829b8200 ?begin@?$hkArray@D@@QBAPBDXZ
// FUNCTION: SHH360 0x829b8208 ?begin@?$hkArray@D@@QAAPADXZ
// FUNCTION: SHH360 0x829b8210 ??A?$hkArray@PAUNode@hkMonitorStreamAnalyzer@@@@QAAAAPAUNode@hkMonitorStreamAnalyzer@@H@Z
// FUNCTION: SHH360 0x829b8220 ?getSize@?$hkArray@PAUNode@hkMonitorStreamAnalyzer@@@@QBAHXZ
// FUNCTION: SHH360 0x829b8228 ??0?$hkArray@VhkVector4@@@@QAA@XZ
// FUNCTION: SHH360 0x829b8240 ??A?$hkArray@VhkVector4@@@@QAAAAVhkVector4@@H@Z
// FUNCTION: SHH360 0x829b8250 ?getSize@?$hkArray@VhkVector4@@@@QBAHXZ
// FUNCTION: SHH360 0x829b8258 ??A?$hkArray@UChildInfo@hkpListShape@@@@QBAABUChildInfo@hkpListShape@@H@Z
// FUNCTION: SHH360 0x829b8268 ??0?$hkArray@PAVhkProcessContext@@@@QAA@XZ
// FUNCTION: SHH360 0x829b8318 ??0?$TArray@UTRenderPrim@physics@@@@QAA@XZ
// FUNCTION: SHH360 0x829b8390 ?Length@?$TArray@UTRenderPrim@physics@@@@QBAHXZ
// FUNCTION: SHH360 0x829b8398 ?IsPtrType@?$type_utils@UTRenderPrim@physics@@@@SA_NXZ
// FUNCTION: SHH360 0x829b83a0 ?IsInGlobalHeap@?$type_utils@UTRenderPrim@physics@@@@SA_NABUTRenderPrim@physics@@@Z
// FUNCTION: SHH360 0x829b83d8 ?getCapacity@?$hkArray@PAVhkProcessContext@@@@QBAHXZ
// FUNCTION: SHH360 0x829b8418 ?Begin@?$TArray@UTRenderPrim@physics@@@@QAAPAUTRenderPrim@physics@@XZ
// FUNCTION: SHH360 0x829b8420 ?End@?$TArray@UTRenderPrim@physics@@@@QAAPAUTRenderPrim@physics@@XZ
// FUNCTION: SHH360 0x829b84d0 ??0?$hkArray@VhkString@@@@QAA@XZ
// FUNCTION: SHH360 0x829b84e8 ??A?$hkArray@VhkString@@@@QAAAAVhkString@@H@Z
// FUNCTION: SHH360 0x829b8500 ?getSize@?$hkArray@VhkString@@@@QBAHXZ
// FUNCTION: SHH360 0x829b8508 ?getCapacity@?$hkArray@VhkString@@@@QBAHXZ
// FUNCTION: SHH360 0x829b8518 ?setSizeUnchecked@?$hkArray@VhkString@@@@QAAXH@Z
// FUNCTION: SHH360 0x829b8520 ?getCapacity@?$hkArray@VhkVector4@@@@QBAHXZ
// FUNCTION: SHH360 0x829b8560 ??$DestroyOpt@PAUTRenderPrim@physics@@@detail@opt@@YAXPAUTRenderPrim@physics@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829b8580 ?reserve@?$hkArray@VhkString@@@@QAAXH@Z
// FUNCTION: SHH360 0x829b85b0 ?begin@?$hkArray@VhkString@@@@QAAPAVhkString@@XZ
// FUNCTION: SHH360 0x829b8630 ??$placement_new@UTRenderPrim@physics@@U12@@@YAPAUTRenderPrim@physics@@PAXABU01@@Z
// FUNCTION: SHH360 0x829b86b0 ?getLength@hkString@@QBAHXZ
// FUNCTION: SHH360 0x829b86c8 ?setLength@hkString@@AAAXH@Z
// FUNCTION: SHH360 0x829b8730 ?getStart@hkMonitorStream@@QAAPADXZ
// FUNCTION: SHH360 0x829b8738 ?getEnd@hkMonitorStream@@QAAPADXZ
// FUNCTION: SHH360 0x829b8740 ?getCapacity@hkMonitorStream@@QAAPADXZ
// FUNCTION: SHH360 0x829b8748 ?isFixed@hkpEntity@@QBA?AVhkBool@@XZ
// FUNCTION: SHH360 0x829b8760 ?getChildShapeInl@hkpListShape@@QBAPBVhkpShape@@H@Z
// FUNCTION: SHH360 0x829b8c00 ?GetRTTI@TConsoleDebugDisplayHavokPerf@physics@@SA?AUTTypeInfoPrim@@XZ
// FUNCTION: SHH360 0x829b8f78 ??A?$TArray@UTRenderPrim@physics@@@@QAAAAUTRenderPrim@physics@@H@Z
// FUNCTION: SHH360 0x829b9020 ??$Destroy@PAUTRenderPrim@physics@@@opt@@YAXPAUTRenderPrim@physics@@0@Z
// FUNCTION: SHH360 0x829b9168 ??$UninitializedCopyOpt@PAUTRenderPrim@physics@@PAU12@@detail@opt@@YAXPAUTRenderPrim@physics@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829b91a8 ??$MoveOpt@PAUTRenderPrim@physics@@PAU12@@detail@opt@@YAXPAUTRenderPrim@physics@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x829b9620 ??0?$hkObjectArray@VhkString@@@@QAA@XZ
// FUNCTION: SHH360 0x829b9740 ??$UninitializedCopy@PAUTRenderPrim@physics@@PAU12@@opt@@YAXPAUTRenderPrim@physics@@00@Z
// FUNCTION: SHH360 0x829b9788 ??$Move@PAUTRenderPrim@physics@@PAU12@@opt@@YAXPAUTRenderPrim@physics@@00@Z
// FUNCTION: SHH360 0x829b97d0 ?begin@?$THash@PAUTCollisionRep@physics@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x829b9818 ?end@?$THash@PAUTCollisionRep@physics@@@@QBA?AUiterator@1@XZ
// FUNCTION: SHH360 0x829b7b80 ?getInstance@hkMonitorStream@@SAAAV1@XZ
// FUNCTION: SHH360 0x829b7c38 ??2hkpPhysicsContext@@SAPAXI@Z
// FUNCTION: SHH360 0x829b7c80 ??2hkVisualDebugger@@SAPAXI@Z
// FUNCTION: SHH360 0x829b7be0 ?getPosition@hkpMotion@@QBAABVhkVector4@@XZ
// FUNCTION: SHH360 0x829b7b90 ??3Node@hkMonitorStreamAnalyzer@@SAXPAX@Z
// FUNCTION: SHH360 0x829b8660 ??3hkString@@SAXPAX@Z

// FUNCTION: SHH360 0x832e0108 static ??__FlineList@?CA@??RenderShape@physics@@YAXABUTMatrix4@@PBVhkpShape@@ABUTRGBA@@_N3@Z@YAXXZ
