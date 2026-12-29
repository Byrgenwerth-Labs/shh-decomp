#ifndef STDRTTI_H
#define STDRTTI_H

#include "StdAssert.h"
#define GETID(Type) (Type::GetRTTI())
// The engine's own run-time type information. The PC build identifies a type by its name string;
// the X360 prototype's TTypeInfoPrim holds only m_nID.
struct TTypeInfoPrim {
#ifdef _XBOX
	TTypeInfoPrim(unsigned char* nID);
	TTypeInfoPrim(const char* name, unsigned int, unsigned char* nID) { *this = TTypeInfoPrim(nID ? nID : (unsigned char*)name); }
#else
	TTypeInfoPrim(const char* unk0, unsigned int unk4, unsigned char* nID);
#endif
	TTypeInfoPrim(const TTypeInfoPrim& aTypeInfo);
	TTypeInfoPrim();
	bool operator==(const TTypeInfoPrim& aTypeInfo) const;
	bool operator!=(const TTypeInfoPrim& aTypeInfo) const;
	bool operator<(const TTypeInfoPrim& aTypeInfo) const;
#ifndef _XBOX
	const char* unk0; /* +0x000 */
	unsigned int unk4; /* +0x004 */
#endif
	unsigned char* m_nID; /* +0x008 (X360: +0x000) */
}; // sizeof 0xC (X360: 0x4)

// The macro's name is not recorded; RTTI_DECLARE is invented. Its members are recorded on one line of
// each class (stdrtti.h:263 for TRTTI).
#ifdef _XBOX
#define RTTI_DECLARE(Class, ParentClass) \
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim((unsigned char*)GetRTTIName()); } \
	virtual TTypeInfoPrim GetTypeInfo() const { return GetRTTI(); } \
	typedef ParentClass Parent; \
	virtual bool IsTypeOf(TTypeInfoPrim aTypeInfo) const { return GetRTTI() == aTypeInfo || Parent::IsTypeOf(aTypeInfo); } \
	virtual TTypeInfoPrim GetParentTypeInfo() const { return Parent::GetRTTI(); } \
	static const char* GetRTTIName() { return #Class; } \
	virtual const char* GetTypeName() { return GetRTTIName(); } \
	static const Class* CheckRTTI();

#define RTTI_DECLARE_NO_ID(Class, ParentClass) RTTI_DECLARE(Class, ParentClass)
#else
#define RTTI_DECLARE(Class, ParentClass) \
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim(#Class, sizeof(#Class), (unsigned char*)#Class); } \
	virtual TTypeInfoPrim GetTypeInfo() const { return GetRTTI(); } \
	typedef ParentClass Parent; \
	virtual bool IsTypeOf(TTypeInfoPrim aTypeInfo) const { return GetRTTI() == aTypeInfo || Parent::IsTypeOf(aTypeInfo); } \
	virtual TTypeInfoPrim GetParentTypeInfo() const { return Parent::GetRTTI(); } \
	static const char* GetRTTIName() { return #Class; } \
	virtual const char* GetTypeName() { return GetRTTIName(); } \
	static const Class* CheckRTTI();

// The PC name identifies these types without a separate ID pointer.
#define RTTI_DECLARE_NO_ID(Class, ParentClass) \
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim(#Class, sizeof(#Class), 0); } \
	virtual TTypeInfoPrim GetTypeInfo() const { return GetRTTI(); } \
	typedef ParentClass Parent; \
	virtual bool IsTypeOf(TTypeInfoPrim aTypeInfo) const { return GetRTTI() == aTypeInfo || Parent::IsTypeOf(aTypeInfo); } \
	virtual TTypeInfoPrim GetParentTypeInfo() const { return Parent::GetRTTI(); } \
	static const char* GetRTTIName() { return #Class; } \
	virtual const char* GetTypeName() { return GetRTTIName(); } \
	static const Class* CheckRTTI();
#endif

struct TRTTI {
#ifdef _XBOX
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim((unsigned char*)"TRTTI"); }
#else
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim("TRTTI", sizeof("TRTTI"), 0); }
#endif
	virtual TTypeInfoPrim GetTypeInfo() const { return GetRTTI(); }
	virtual bool IsTypeOf(TTypeInfoPrim aTypeInfo) const { return GetRTTI() == aTypeInfo; }
	virtual TTypeInfoPrim GetParentTypeInfo() const { return TTypeInfoPrim(); }
	static const char* GetRTTIName() { return "TRTTI"; }
	virtual const char* GetTypeName() { return GetRTTIName(); }
	static const TRTTI* CheckRTTI();
	TRTTI() {}
	virtual ~TRTTI() {}
}; // sizeof 0x4

// A checked downcast: null unless pData is a T (stdrtti.h:270).
template <class T>
inline T* rtti_cast(TRTTI* pData)
{
	return (pData && pData->IsTypeOf(T::GetRTTI())) ? static_cast<T*>(pData) : 0;
}

template <class T>
inline T* rtti_cast(const TRTTI* pData)
{
	return (pData && pData->IsTypeOf(T::GetRTTI())) ? static_cast<T*>(pData) : 0;
}

struct TArchive;
TArchive& operator<<(TArchive& aArchive, TTypeInfoPrim& aTypeInfo);



























































































































































































































































template <class T>
inline T* verify_cast(TRTTI* pData)
{	ASSERT(rtti_cast<T>( pData ));
	return static_cast<T*>(pData);
}

#endif
