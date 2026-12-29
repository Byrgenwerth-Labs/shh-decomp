#include "Slayer/Standard/TXMLPropertyFormatter.h"
#include "StdGlobalMeshProperties.h"
#include "StdDynArray.hpp"
#include "TXMLPropertyFormatter.hpp"
#include "../Tools/HavokTools/SurfaceOptions.h"
#include "StdSimple.h"
#include "StdMathTrig.h"
#include <limits.h>
#include <math.h>
// include: c:\slayer\PC









void TMeshAttachmentInfo::TAttachment::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efc590 // FUNCTION: SHH360 0x82a0d548
{
	f.XML_Attr("name", m_name);
	f.XML_Attr("boneName", m_boneName);
	f.XML_Element("vector3", m_translation, "Translation", "id");
	f.XML_Element("quat", m_rotation, "Rotation", "id");
}



void TMeshAttachmentInfo::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efc610 // FUNCTION: SHH360 0x82a10238
{
	f.XML_ElementList("Attachment", m_attachmentPoints, INT_MAX);
}



void TMeshCapsuleInfo::TCapsule::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efc650 // FUNCTION: SHH360 0x82a0d5d8
{
	f.XML_Attr("name", m_name);
	f.XML_Attr("boneName", m_boneName);
	f.XML_Attr("radius", m_radius);
	f.XML_Attr("opt1", m_userData1);
	f.XML_Attr("opt2", m_userData2);
	f.XML_Element("vector3", m_endPoint1, "EndPoint1", "id");
	f.XML_Element("vector3", m_endPoint2, "EndPoint2", "id");
}



void TMeshCapsuleInfo::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efc700 // FUNCTION: SHH360 0x82a10258
{
	f.XML_ElementList("Capsule", m_capsules, INT_MAX);
}



void TMeshBoundInfo::TBound::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efc740 // The shared XML formatter helpers leave different inline stack reservations. // FUNCTION: SHH360 0x82a0c248
{
	f.XML_Attr("Name", m_name);
	f.XML_Attr("File", m_dstFile);
}

void TMeshBoundInfo::TBound::Binary_Serialize(TArchive& archive) // FUNCTION: SHH 0x10efc780 // FUNCTION: SHH360 0x82a06550
{
	archive << m_name;
}



void TMeshBoundInfo::TSphere::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efc7a0 // FUNCTION: SHH360 0x82a0d6a0
{
	TBound::XML_Serialize(f);
	f.XML_Attr("radius", m_radius);
	f.XML_Element("vector3", m_offset, "Offset", "id");
}

void TMeshBoundInfo::TSphere::Binary_Serialize(TArchive& archive) // FUNCTION: SHH 0x10efc800 // FUNCTION: SHH360 0x82a06560
{
	TBound::Binary_Serialize(archive);
	archive << m_radius;
	archive << m_offset;
}



void TMeshBoundInfo::TCapsule::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efc840 // FUNCTION: SHH360 0x82a0d738
{
	TBound::XML_Serialize(f);
	f.XML_Attr("radius", m_radius);
	f.XML_Element("vector3", m_endPoint1, "EndPoint1", "id");
	f.XML_Element("vector3", m_endPoint2, "EndPoint2", "id");
}

void TMeshBoundInfo::TCapsule::Binary_Serialize(TArchive& archive) // FUNCTION: SHH 0x10efc8d0 // FUNCTION: SHH360 0x82a065c8
{
	TBound::Binary_Serialize(archive);
	archive << m_radius;
	archive << m_endPoint1;
	archive << m_endPoint2;
}



void TMeshBoundInfo::TCylinder::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efc930 // FUNCTION: SHH360 0x82a0d7d8
{
	TBound::XML_Serialize(f);
	f.XML_Attr("radius", m_radius);
	f.XML_Attr("height", m_height);
	f.XML_Element("vector3", m_offset, "Offset", "id");
	f.XML_Element("quat", m_transform, "Transform", "id");
}

void TMeshBoundInfo::TCylinder::Binary_Serialize(TArchive& archive) // FUNCTION: SHH 0x10efc9c0 // FUNCTION: SHH360 0x82a06638
{
	TBound::Binary_Serialize(archive);
	archive << m_radius;
	archive << m_height;
	archive << m_offset;
	archive << m_transform;
}



void TMeshBoundInfo::TBox::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efca30 // FUNCTION: SHH360 0x82a0d890
{
	TBound::XML_Serialize(f);
	f.XML_Element("vector3", m_offset, "Offset", "id");
	f.XML_Element("vector3", m_dims, "Dims", "id");
	f.XML_Element("quat", m_transform, "Transform", "id");
}

void TMeshBoundInfo::TBox::Binary_Serialize(TArchive& archive) // FUNCTION: SHH 0x10efcab0 // FUNCTION: SHH360 0x82a066c0
{
	TBound::Binary_Serialize(archive);
	archive << m_offset;
	archive << m_dims;
	archive << m_transform;
}



void TMeshBoundInfo::TMesh::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efcb10 // FUNCTION: SHH360 0x82a0c2a8
{
	TBound::XML_Serialize(f);
}

void TMeshBoundInfo::TMesh::Binary_Serialize(TArchive& archive) // FUNCTION: SHH 0x10efcb30 // FUNCTION: SHH360 0x82a0b888
{
	TBound::Binary_Serialize(archive);
	archive << m_vertices;
	archive << m_indices;
	const TVectorP* pVerts = reinterpret_cast<const TVectorP*>(m_vertices.Data());
	for (int i = m_indices.Length() - 3; i >= 0; i -= 3)
	{
		const TVectorP& v1 = pVerts[m_indices[i]];
		const TVectorP& v2 = pVerts[m_indices[i + 1]];
		const TVectorP& v3 = pVerts[m_indices[i + 2]];
#ifdef _XBOX
		float area = TVector((v2 - v1) % (v2 - v3)).Length() / 2.0f;
#else
		float area = TVector((v2 - v1) % (v2 - v3)).Length() / 2.0;
#endif
		if (area < 0.5f)
		{
			m_indices.Remove(i);
			m_indices.Remove(i);
			m_indices.Remove(i);
			Log(TString("Removing degenerate triangle (index %d) from mesh %s", i, archive.GetName()));
		}
	}
}





void TMeshBoundInfo::THull::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efcf80 // FUNCTION: SHH360 0x82a0c308
{
	TBound::XML_Serialize(f);
}

void TMeshBoundInfo::THull::Binary_Serialize(TArchive& archive) // FUNCTION: SHH 0x10efcfa0 // FUNCTION: SHH360 0x82a0bbd0
{
	TBound::Binary_Serialize(archive);
	archive << m_vertices;
}



void TMeshBoundInfo::XML_Serialize(TXMLPropertyFormatter& f) // FUNCTION: SHH 0x10efcfd0 // FUNCTION: SHH360 0x82a10278
{
	f.XML_ElementList("Sphere", m_boundingSpheres, INT_MAX);
	f.XML_ElementList("Cylinder", m_boundingCylinders, INT_MAX);
	f.XML_ElementList("Box", m_boundingBoxes, INT_MAX);
	f.XML_ElementList("Capsule", m_boundingCapsules, INT_MAX);
}

void TMeshBoundInfo::Binary_Serialize(TArchive& archive) // FUNCTION: SHH 0x10efd060 // FUNCTION: SHH360 0x82a11630
{
	archive << m_boundingSpheres;
	archive << m_boundingCylinders;
	archive << m_boundingBoxes;
	archive << m_boundingCapsules;
	archive << m_boundingMeshes;
}

void TMeshBoundInfo::TBox::QueryBoundBoxPoints(TVector dst[8], const TMatrix4* pAdditionalTransform) const // FUNCTION: SHH 0x10efd0d0 // FUNCTION: SHH360 0x82a07708
{
	TVector src[8];
#ifdef _XBOX
	TVector minv(-m_dims.x * 0.5f, -m_dims.y * 0.5f, -m_dims.z * 0.5f);
#else
	TVector minv(-m_dims.x * 0.5, -m_dims.y * 0.5, -m_dims.z * 0.5);
#endif
	TVector maxv = minv + m_dims;
	src[0].Set(minv.x, minv.y, minv.z);
	src[1].Set(minv.x, minv.y, maxv.z);
	src[2].Set(minv.x, maxv.y, minv.z);
	src[3].Set(minv.x, maxv.y, maxv.z);
	src[4].Set(maxv.x, minv.y, minv.z);
	src[5].Set(maxv.x, minv.y, maxv.z);
	src[6].Set(maxv.x, maxv.y, minv.z);
	src[7].Set(maxv.x, maxv.y, maxv.z);
	TMatrix4 transform;
	m_transform.MakeMatrix(transform);
	transform.rl = m_offset;
	if (pAdditionalTransform)
	{
		TMatrix4 fullMatrix = transform * *pAdditionalTransform;
		Matrix4TransformList(dst, &fullMatrix, src, 8, sizeof(TVector));
	}
	else
		Matrix4TransformList(dst, &transform, src, 8, sizeof(TVector));
}








