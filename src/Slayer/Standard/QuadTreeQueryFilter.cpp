#include "QuadTreeQueryFilter.h"
#include "TContainerQuadTree.h"
#ifdef _XBOX
#include "StdMem_Track.h"
#endif


















SphereIntersectingBoundingSphere_Handler::SphereIntersectingBoundingSphere_Handler(const TBoundSphere& inpSphere) // FUNCTION: SHH 0x1009e490 // FUNCTION: SHH360 0x827cec58
{

	m_testSphere.m_center = inpSphere.m_center;
	m_testSphere.m_radius = inpSphere.m_radius;
}




SphereIntersectingBoundingSphere_Handler::~SphereIntersectingBoundingSphere_Handler() // FUNCTION: SHH 0x1009e530 // FUNCTION: SHH360 0x827ceca0
{
}






QuadTreeQueryFilter::FilterResult SphereIntersectingBoundingSphere_Handler::FilterNode(const TContainerQuadTree* inpNode) const // FUNCTION: SHH 0x1009e550 // FUNCTION: SHH360 0x827cedc0
{
	if (!inpNode) return REJECT_NODE;
	const TBoundSphere* pSphere = inpNode->GetBoundingSphere();




	TVector delta(pSphere->m_center - m_testSphere.m_center);
	float distanceSquared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;


	float radius = pSphere->m_radius + m_testSphere.m_radius;
	radius *= radius;
	return distanceSquared < radius ? ACCEPT_NODE_TEST_CHILDREN : REJECT_NODE;
}




CircleIntersectingBoundingSphere_Handler::CircleIntersectingBoundingSphere_Handler(const TBoundSphere& inpCircle) // FUNCTION: SHH 0x1009e690 // FUNCTION: SHH360 0x827cecb0
{
	m_testCircle = inpCircle;
}




CircleIntersectingBoundingSphere_Handler::~CircleIntersectingBoundingSphere_Handler() // FUNCTION: SHH 0x1009e740 // FUNCTION: SHH360 0x827ced08
{
}








QuadTreeQueryFilter::FilterResult CircleIntersectingBoundingSphere_Handler::FilterNode(const TContainerQuadTree* inpNode) const // FUNCTION: SHH 0x1009e760 // FUNCTION: SHH360 0x827ced18
{
	if (!inpNode) return REJECT_NODE;
	const TBoundSphere* pCircle = inpNode->GetBoundingCircle();


	float xDiff = pCircle->m_center.x - m_testCircle.m_center.x;
	float zDiff = pCircle->m_center.z - m_testCircle.m_center.z;



	float distanceSquared = xDiff * xDiff + zDiff * zDiff;


	float radius = pCircle->m_radius + m_testCircle.m_radius;
	radius *= radius;
	return distanceSquared < radius ? ACCEPT_NODE_TEST_CHILDREN : REJECT_NODE;


}





PointInsideBoundingSphere_Handler::PointInsideBoundingSphere_Handler(const TVector& point) // FUNCTION: SHH 0x1009e850 // FUNCTION: SHH360 0x827cee68
	: m_point(point)
{
}




PointInsideBoundingSphere_Handler::~PointInsideBoundingSphere_Handler() // FUNCTION: SHH 0x1009e8a0 // FUNCTION: SHH360 0x827ced68
{
}





QuadTreeQueryFilter::FilterResult PointInsideBoundingSphere_Handler::FilterNode(const TContainerQuadTree* inpNode) const // FUNCTION: SHH 0x1009e8c0 // FUNCTION: SHH360 0x827ceed8
{
	if (!inpNode) return REJECT_NODE;
	const TBoundSphere* pSphere = inpNode->GetBoundingSphere();



	TVector delta(pSphere->m_center - TVectorP(m_point));
	float distanceSquared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;


	return distanceSquared < pSphere->m_radius * pSphere->m_radius ? ACCEPT_NODE_TEST_CHILDREN : REJECT_NODE;
}


// Compiler-generated in this object:
// FUNCTION: SHH 0x1009eb70 ??_GQuadTreeQueryFilter@@UAEPAXI@Z // FUNCTION: SHH360 0x827cebd0
// FUNCTION: SHH 0x1009ebb0 ??_ESphereIntersectingBoundingSphere_Handler@@UAEPAXI@Z // FUNCTION: SHH360 0x827ced78
// FUNCTION: SHH 0x1009ebf0 ??_ECircleIntersectingBoundingSphere_Handler@@UAEPAXI@Z // FUNCTION: SHH360 0x827cee20
// FUNCTION: SHH 0x1009ec30 ??_EPointInsideBoundingSphere_Handler@@UAEPAXI@Z // FUNCTION: SHH360 0x827cee90
// FUNCTION: SHH360 0x827cebb0 ??0QuadTreeQueryFilter@@QAA@XZ
// FUNCTION: SHH360 0x827cebc0 ??1QuadTreeQueryFilter@@UAA@XZ
// FUNCTION: SHH360 0x827cec48 ?GetBoundingSphere@TContainerQuadTree@@QBAPBUTBoundSphere@@XZ
// FUNCTION: SHH360 0x827cec50 ?GetBoundingCircle@TContainerQuadTree@@QBAPBUTBoundSphere@@XZ