void TMeshBoundInfo::TSphere::Transform(TSphere& dst, const TSphere& src, const TMatrix4& transform) // FUNCTION: SHH 0x10efd6c0 // FUNCTION: SHH360 0x82a08930
{
	TVector test_in = Normal(TVector(1.0f, 1.0f, 1.0f));
	TVector test_out;
	Matrix3Transform(&test_out, transform.Get_Matrix3(), &test_in);

	dst.m_offset = transform * src.m_offset;
	dst.m_radius = test_out.Length() * src.m_radius;
}




void TMeshBoundInfo::TCylinder::Transform(TCylinder& dst, const TCylinder& src, const TMatrix4& transform) // FUNCTION: SHH 0x10efd790 // STUB: SHH360 0x82a07818
{
	TVector src_p1(src.m_offset);
	TVector src_p2 = src_p1 + TVector(0.0f, src.m_height, 0.0f);
	TVector dst_p1 = transform * src_p1;
	TVector dst_p2 = transform * src_p2;
	TVector scaleV;
	transform.Get_Matrix3()->RetrieveScale(&scaleV);
	float scale = pow(scaleV.x * scaleV.y * scaleV.z, 1.0f / 3.0f);
	dst.m_height = MAbs(dst_p2.y - dst_p1.y);
	dst.m_offset = (dst_p1 + dst_p2) * 0.5f - TVector(0.0f, dst.m_height * 0.5 * scale, 0.0f);
	TVector horizDelta = dst_p2 - dst_p1;
	horizDelta.y = 0.0f;
	TVector test_in(1.0f, 1.0f, 1.0f);
	TVector test_out;
	Matrix3Transform(&test_out, transform.Get_Matrix3(), &test_in);
	dst.m_radius = horizDelta.Length() * 0.5 + test_out.Length() * src.m_radius;
	if (dst.m_height < dst.m_radius)
	{
		dst.m_offset -= TVector(0.0f, (dst.m_radius - dst.m_height) * 0.5, 0.0f);
		dst.m_height += dst.m_radius - dst.m_height;
	}
}





void TMeshBoundInfo::TBox::Transform(TVector* dst, const TVector* src, const TMatrix4& transform) // FUNCTION: SHH 0x10efdba0 // FUNCTION: SHH360 0x82a06728
{
	Matrix4TransformList(dst, &transform, src, 8, sizeof(TVector));
}

inline int GetIndex(const TVector& v, TArray<float>& verts) // FUNCTION: SHH 0x10efec80 // FUNCTION: SHH360 0x82a0a1d0
{
	for (int i = 0; i < verts.Length() / 3; ++i)
	{
		float x = verts[i * 3];
		float y = verts[i * 3 + 1];
		float z = verts[i * 3 + 2];
		if (v.x == x && v.y == y && v.z == z)
			return i;
	}
	int index = verts.Add(v.x) / 3;
	verts.Add(v.y);
	verts.Add(v.z);
	return index;
}







void TMeshBoundInfo::TMesh::BuildMeshBound(TMesh& output, const TArray<TVector>& input, TArray<TSurfaceOptions>& surfaceIn) // FUNCTION: SHH 0x10efdbc0 // FUNCTION: SHH360 0x82a104c0
{
	TArray<float>& outputVerts = output.m_vertices;
	TArray<unsigned short>& outputIndices = output.m_indices;
	outputVerts.Clear();
	outputIndices.Clear();
	for (int i = 0; i < surfaceIn.Length(); ++i)
	{

		if (surfaceIn[i].IsCollisionMesh())
		{

			{



				TVector side1 = input[3 * i] - input[3 * i + 1];

				TVector side2 = input[3 * i] - input[3 * i + 2];

				TVector cross = side1 % side2;


				TVector side1b = input[3 * i + 1] - input[3 * i];

				TVector side2b = input[3 * i + 1] - input[3 * i + 2];

				TVector crossb = side1b % side2b;

				float area = cross.LengthSquared();
				float areab = crossb.LengthSquared();
				if (area < 1.0e-7f || areab < 1.0e-7f)
				{

					Log(TString("Removing Degenerate Triangle"));
					continue;
				}
			}


			{

				TVector Q = input[3 * i] - input[3 * i + 1];

				TVector R = input[3 * i + 2] - input[3 * i + 1];

				const float QQ = Q ^ Q;
				const float RR = R ^ R;
				const float QR = Q ^ R;

				float QQRR = QQ * RR;
				float QRQR = QR * QR;
				float Det = QQRR - QRQR;

				if (Det == 0.0f)
				{

					Log(TString("Removing Degenerate Triangle"));
					continue;
				}
			}


			outputIndices.Add(static_cast<unsigned short>(GetIndex(input[3 * i], outputVerts)));
			outputIndices.Add(static_cast<unsigned short>(GetIndex(input[3 * i + 1], outputVerts)));
			outputIndices.Add(static_cast<unsigned short>(GetIndex(input[3 * i + 2], outputVerts)));

			TFaceInformation face;
			face.m_faceHvkMaterial = surfaceIn.At(i).m_surfSelection;
			output.m_faces.Add(face);
		}
	}
}

template void TArray<float>::Clear();
template bool TArray<unsigned short>::Remove(int index);

// FUNCTION: SHH 0x10efe390 static ValidateName // FUNCTION: SHH360 0x82a06478 static ValidateName

// Compiler-generated in this object:
// FUNCTION: SHH 0x10efedd0 ??1TFaceInformation@TMeshBoundInfo@@QAE@XZ // FUNCTION: SHH360 0x82a09780
// FUNCTION: SHH 0x10f00fa0 ??1TBound@TMeshBoundInfo@@QAE@XZ // FUNCTION: SHH360 0x82a06440
// FUNCTION: SHH 0x10f011a0 ??_G?$TArray@UTFaceInformation@TMeshBoundInfo@@@@UAEPAXI@Z // FUNCTION: SHH360 0x82a0d048
// FUNCTION: SHH 0x10f012e0 ??1TSphere@TMeshBoundInfo@@QAE@XZ // FUNCTION: SHH360 0x82a067c0
// FUNCTION: SHH 0x10f01350 ??1TCylinder@TMeshBoundInfo@@QAE@XZ // FUNCTION: SHH360 0x82a067f8
// FUNCTION: SHH 0x10f013c0 ??1TBox@TMeshBoundInfo@@QAE@XZ // FUNCTION: SHH360 0x82a06830
// FUNCTION: SHH 0x10f01430 ??1TCapsule@TMeshBoundInfo@@QAE@XZ // FUNCTION: SHH360 0x82a06868
// FUNCTION: SHH 0x10f014a0 ??1TMesh@TMeshBoundInfo@@QAE@XZ // The generated destructor differs in cleanup or unwind code. // FUNCTION: SHH360 0x82a0d098
// FUNCTION: SHH 0x10f04380 ??0TSphere@TMeshBoundInfo@@QAE@ABU01@@Z // FUNCTION: SHH360 0x82a08010
// FUNCTION: SHH 0x10f044c0 ??0TCylinder@TMeshBoundInfo@@QAE@ABU01@@Z // FUNCTION: SHH360 0x82a080d0
// FUNCTION: SHH 0x10f04610 ??0TBox@TMeshBoundInfo@@QAE@ABU01@@Z // FUNCTION: SHH360 0x82a08198
// FUNCTION: SHH 0x10f04780 ??0TCapsule@TMeshBoundInfo@@QAE@ABU01@@Z // FUNCTION: SHH360 0x82a08268
// FUNCTION: SHH 0x10f04940 ??0TMesh@TMeshBoundInfo@@QAE@ABU01@@Z // FUNCTION: SHH360 0x82a10d28
// FUNCTION: SHH 0x10f04ae0 ??1TCapsule@TMeshCapsuleInfo@@QAE@XZ
// FUNCTION: SHH 0x10f06110 ??0TCapsule@TMeshCapsuleInfo@@QAE@ABU01@@Z // FUNCTION: SHH360 0x82a084c0
// FUNCTION: SHH 0x10f06220 ??4TSphere@TMeshBoundInfo@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x82a08548
// FUNCTION: SHH 0x10f062d0 ??4TCylinder@TMeshBoundInfo@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x82a085d0
// FUNCTION: SHH 0x10f06390 ??4TBox@TMeshBoundInfo@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x82a08660
// FUNCTION: SHH 0x10f06450 ??4TCapsule@TMeshBoundInfo@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x82a086f8
// FUNCTION: SHH 0x10f06550 ??4TMesh@TMeshBoundInfo@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x82a10e80
// FUNCTION: SHH 0x10f07fe0 ??4TCapsule@TMeshCapsuleInfo@@QAEAAU01@ABU01@@Z // FUNCTION: SHH360 0x82a06fb0

// FUNCTION: SHH 0x10efee30 ?Clear@?$TArray@M@@QAEXXZ // FUNCTION: SHH360 0x82a08a40
// FUNCTION: SHH 0x10efeeb0 ?Remove@?$TArray@G@@QAE_NH@Z // FUNCTION: SHH360 0x82a09430
// FUNCTION: SHH 0x10efef20 ?Add@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAEHABUTFaceInformation@TMeshBoundInfo@@@Z // FUNCTION: SHH360 0x82a103a8
// FUNCTION: SHH 0x10eff1b0 ??$XML_ElementList@UTAttachment@TMeshAttachmentInfo@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTAttachment@TMeshAttachmentInfo@@@@H@Z // The list dispatch reserves 128 fewer stack bytes than retail for the reader branches. // FUNCTION: SHH360 0x82a0fcb8
// FUNCTION: SHH 0x10eff3b0 ??$XML_ElementList@UTCapsule@TMeshCapsuleInfo@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCapsule@TMeshCapsuleInfo@@@@H@Z // The list dispatch reserves 160 fewer stack bytes than retail for the reader branches. // FUNCTION: SHH360 0x82a0fd58
// FUNCTION: SHH 0x10eff5b0 ??$?6G@@YAAAUTArchive@@AAU0@AAU?$TArray@G@@@Z // FUNCTION: SHH360 0x82a0a5d0
// FUNCTION: SHH 0x10eff6f0 ??$XML_ElementList@UTSphere@TMeshBoundInfo@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTSphere@TMeshBoundInfo@@@@H@Z // The list dispatch reserves 128 fewer stack bytes than retail for the reader branches. // FUNCTION: SHH360 0x82a0fdf8
// FUNCTION: SHH 0x10eff8f0 ??$XML_ElementList@UTCylinder@TMeshBoundInfo@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCylinder@TMeshBoundInfo@@@@H@Z // The list dispatch reserves 128 fewer stack bytes than retail for the reader branches. // FUNCTION: SHH360 0x82a0fe98
// FUNCTION: SHH 0x10effaf0 ??$XML_ElementList@UTBox@TMeshBoundInfo@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTBox@TMeshBoundInfo@@@@H@Z // The list dispatch reserves 160 fewer stack bytes than retail for the reader branches. // FUNCTION: SHH360 0x82a0ff38
// FUNCTION: SHH 0x10effcf0 ??$XML_ElementList@UTCapsule@TMeshBoundInfo@@@TXMLPropertyFormatter@@QAEXPBDAAU?$TArray@UTCapsule@TMeshBoundInfo@@@@H@Z // The list dispatch reserves 192 fewer stack bytes than retail for the reader branches. // FUNCTION: SHH360 0x82a0ffd8
// FUNCTION: SHH 0x10effef0 ??$?6UTSphere@TMeshBoundInfo@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTSphere@TMeshBoundInfo@@@@@Z // FUNCTION: SHH360 0x82a0c498
// FUNCTION: SHH 0x10f000b0 ??0TSphere@TMeshBoundInfo@@QAE@XZ // FUNCTION: SHH360 0x82a072c0
// FUNCTION: SHH 0x10f001f0 ?GetType@TSphere@TMeshBoundInfo@@UBE?AW4TBoundType@2@XZ // FUNCTION: SHH360 0x82a07358
// FUNCTION: SHH 0x10f00200 ??$?6UTCylinder@TMeshBoundInfo@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTCylinder@TMeshBoundInfo@@@@@Z // FUNCTION: SHH360 0x82a0c788
// FUNCTION: SHH 0x10f003c0 ??0TCylinder@TMeshBoundInfo@@QAE@XZ // FUNCTION: SHH360 0x82a073c8
// FUNCTION: SHH 0x10f00520 ?GetType@TCylinder@TMeshBoundInfo@@UBE?AW4TBoundType@2@XZ // FUNCTION: SHH360 0x82a07468
// FUNCTION: SHH 0x10f00540 ??$?6UTBox@TMeshBoundInfo@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTBox@TMeshBoundInfo@@@@@Z // FUNCTION: SHH360 0x82a0cac0
// FUNCTION: SHH 0x10f00700 ??0TBox@TMeshBoundInfo@@QAE@XZ // FUNCTION: SHH360 0x82a074a8
// FUNCTION: SHH 0x10f00870 ?GetType@TBox@TMeshBoundInfo@@UBE?AW4TBoundType@2@XZ // FUNCTION: SHH360 0x82a07558
// FUNCTION: SHH 0x10f00890 ??$?6UTCapsule@TMeshBoundInfo@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTCapsule@TMeshBoundInfo@@@@@Z // FUNCTION: SHH360 0x82a0cd78
// FUNCTION: SHH 0x10f00a70 ??0TCapsule@TMeshBoundInfo@@QAE@XZ // FUNCTION: SHH360 0x82a075c8
// FUNCTION: SHH 0x10f00c40 ?GetType@TCapsule@TMeshBoundInfo@@UBE?AW4TBoundType@2@XZ // FUNCTION: SHH360 0x82a07690
// FUNCTION: SHH 0x10f00c60 ??$?6UTMesh@TMeshBoundInfo@@@@YAAAUTArchive@@AAU0@AAU?$TArray@UTMesh@TMeshBoundInfo@@@@@Z // FUNCTION: SHH360 0x82a114b8
// FUNCTION: SHH 0x10f00e10 ??0TMesh@TMeshBoundInfo@@QAE@XZ // FUNCTION: SHH360 0x82a0d1a8
// FUNCTION: SHH 0x10f00f80 ?GetType@TMesh@TMeshBoundInfo@@UBE?AW4TBoundType@2@XZ // FUNCTION: SHH360 0x82a0d2c0
// FUNCTION: SHH 0x10f01010 ??0?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAE@XZ // FUNCTION: SHH360 0x82a06740
// FUNCTION: SHH 0x10f01090 ?OnHeapSwitch@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@UAEXXZ // FUNCTION: SHH360 0x82a06798
// FUNCTION: SHH 0x10f010d0 ?OnHeapReset@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@UAEXXZ // FUNCTION: SHH360 0x82a0c408
// FUNCTION: SHH 0x10f011e0 ??1?$TArray@UTFaceInformation@TMeshBoundInfo@@@@UAE@XZ // FUNCTION: SHH360 0x82a0c368
// FUNCTION: SHH 0x10f01540 ??0?$TArray@_N@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82a0bc20
// FUNCTION: SHH 0x10f01610 ?Expand@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@AAEXH@Z // FUNCTION: SHH360 0x82a10300
// FUNCTION: SHH 0x10f016b0 ?MoveToNewBuffer@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@AAEXXZ // FUNCTION: SHH360 0x82a10078
// FUNCTION: SHH 0x10f01730 ??$Destroy@PAUTFaceInformation@TMeshBoundInfo@@@opt@@YAXPAUTFaceInformation@TMeshBoundInfo@@0@Z // FUNCTION: SHH360 0x82a0bc90
// FUNCTION: SHH 0x10f017e0 ?SetLength@?$TArray@UTSphere@TMeshBoundInfo@@@@QAEXHABUTSphere@TMeshBoundInfo@@@Z // FUNCTION: SHH360 0x82a0bcc0
// FUNCTION: SHH 0x10f01920 ?SetLength@?$TArray@UTCylinder@TMeshBoundInfo@@@@QAEXHABUTCylinder@TMeshBoundInfo@@@Z // FUNCTION: SHH360 0x82a0bd68
// FUNCTION: SHH 0x10f01a60 ?SetLength@?$TArray@UTBox@TMeshBoundInfo@@@@QAEXHABUTBox@TMeshBoundInfo@@@Z // FUNCTION: SHH360 0x82a0be10
// FUNCTION: SHH 0x10f01ba0 ?SetLength@?$TArray@UTCapsule@TMeshBoundInfo@@@@QAEXHABUTCapsule@TMeshBoundInfo@@@Z // FUNCTION: SHH360 0x82a0bed0
// FUNCTION: SHH 0x10f01ce0 ?SetLength@?$TArray@UTMesh@TMeshBoundInfo@@@@QAEXHABUTMesh@TMeshBoundInfo@@@Z // FUNCTION: SHH360 0x82a113f8
// FUNCTION: SHH 0x10f01e30 ??$XML_ElementList@UTAttachment@TMeshAttachmentInfo@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAttachment@TMeshAttachmentInfo@@@@H@Z // The shared text reader builds a different child traversal and item temporary. // FUNCTION: SHH360 0x82a0daa0
// FUNCTION: SHH 0x10f02010 ??$XML_ElementList@UTAttachment@TMeshAttachmentInfo@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAttachment@TMeshAttachmentInfo@@@@H@Z // The shared binary reader emits different list resize and loop code. // FUNCTION: SHH360 0x82a0dcd0
// FUNCTION: SHH 0x10f02170 ??$XML_ElementList@UTAttachment@TMeshAttachmentInfo@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAttachment@TMeshAttachmentInfo@@@@H@Z // The shared text writer emits different node creation and cleanup. // FUNCTION: SHH360 0x82a0de70
// FUNCTION: SHH 0x10f02340 ??$XML_ElementList@UTCapsule@TMeshCapsuleInfo@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCapsule@TMeshCapsuleInfo@@@@H@Z // The shared text reader builds a different child traversal and item temporary. // FUNCTION: SHH360 0x82a0e1b0
// FUNCTION: SHH 0x10f02540 ??0TCapsule@TMeshCapsuleInfo@@QAE@XZ // FUNCTION: SHH360 0x82a07238
// FUNCTION: SHH 0x10f02670 ??$XML_ElementList@UTCapsule@TMeshCapsuleInfo@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCapsule@TMeshCapsuleInfo@@@@H@Z // The shared binary reader emits different list resize and loop code. // FUNCTION: SHH360 0x82a0e358
// FUNCTION: SHH 0x10f027d0 ??$XML_ElementList@UTCapsule@TMeshCapsuleInfo@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCapsule@TMeshCapsuleInfo@@@@H@Z // The shared text writer emits different node creation and cleanup. // FUNCTION: SHH360 0x82a0e480
// FUNCTION: SHH 0x10f029a0 ??$WriteArrayHeader@G@detail@@YAXAAUTArchive@@ABU?$TArray@G@@@Z // FUNCTION: SHH360 0x82a07b60
// FUNCTION: SHH 0x10f02a60 ??$XML_ElementList@UTSphere@TMeshBoundInfo@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSphere@TMeshBoundInfo@@@@H@Z // The shared text reader builds a different child traversal and item temporary. // FUNCTION: SHH360 0x82a0e6d8
// FUNCTION: SHH 0x10f02c50 ??$XML_ElementList@UTSphere@TMeshBoundInfo@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSphere@TMeshBoundInfo@@@@H@Z // The shared binary reader emits different list resize and loop code. // FUNCTION: SHH360 0x82a0e898
// FUNCTION: SHH 0x10f02dc0 ??$XML_ElementList@UTSphere@TMeshBoundInfo@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSphere@TMeshBoundInfo@@@@H@Z // The shared text writer emits different node creation and cleanup. // FUNCTION: SHH360 0x82a0ea28
// FUNCTION: SHH 0x10f02f90 ??$XML_ElementList@UTCylinder@TMeshBoundInfo@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCylinder@TMeshBoundInfo@@@@H@Z // The shared text reader builds a different child traversal and item temporary. // FUNCTION: SHH360 0x82a0ed58
// FUNCTION: SHH 0x10f03180 ??$XML_ElementList@UTCylinder@TMeshBoundInfo@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCylinder@TMeshBoundInfo@@@@H@Z // The shared binary reader emits different list resize and loop code. // FUNCTION: SHH360 0x82a0eea8
// FUNCTION: SHH 0x10f032f0 ??$XML_ElementList@UTCylinder@TMeshBoundInfo@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCylinder@TMeshBoundInfo@@@@H@Z // The shared text writer emits different node creation and cleanup. // FUNCTION: SHH360 0x82a0efc8
// FUNCTION: SHH 0x10f034c0 ??$XML_ElementList@UTBox@TMeshBoundInfo@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBox@TMeshBoundInfo@@@@H@Z // The shared text reader builds a different child traversal and item temporary. // FUNCTION: SHH360 0x82a0f288
// FUNCTION: SHH 0x10f036d0 ??$XML_ElementList@UTBox@TMeshBoundInfo@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBox@TMeshBoundInfo@@@@H@Z // The shared binary reader emits different list resize and loop code. // FUNCTION: SHH360 0x82a0f3e0
// FUNCTION: SHH 0x10f03840 ??$XML_ElementList@UTBox@TMeshBoundInfo@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBox@TMeshBoundInfo@@@@H@Z // The shared text writer emits different node creation and cleanup. // FUNCTION: SHH360 0x82a0f508
// FUNCTION: SHH 0x10f03a10 ??$XML_ElementList@UTCapsule@TMeshBoundInfo@@@TXMLPropertyTextStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCapsule@TMeshBoundInfo@@@@H@Z // The shared text reader builds a different child traversal and item temporary. // FUNCTION: SHH360 0x82a0f760
// FUNCTION: SHH 0x10f03c60 ??$XML_ElementList@UTCapsule@TMeshBoundInfo@@@TXMLPropertyBinaryStreamReader@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCapsule@TMeshBoundInfo@@@@H@Z // The shared binary reader emits different list resize and loop code. // FUNCTION: SHH360 0x82a0f8b8
// FUNCTION: SHH 0x10f03df0 ??$XML_ElementList@UTCapsule@TMeshBoundInfo@@@TXMLPropertyTextStreamWriter@@QAEXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCapsule@TMeshBoundInfo@@@@H@Z // The shared text writer emits different node creation and cleanup. // FUNCTION: SHH360 0x82a0f9e0
// FUNCTION: SHH 0x10f03fc0 ??$WriteArrayHeader@UTSphere@TMeshBoundInfo@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTSphere@TMeshBoundInfo@@@@@Z // FUNCTION: SHH360 0x82a07c28
// FUNCTION: SHH 0x10f04080 ??$WriteArrayHeader@UTCylinder@TMeshBoundInfo@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTCylinder@TMeshBoundInfo@@@@@Z // FUNCTION: SHH360 0x82a07cf0
// FUNCTION: SHH 0x10f04140 ??$WriteArrayHeader@UTBox@TMeshBoundInfo@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTBox@TMeshBoundInfo@@@@@Z // FUNCTION: SHH360 0x82a07db8
// FUNCTION: SHH 0x10f04200 ??$WriteArrayHeader@UTCapsule@TMeshBoundInfo@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTCapsule@TMeshBoundInfo@@@@@Z // FUNCTION: SHH360 0x82a07e80
// FUNCTION: SHH 0x10f042c0 ??$WriteArrayHeader@UTMesh@TMeshBoundInfo@@@detail@@YAXAAUTArchive@@ABU?$TArray@UTMesh@TMeshBoundInfo@@@@@Z // FUNCTION: SHH360 0x82a07f48
// FUNCTION: SHH 0x10f04b40 ?SetLength@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAEXHABUTAttachment@TMeshAttachmentInfo@@@Z // FUNCTION: SHH360 0x82a0a7f0
// FUNCTION: SHH 0x10f04c80 ?SetLength@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@QAEXHABUTCapsule@TMeshCapsuleInfo@@@Z // FUNCTION: SHH360 0x82a0ab48
// FUNCTION: SHH 0x10f04dc0 ??0?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAE@ABU0@@Z // FUNCTION: SHH360 0x82a10c28
// FUNCTION: SHH 0x10f04e90 ?SetAllocLength@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAEXH@Z // FUNCTION: SHH360 0x82a10108
// FUNCTION: SHH 0x10f05040 ?Allocate@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@CAPAUTFaceInformation@TMeshBoundInfo@@H@Z // FUNCTION: SHH360 0x82a069e8
// FUNCTION: SHH 0x10f05090 ??$UninitializedCopy@PAUTFaceInformation@TMeshBoundInfo@@PAU12@@opt@@YAXPAUTFaceInformation@TMeshBoundInfo@@00@Z // FUNCTION: SHH360 0x82a0fc38
// FUNCTION: SHH 0x10f05170 ?At@?$TArray@UTSphere@TMeshBoundInfo@@@@QAEAAUTSphere@TMeshBoundInfo@@H@Z // FUNCTION: SHH360 0x82a06a18
// FUNCTION: SHH 0x10f05260 ?Erase@?$TArray@UTSphere@TMeshBoundInfo@@@@QAEXPAUTSphere@TMeshBoundInfo@@0@Z // FUNCTION: SHH360 0x82a08b48
// FUNCTION: SHH 0x10f05340 ??$Destroy@PAUTSphere@TMeshBoundInfo@@@opt@@YAXPAUTSphere@TMeshBoundInfo@@0@Z // FUNCTION: SHH360 0x82a08a88
// FUNCTION: SHH 0x10f053f0 ?Expand@?$TArray@UTSphere@TMeshBoundInfo@@@@AAEXH@Z // FUNCTION: SHH360 0x82a0b040
// FUNCTION: SHH 0x10f05490 ?At@?$TArray@UTCylinder@TMeshBoundInfo@@@@QAEAAUTCylinder@TMeshBoundInfo@@H@Z // FUNCTION: SHH360 0x82a06aa8
// FUNCTION: SHH 0x10f05580 ?Erase@?$TArray@UTCylinder@TMeshBoundInfo@@@@QAEXPAUTCylinder@TMeshBoundInfo@@0@Z // FUNCTION: SHH360 0x82a08c58
// FUNCTION: SHH 0x10f05660 ??$Destroy@PAUTCylinder@TMeshBoundInfo@@@opt@@YAXPAUTCylinder@TMeshBoundInfo@@0@Z // FUNCTION: SHH360 0x82a08ab8
// FUNCTION: SHH 0x10f05710 ?Expand@?$TArray@UTCylinder@TMeshBoundInfo@@@@AAEXH@Z // FUNCTION: SHH360 0x82a0b100
// FUNCTION: SHH 0x10f057b0 ?At@?$TArray@UTBox@TMeshBoundInfo@@@@QAEAAUTBox@TMeshBoundInfo@@H@Z // FUNCTION: SHH360 0x82a06b38
// FUNCTION: SHH 0x10f058a0 ?Erase@?$TArray@UTBox@TMeshBoundInfo@@@@QAEXPAUTBox@TMeshBoundInfo@@0@Z // FUNCTION: SHH360 0x82a08d20
// FUNCTION: SHH 0x10f05990 ??$Destroy@PAUTBox@TMeshBoundInfo@@@opt@@YAXPAUTBox@TMeshBoundInfo@@0@Z // FUNCTION: SHH360 0x82a08ae8
// FUNCTION: SHH 0x10f05a40 ?Expand@?$TArray@UTBox@TMeshBoundInfo@@@@AAEXH@Z // FUNCTION: SHH360 0x82a0b1c0
// FUNCTION: SHH 0x10f05ae0 ?At@?$TArray@UTCapsule@TMeshBoundInfo@@@@QAEAAUTCapsule@TMeshBoundInfo@@H@Z // FUNCTION: SHH360 0x82a06bd0
// FUNCTION: SHH 0x10f05bd0 ?Erase@?$TArray@UTCapsule@TMeshBoundInfo@@@@QAEXPAUTCapsule@TMeshBoundInfo@@0@Z // FUNCTION: SHH360 0x82a08e08
// FUNCTION: SHH 0x10f05cc0 ??$Destroy@PAUTCapsule@TMeshBoundInfo@@@opt@@YAXPAUTCapsule@TMeshBoundInfo@@0@Z // FUNCTION: SHH360 0x82a08b18
// FUNCTION: SHH 0x10f05d70 ?Expand@?$TArray@UTCapsule@TMeshBoundInfo@@@@AAEXH@Z // FUNCTION: SHH360 0x82a0b280
// FUNCTION: SHH 0x10f05e10 ?At@?$TArray@UTMesh@TMeshBoundInfo@@@@QAEAAUTMesh@TMeshBoundInfo@@H@Z // FUNCTION: SHH360 0x82a06c68
// FUNCTION: SHH 0x10f05f10 ?Erase@?$TArray@UTMesh@TMeshBoundInfo@@@@QAEXPAUTMesh@TMeshBoundInfo@@0@Z // The shared removal differs in iterator and erase code. // FUNCTION: SHH360 0x82a10f40
// FUNCTION: SHH 0x10f06010 ??$Destroy@PAUTMesh@TMeshBoundInfo@@@opt@@YAXPAUTMesh@TMeshBoundInfo@@0@Z // The shared sequence optimizer emits a different copy or destruction loop. // FUNCTION: SHH360 0x82a0d940
// FUNCTION: SHH 0x10f06070 ?Expand@?$TArray@UTMesh@TMeshBoundInfo@@@@AAEXH@Z // FUNCTION: SHH360 0x82a11350
// FUNCTION: SHH 0x10f06640 ?Add@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@QAEHABUTCapsule@TMeshCapsuleInfo@@@Z // FUNCTION: SHH360 0x82a0b328
// FUNCTION: SHH 0x10f068b0 ?Erase@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@QAEXPAUTCapsule@TMeshCapsuleInfo@@0@Z // FUNCTION: SHH360 0x82a08ef0
// FUNCTION: SHH 0x10f069a0 ?SetAllocLength@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@QAEXH@Z // The shared reallocation differs in its frame and copy path. // FUNCTION: SHH360 0x82a09818
// FUNCTION: SHH 0x10f06b10 ?Expand@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@AAEXH@Z // FUNCTION: SHH360 0x82a09938
// FUNCTION: SHH 0x10f06bb0 ??4?$TArray@M@@QAEAAU0@ABU0@@Z // The assignment differs in its array copy and temporary expansion.
// FUNCTION: SHH 0x10f06c90 ??4?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAEAAU0@ABU0@@Z // The assignment differs in its array copy and temporary expansion. // FUNCTION: SHH360 0x82a10c98
// FUNCTION: SHH 0x10f06d70 ?Add@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAEXABU1@@Z // The shared insertion differs in its copy and expansion path. // FUNCTION: SHH360 0x82a10bc0
// FUNCTION: SHH 0x10f06e00 ?Erase@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAEXPAUTFaceInformation@TMeshBoundInfo@@0@Z // FUNCTION: SHH360 0x82a0d458
// FUNCTION: SHH 0x10f06f00 ?Add@?$TArray@UTSphere@TMeshBoundInfo@@@@QAEHABUTSphere@TMeshBoundInfo@@@Z // FUNCTION: SHH360 0x82a0b480
// FUNCTION: SHH 0x10f07150 ?SetAllocLength@?$TArray@UTSphere@TMeshBoundInfo@@@@QAEXH@Z // FUNCTION: SHH360 0x82a09a20
// FUNCTION: SHH 0x10f072c0 ?Add@?$TArray@UTCylinder@TMeshBoundInfo@@@@QAEHABUTCylinder@TMeshBoundInfo@@@Z // FUNCTION: SHH360 0x82a0b558
// FUNCTION: SHH 0x10f07510 ?SetAllocLength@?$TArray@UTCylinder@TMeshBoundInfo@@@@QAEXH@Z // FUNCTION: SHH360 0x82a09b38
// FUNCTION: SHH 0x10f07680 ?Add@?$TArray@UTBox@TMeshBoundInfo@@@@QAEHABUTBox@TMeshBoundInfo@@@Z // FUNCTION: SHH360 0x82a0b630
// FUNCTION: SHH 0x10f07900 ?SetAllocLength@?$TArray@UTBox@TMeshBoundInfo@@@@QAEXH@Z // The shared reallocation differs in its frame and copy path. // FUNCTION: SHH360 0x82a09c50
// FUNCTION: SHH 0x10f07a70 ?Add@?$TArray@UTCapsule@TMeshBoundInfo@@@@QAEHABUTCapsule@TMeshBoundInfo@@@Z // FUNCTION: SHH360 0x82a0b718
// FUNCTION: SHH 0x10f07cf0 ?SetAllocLength@?$TArray@UTCapsule@TMeshBoundInfo@@@@QAEXH@Z // The shared reallocation differs in its frame and copy path. // FUNCTION: SHH360 0x82a09d90
// FUNCTION: SHH 0x10f07e60 ?SetAllocLength@?$TArray@UTMesh@TMeshBoundInfo@@@@QAEXH@Z // FUNCTION: SHH360 0x82a11210
// FUNCTION: SHH 0x10f080a0 ?Allocate@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@CAPAUTCapsule@TMeshCapsuleInfo@@H@Z // FUNCTION: SHH360 0x82a07090
// FUNCTION: SHH 0x10f080f0 ?MoveToNewBuffer@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@AAEXXZ // FUNCTION: SHH360 0x82a09ed0
// FUNCTION: SHH 0x10f08170 ??$UninitializedCopy@PAUTCapsule@TMeshCapsuleInfo@@PAU12@@opt@@YAXPAUTCapsule@TMeshCapsuleInfo@@00@Z // FUNCTION: SHH360 0x82a094a8
// FUNCTION: SHH 0x10f08230 ?Reset@?$TArray@M@@QAEXXZ
// FUNCTION: SHH 0x10f082e0 ?Reset@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAEXXZ // FUNCTION: SHH360 0x82a0c180
// FUNCTION: SHH 0x10f083a0 ??$Add@PBUTFaceInformation@TMeshBoundInfo@@@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAEXPBUTFaceInformation@TMeshBoundInfo@@0@Z // FUNCTION: SHH360 0x82a10480
// FUNCTION: SHH 0x10f083e0 ??$MoveOpt@PAUTFaceInformation@TMeshBoundInfo@@PAU12@@detail@opt@@YAXPAUTFaceInformation@TMeshBoundInfo@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82a0d9f0
// FUNCTION: SHH 0x10f084f0 ?Allocate@?$TArray@UTSphere@TMeshBoundInfo@@@@CAPAUTSphere@TMeshBoundInfo@@H@Z // FUNCTION: SHH360 0x82a070e0
// FUNCTION: SHH 0x10f08540 ?MoveToNewBuffer@?$TArray@UTSphere@TMeshBoundInfo@@@@AAEXXZ // FUNCTION: SHH360 0x82a09f70
// FUNCTION: SHH 0x10f085c0 ??$UninitializedCopy@PAUTSphere@TMeshBoundInfo@@PAU12@@opt@@YAXPAUTSphere@TMeshBoundInfo@@00@Z // FUNCTION: SHH360 0x82a09508
// FUNCTION: SHH 0x10f08680 ?Allocate@?$TArray@UTCylinder@TMeshBoundInfo@@@@CAPAUTCylinder@TMeshBoundInfo@@H@Z // FUNCTION: SHH360 0x82a07108
// FUNCTION: SHH 0x10f086d0 ?MoveToNewBuffer@?$TArray@UTCylinder@TMeshBoundInfo@@@@AAEXXZ // FUNCTION: SHH360 0x82a0a000
// FUNCTION: SHH 0x10f08750 ??$UninitializedCopy@PAUTCylinder@TMeshBoundInfo@@PAU12@@opt@@YAXPAUTCylinder@TMeshBoundInfo@@00@Z // FUNCTION: SHH360 0x82a09588
// FUNCTION: SHH 0x10f08810 ?Allocate@?$TArray@UTBox@TMeshBoundInfo@@@@CAPAUTBox@TMeshBoundInfo@@H@Z // FUNCTION: SHH360 0x82a07130
// FUNCTION: SHH 0x10f08860 ?MoveToNewBuffer@?$TArray@UTBox@TMeshBoundInfo@@@@AAEXXZ // FUNCTION: SHH360 0x82a0a090
// FUNCTION: SHH 0x10f088e0 ??$UninitializedCopy@PAUTBox@TMeshBoundInfo@@PAU12@@opt@@YAXPAUTBox@TMeshBoundInfo@@00@Z // FUNCTION: SHH360 0x82a09608
// FUNCTION: SHH 0x10f089a0 ?Allocate@?$TArray@UTCapsule@TMeshBoundInfo@@@@CAPAUTCapsule@TMeshBoundInfo@@H@Z // FUNCTION: SHH360 0x82a07160
// FUNCTION: SHH 0x10f089f0 ?MoveToNewBuffer@?$TArray@UTCapsule@TMeshBoundInfo@@@@AAEXXZ // FUNCTION: SHH360 0x82a0a130
// FUNCTION: SHH 0x10f08a70 ??$UninitializedCopy@PAUTCapsule@TMeshBoundInfo@@PAU12@@opt@@YAXPAUTCapsule@TMeshBoundInfo@@00@Z // FUNCTION: SHH360 0x82a09688
// FUNCTION: SHH 0x10f08b30 ?Allocate@?$TArray@UTMesh@TMeshBoundInfo@@@@CAPAUTMesh@TMeshBoundInfo@@H@Z // FUNCTION: SHH360 0x82a07190
// FUNCTION: SHH 0x10f08b80 ??$UninitializedCopy@PAUTMesh@TMeshBoundInfo@@PAU12@@opt@@YAXPAUTMesh@TMeshBoundInfo@@00@Z // FUNCTION: SHH360 0x82a11190
// FUNCTION: SHH 0x10f08c50 ??$MoveOpt@PAUTCapsule@TMeshCapsuleInfo@@PAU12@@detail@opt@@YAXPAUTCapsule@TMeshCapsuleInfo@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82a09090
// FUNCTION: SHH 0x10f08d40 ??$MoveOpt@PAUTSphere@TMeshBoundInfo@@PAU12@@detail@opt@@YAXPAUTSphere@TMeshBoundInfo@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82a091c0
// FUNCTION: SHH 0x10f08e30 ??$MoveOpt@PAUTCylinder@TMeshBoundInfo@@PAU12@@detail@opt@@YAXPAUTCylinder@TMeshBoundInfo@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82a09270
// FUNCTION: SHH 0x10f08f20 ??$MoveOpt@PAUTBox@TMeshBoundInfo@@PAU12@@detail@opt@@YAXPAUTBox@TMeshBoundInfo@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82a09320
// FUNCTION: SHH 0x10f09010 ??$MoveOpt@PAUTCapsule@TMeshBoundInfo@@PAU12@@detail@opt@@YAXPAUTCapsule@TMeshBoundInfo@@00U?$IsPODTag@$0A@@01@@Z // FUNCTION: SHH360 0x82a093d0
// FUNCTION: SHH 0x10f09100 ??$MoveOpt@PAUTMesh@TMeshBoundInfo@@PAU12@@detail@opt@@YAXPAUTMesh@TMeshBoundInfo@@00U?$IsPODTag@$0A@@01@@Z // The shared sequence optimizer emits a different copy or destruction loop. // FUNCTION: SHH360 0x82a11078
// FUNCTION: SHH360 0x82a063f8 ??0TBound@TMeshBoundInfo@@QAA@XZ
// FUNCTION: SHH360 0x82a067b8 ?Length@?$TArray@UTSurfaceOptions@@@@QBAHXZ
// FUNCTION: SHH360 0x82a068a0 ?IsPtrType@?$type_utils@UTFaceInformation@TMeshBoundInfo@@@@SA_NXZ
// FUNCTION: SHH360 0x82a068a8 ?IsInGlobalHeap@?$type_utils@UTFaceInformation@TMeshBoundInfo@@@@SA_NABUTFaceInformation@TMeshBoundInfo@@@Z
// FUNCTION: SHH360 0x82a068b0 ?Begin@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAAPAUTFaceInformation@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x82a068b8 ?Begin@?$TArray@UTSphere@TMeshBoundInfo@@@@QAAPAUTSphere@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x82a068c0 ?End@?$TArray@UTSphere@TMeshBoundInfo@@@@QAAPAUTSphere@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x82a068d8 ?Begin@?$TArray@UTCylinder@TMeshBoundInfo@@@@QAAPAUTCylinder@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x82a068e0 ?End@?$TArray@UTCylinder@TMeshBoundInfo@@@@QAAPAUTCylinder@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x82a068f8 ?Begin@?$TArray@UTBox@TMeshBoundInfo@@@@QAAPAUTBox@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x82a06900 ?End@?$TArray@UTBox@TMeshBoundInfo@@@@QAAPAUTBox@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x82a06920 ?Begin@?$TArray@UTCapsule@TMeshBoundInfo@@@@QAAPAUTCapsule@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x82a06928 ?End@?$TArray@UTCapsule@TMeshBoundInfo@@@@QAAPAUTCapsule@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x82a06948 ?Begin@?$TArray@UTMesh@TMeshBoundInfo@@@@QAAPAUTMesh@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x82a06950 ?End@?$TArray@UTMesh@TMeshBoundInfo@@@@QAAPAUTMesh@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x82a06970 ??0TBound@TMeshBoundInfo@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82a069d8 ?Capacity@?$TArray@M@@QBAHXZ
// FUNCTION: SHH360 0x82a069e0 ?Capacity@?$TArray@G@@QBAHXZ
// FUNCTION: SHH360 0x82a06a10 ?Capacity@?$TArray@UTSphere@TMeshBoundInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x82a06aa0 ?Capacity@?$TArray@UTCylinder@TMeshBoundInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x82a06b30 ?Capacity@?$TArray@UTBox@TMeshBoundInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x82a06bc8 ?Capacity@?$TArray@UTCapsule@TMeshBoundInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x82a06c60 ?Capacity@?$TArray@UTMesh@TMeshBoundInfo@@@@QBAHXZ
// FUNCTION: SHH360 0x82a06cf8 ??_GTSphere@TMeshBoundInfo@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a06d58 ??_GTCylinder@TMeshBoundInfo@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a06db8 ??_GTBox@TMeshBoundInfo@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a06e18 ??_GTCapsule@TMeshBoundInfo@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a06e78 ??4TBound@TMeshBoundInfo@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x82a06ec8 ?At@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@QAAAAUTCapsule@TMeshCapsuleInfo@@H@Z
// FUNCTION: SHH360 0x82a06f58 ?Begin@?$TArray@_N@@QBAPB_NXZ
// FUNCTION: SHH360 0x82a06f60 ?End@?$TArray@_N@@QBAPB_NXZ
// FUNCTION: SHH360 0x82a06f70 ?Back@?$TArray@UTSphere@TMeshBoundInfo@@@@QAAAAUTSphere@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x82a06f80 ?Back@?$TArray@UTCylinder@TMeshBoundInfo@@@@QAAAAUTCylinder@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x82a06f90 ?Back@?$TArray@UTBox@TMeshBoundInfo@@@@QAAAAUTBox@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x82a06fa0 ?Back@?$TArray@UTCapsule@TMeshBoundInfo@@@@QAAAAUTCapsule@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x82a07040 ?IsPtrType@?$type_utils@UTCapsule@TMeshCapsuleInfo@@@@SA_NXZ
// FUNCTION: SHH360 0x82a07048 ?IsInGlobalHeap@?$type_utils@UTCapsule@TMeshCapsuleInfo@@@@SA_NABUTCapsule@TMeshCapsuleInfo@@@Z
// FUNCTION: SHH360 0x82a07050 ?IsPtrType@?$type_utils@UTSphere@TMeshBoundInfo@@@@SA_NXZ
// FUNCTION: SHH360 0x82a07058 ?IsInGlobalHeap@?$type_utils@UTSphere@TMeshBoundInfo@@@@SA_NABUTSphere@TMeshBoundInfo@@@Z
// FUNCTION: SHH360 0x82a07060 ?IsPtrType@?$type_utils@UTCylinder@TMeshBoundInfo@@@@SA_NXZ
// FUNCTION: SHH360 0x82a07068 ?IsInGlobalHeap@?$type_utils@UTCylinder@TMeshBoundInfo@@@@SA_NABUTCylinder@TMeshBoundInfo@@@Z
// FUNCTION: SHH360 0x82a07070 ?IsPtrType@?$type_utils@UTBox@TMeshBoundInfo@@@@SA_NXZ
// FUNCTION: SHH360 0x82a07078 ?IsInGlobalHeap@?$type_utils@UTBox@TMeshBoundInfo@@@@SA_NABUTBox@TMeshBoundInfo@@@Z
// FUNCTION: SHH360 0x82a07080 ?IsPtrType@?$type_utils@UTCapsule@TMeshBoundInfo@@@@SA_NXZ
// FUNCTION: SHH360 0x82a07088 ?IsInGlobalHeap@?$type_utils@UTCapsule@TMeshBoundInfo@@@@SA_NABUTCapsule@TMeshBoundInfo@@@Z
// FUNCTION: SHH360 0x82a070c0 ?Begin@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QBAPBUTFaceInformation@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x82a070c8 ?End@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QBAPBUTFaceInformation@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x82a071c0 ??0TAttachment@TMeshAttachmentInfo@@QAA@XZ
// FUNCTION: SHH360 0x82a07360 ??6@YAAAUTArchive@@AAU0@AAUTSphere@TMeshBoundInfo@@@Z
// FUNCTION: SHH360 0x82a07470 ??6@YAAAUTArchive@@AAU0@AAUTCylinder@TMeshBoundInfo@@@Z
// FUNCTION: SHH360 0x82a07560 ??6@YAAAUTArchive@@AAU0@AAUTBox@TMeshBoundInfo@@@Z
// FUNCTION: SHH360 0x82a07698 ??6@YAAAUTArchive@@AAU0@AAUTCapsule@TMeshBoundInfo@@@Z
// FUNCTION: SHH360 0x82a07a58 ?End@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAAPAUTFaceInformation@TMeshBoundInfo@@XZ
// FUNCTION: SHH360 0x82a07a70 ??A?$TArray@UTSphere@TMeshBoundInfo@@@@QAAAAUTSphere@TMeshBoundInfo@@H@Z
// FUNCTION: SHH360 0x82a07a78 ??A?$TArray@UTCylinder@TMeshBoundInfo@@@@QAAAAUTCylinder@TMeshBoundInfo@@H@Z
// FUNCTION: SHH360 0x82a07a80 ??A?$TArray@UTBox@TMeshBoundInfo@@@@QAAAAUTBox@TMeshBoundInfo@@H@Z
// FUNCTION: SHH360 0x82a07a88 ??A?$TArray@UTCapsule@TMeshBoundInfo@@@@QAAAAUTCapsule@TMeshBoundInfo@@H@Z
// FUNCTION: SHH360 0x82a07a90 ??A?$TArray@UTMesh@TMeshBoundInfo@@@@QAAAAUTMesh@TMeshBoundInfo@@H@Z
// FUNCTION: SHH360 0x82a07a98 ??$WriteArrayHeader@M@detail@@YAXAAUTArchive@@ABU?$TArray@M@@@Z
// FUNCTION: SHH360 0x82a08358 ??A?$TArray@UTCapsule@TMeshCapsuleInfo@@@@QAAAAUTCapsule@TMeshCapsuleInfo@@H@Z
// FUNCTION: SHH360 0x82a08360 ??$DestroyOpt@PAUTSphere@TMeshBoundInfo@@@detail@opt@@YAXPAUTSphere@TMeshBoundInfo@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a083b8 ??$DestroyOpt@PAUTCylinder@TMeshBoundInfo@@@detail@opt@@YAXPAUTCylinder@TMeshBoundInfo@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a08410 ??$DestroyOpt@PAUTBox@TMeshBoundInfo@@@detail@opt@@YAXPAUTBox@TMeshBoundInfo@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a08468 ??$DestroyOpt@PAUTCapsule@TMeshBoundInfo@@@detail@opt@@YAXPAUTCapsule@TMeshBoundInfo@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a087b0 ?Back@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAAAAUTAttachment@TMeshAttachmentInfo@@XZ
// FUNCTION: SHH360 0x82a087c0 ?Back@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@QAAAAUTCapsule@TMeshCapsuleInfo@@XZ
// FUNCTION: SHH360 0x82a087d0 ?Reset@?$TArray@_N@@QAAXXZ
// FUNCTION: SHH360 0x82a08838 ??$placement_new@UTCapsule@TMeshCapsuleInfo@@U12@@@YAPAUTCapsule@TMeshCapsuleInfo@@PAXABU01@@Z
// FUNCTION: SHH360 0x82a088d0 ??$placement_new@UTSphere@TMeshBoundInfo@@U12@@@YAPAUTSphere@TMeshBoundInfo@@PAXABU01@@Z
// FUNCTION: SHH360 0x82a088e8 ??$placement_new@UTCylinder@TMeshBoundInfo@@U12@@@YAPAUTCylinder@TMeshBoundInfo@@PAXABU01@@Z
// FUNCTION: SHH360 0x82a08900 ??$placement_new@UTBox@TMeshBoundInfo@@U12@@@YAPAUTBox@TMeshBoundInfo@@PAXABU01@@Z
// FUNCTION: SHH360 0x82a08918 ??$placement_new@UTCapsule@TMeshBoundInfo@@U12@@@YAPAUTCapsule@TMeshBoundInfo@@PAXABU01@@Z
// FUNCTION: SHH360 0x82a08fd8 ??$UninitializedCopyOpt@PAUTCapsule@TMeshCapsuleInfo@@PAU12@@detail@opt@@YAXPAUTCapsule@TMeshCapsuleInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a09170 ??$UninitializedCopyOpt@PAUTSphere@TMeshBoundInfo@@PAU12@@detail@opt@@YAXPAUTSphere@TMeshBoundInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a09220 ??$UninitializedCopyOpt@PAUTCylinder@TMeshBoundInfo@@PAU12@@detail@opt@@YAXPAUTCylinder@TMeshBoundInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a092d0 ??$UninitializedCopyOpt@PAUTBox@TMeshBoundInfo@@PAU12@@detail@opt@@YAXPAUTBox@TMeshBoundInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a09380 ??$UninitializedCopyOpt@PAUTCapsule@TMeshBoundInfo@@PAU12@@detail@opt@@YAXPAUTCapsule@TMeshBoundInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a09490 ?Reserve@?$TArray@_N@@QAAXH@Z
// FUNCTION: SHH360 0x82a094d8 ??$Move@PAUTCapsule@TMeshCapsuleInfo@@PAU12@@opt@@YAXPAUTCapsule@TMeshCapsuleInfo@@00@Z
// FUNCTION: SHH360 0x82a09558 ??$Move@PAUTSphere@TMeshBoundInfo@@PAU12@@opt@@YAXPAUTSphere@TMeshBoundInfo@@00@Z
// FUNCTION: SHH360 0x82a095d8 ??$Move@PAUTCylinder@TMeshBoundInfo@@PAU12@@opt@@YAXPAUTCylinder@TMeshBoundInfo@@00@Z
// FUNCTION: SHH360 0x82a09658 ??$Move@PAUTBox@TMeshBoundInfo@@PAU12@@opt@@YAXPAUTBox@TMeshBoundInfo@@00@Z
// FUNCTION: SHH360 0x82a096d8 ??$Move@PAUTCapsule@TMeshBoundInfo@@PAU12@@opt@@YAXPAUTCapsule@TMeshBoundInfo@@00@Z
// FUNCTION: SHH360 0x82a09708 ??0TFaceInformation@TMeshBoundInfo@@QAA@XZ
// FUNCTION: SHH360 0x82a097b8 ??_GTFaceInformation@TMeshBoundInfo@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a099e0 ??$Add@PB_N@?$TArray@_N@@QAAXPB_N0@Z
// FUNCTION: SHH360 0x82a0a3a8 ??$?6M@@YAAAUTArchive@@AAU0@AAU?$TArray@M@@@Z
// FUNCTION: SHH360 0x82a0af10 ?Reserve@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a0af28 ?Add@?$TArray@_N@@QAAXABU1@@Z
// FUNCTION: SHH360 0x82a0af90 ??$DestroyOpt@PAUTFaceInformation@TMeshBoundInfo@@@detail@opt@@YAXPAUTFaceInformation@TMeshBoundInfo@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a0b028 ?Reserve@?$TArray@UTSphere@TMeshBoundInfo@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a0b0e8 ?Reserve@?$TArray@UTCylinder@TMeshBoundInfo@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a0b1a8 ?Reserve@?$TArray@UTBox@TMeshBoundInfo@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a0b268 ?Reserve@?$TArray@UTCapsule@TMeshBoundInfo@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a0b800 ??4?$TArray@_N@@QAAAAU0@ABU0@@Z
// FUNCTION: SHH360 0x82a0bf90 ?AddAndGet@?$TArray@UTAttachment@TMeshAttachmentInfo@@@@QAAAAUTAttachment@TMeshAttachmentInfo@@ABU23@@Z
// FUNCTION: SHH360 0x82a0bfd0 ?AddAndGet@?$TArray@UTCapsule@TMeshCapsuleInfo@@@@QAAAAUTCapsule@TMeshCapsuleInfo@@ABU23@@Z
// FUNCTION: SHH360 0x82a0c010 ??0?$TArray@M@@QAA@ABU0@@Z
// FUNCTION: SHH360 0x82a0c080 ?AddAndGet@?$TArray@UTSphere@TMeshBoundInfo@@@@QAAAAUTSphere@TMeshBoundInfo@@ABU23@@Z
// FUNCTION: SHH360 0x82a0c0c0 ?AddAndGet@?$TArray@UTCylinder@TMeshBoundInfo@@@@QAAAAUTCylinder@TMeshBoundInfo@@ABU23@@Z
// FUNCTION: SHH360 0x82a0c100 ?AddAndGet@?$TArray@UTBox@TMeshBoundInfo@@@@QAAAAUTBox@TMeshBoundInfo@@ABU23@@Z
// FUNCTION: SHH360 0x82a0c140 ?AddAndGet@?$TArray@UTCapsule@TMeshBoundInfo@@@@QAAAAUTCapsule@TMeshBoundInfo@@ABU23@@Z
// FUNCTION: SHH360 0x82a0c210 ??6@YAAAUTArchive@@AAU0@AAUTMesh@TMeshBoundInfo@@@Z
// FUNCTION: SHH360 0x82a0d0e8 ??_GTMesh@TMeshBoundInfo@@QAAPAXI@Z
// FUNCTION: SHH360 0x82a0d160 ??4TFaceInformation@TMeshBoundInfo@@QAAAAU01@ABU01@@Z
// FUNCTION: SHH360 0x82a0d2c8 ??0TFaceInformation@TMeshBoundInfo@@QAA@ABU01@@Z
// FUNCTION: SHH360 0x82a0d360 ??$DestroyOpt@PAUTMesh@TMeshBoundInfo@@@detail@opt@@YAXPAUTMesh@TMeshBoundInfo@@0U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a0d530 ??$placement_new@UTFaceInformation@TMeshBoundInfo@@U12@@@YAPAUTFaceInformation@TMeshBoundInfo@@PAXABU01@@Z
// FUNCTION: SHH360 0x82a0d970 ??$XML_SerializationDelegate@UTAttachment@TMeshAttachmentInfo@@@@YAXAAUTAttachment@TMeshAttachmentInfo@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a0d978 ??$XML_SerializationDelegate@UTCapsule@TMeshCapsuleInfo@@@@YAXAAUTCapsule@TMeshCapsuleInfo@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a0d980 ??$XML_SerializationDelegate@UTSphere@TMeshBoundInfo@@@@YAXAAUTSphere@TMeshBoundInfo@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a0d988 ??$XML_SerializationDelegate@UTCylinder@TMeshBoundInfo@@@@YAXAAUTCylinder@TMeshBoundInfo@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a0d990 ??$XML_SerializationDelegate@UTBox@TMeshBoundInfo@@@@YAXAAUTBox@TMeshBoundInfo@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a0d998 ??$XML_SerializationDelegate@UTCapsule@TMeshBoundInfo@@@@YAXAAUTCapsule@TMeshBoundInfo@@AAUTXMLPropertyFormatter@@@Z
// FUNCTION: SHH360 0x82a0d9a0 ??$UninitializedCopyOpt@PAUTFaceInformation@TMeshBoundInfo@@PAU12@@detail@opt@@YAXPAUTFaceInformation@TMeshBoundInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a0e058 ??$XML_ElementList@UTAttachment@TMeshAttachmentInfo@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTAttachment@TMeshAttachmentInfo@@@@H@Z
// FUNCTION: SHH360 0x82a0e600 ??$XML_ElementList@UTCapsule@TMeshCapsuleInfo@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCapsule@TMeshCapsuleInfo@@@@H@Z
// FUNCTION: SHH360 0x82a0ec10 ??$XML_ElementList@UTSphere@TMeshBoundInfo@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTSphere@TMeshBoundInfo@@@@H@Z
// FUNCTION: SHH360 0x82a0f1b0 ??$XML_ElementList@UTCylinder@TMeshBoundInfo@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCylinder@TMeshBoundInfo@@@@H@Z
// FUNCTION: SHH360 0x82a0f688 ??$XML_ElementList@UTBox@TMeshBoundInfo@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTBox@TMeshBoundInfo@@@@H@Z
// FUNCTION: SHH360 0x82a0fb60 ??$XML_ElementList@UTCapsule@TMeshBoundInfo@@@TXMLPropertyBinaryStreamWriter@@QAAXAAUTXMLPropertyFormatter@@PBDAAU?$TArray@UTCapsule@TMeshBoundInfo@@@@H@Z
// FUNCTION: SHH360 0x82a0fc88 ??$Move@PAUTFaceInformation@TMeshBoundInfo@@PAU12@@opt@@YAXPAUTFaceInformation@TMeshBoundInfo@@00@Z
// FUNCTION: SHH360 0x82a10220 ?Reserve@?$TArray@UTFaceInformation@TMeshBoundInfo@@@@QAAXH@Z
// FUNCTION: SHH360 0x82a10f28 ??$placement_new@UTMesh@TMeshBoundInfo@@U12@@@YAPAUTMesh@TMeshBoundInfo@@PAXABU01@@Z
// FUNCTION: SHH360 0x82a11028 ??$UninitializedCopyOpt@PAUTMesh@TMeshBoundInfo@@PAU12@@detail@opt@@YAXPAUTMesh@TMeshBoundInfo@@00U?$IsPODTag@$0A@@01@@Z
// FUNCTION: SHH360 0x82a111e0 ??$Move@PAUTMesh@TMeshBoundInfo@@PAU12@@opt@@YAXPAUTMesh@TMeshBoundInfo@@00@Z
// FUNCTION: SHH360 0x82a06548 ?IsCollisionMesh@TSurfaceOptions@@QAA_NXZ
