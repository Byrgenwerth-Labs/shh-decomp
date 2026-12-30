#ifndef RNDTEXTUREPROCEDURE_H
#define RNDTEXTUREPROCEDURE_H

#include "../../../Standard/StdAssert.h"
#include "../../../Standard/StdDynArray.h"
#include "../../../Standard/StdIDString.hpp"

struct TRndDynamicTexture;
struct TRndTextureProcedureList;
struct TXMLPropertyFormatter;
struct TRndRenderable;

class TRndTextureProcedure
{
public:
	enum ProcedureType
	{
		TYPE_BASE = 0,
		TYPE_DAMAGE = 1,
		TYPE_TEXTUREHINT = 2,
		TYPE_PROJECTEDDAMAGE = 3,
		TYPE_DYNAMICWATER = 4,
		TYPE_DYNAMICTEXTURESOURCE = 5,
		NUM_TYPES = 6,
		TYPE_INVALID = 7
	};

	TRndTextureProcedure(ProcedureType type, unsigned int numberOfInputs, TIDString name);
	virtual ~TRndTextureProcedure();
	ProcedureType GetType();
	TIDString GetName() const;
	void SetName(const char* name);
	void SetInputProcedure(unsigned int inputSlot, TRndTextureProcedure* procedure, int sourceOutputTextureSlot);
	unsigned int GetInputProcedureSlotCount();
	TRndDynamicTexture* GetOutputTexture(unsigned int slotIndex);
	static void PopulateListFromXML(TRndTextureProcedureList* pList, const char* filename);

	enum Flags
	{
		EXECUTE_CONTINUOUSLY = 0,
		EXECUTE_ONLY_WHEN_VISIBLE = 1,
		EXECUTE_THIS_FRAME = 2,
		VISIBLE_THIS_FRAME = 3,
		EXECUTE_PER_CAMERA = 4,
		EXECUTED_THIS_FRAME = 5
	};

	void SetFlag(Flags flag, bool value);
	bool GetFlag(Flags flag);
	void Execute();
	virtual const char* XML_GetInstName() const;
	static const char* XML_GetName();
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter) = 0;

protected:
	virtual void SynchronizeForMultithreadingInternal() = 0;
	virtual TRndTextureProcedure* CreateInstance() const = 0;
	virtual unsigned int GetOutputTextureSlotCount() = 0;
	virtual TRndDynamicTexture* GetOutputTextureInternal(int slotIndex) = 0;

public:
	virtual void ExecuteUpdate() = 0;
	virtual void ExecuteVisible(TRndRenderable* renderable) = 0;
	static ProcedureType GetProcedureTypeFromString(const char* pStrProcedureType);

	struct InputMapping
	{
		InputMapping();
		TRndTextureProcedure* procedure;
		unsigned int outputSlot;

		TRndDynamicTexture* GetTexture();
	};

	InputMapping& GetInputMapping(int index);

private:
	TArray<InputMapping> m_InputMapping;
#ifdef _XBOX
	TArray<InputMapping> m_BufferedInputMapping;
#endif
	unsigned int m_Flags;
#ifdef _XBOX
	unsigned int m_BufferedFlags;
#endif
	ProcedureType m_Type;
	TIDString m_Name;
	unsigned int m_ReferenceCount;

public:
	void SynchronizeForMultithreading();
	void ReferenceCountIncrement();
	void ReferenceCountDecrement();
	unsigned int GetReferenceCount() const { return m_ReferenceCount; } // FUNCTION: SHH360 0x82885cb0

protected:
	static void CopyBase(const TRndTextureProcedure* pBase, TRndTextureProcedure* pInstance);
};

inline TRndDynamicTexture* TRndTextureProcedure::InputMapping::GetTexture()
{
	if (procedure == 0)
		return 0;
	return procedure->GetOutputTexture(outputSlot);
}





















































inline TRndTextureProcedure::InputMapping& TRndTextureProcedure::GetInputMapping(int index) // FUNCTION: SHH 0x11079840 // FUNCTION: SHH360 0x828909f0
{
	ASSERT(index < m_InputMapping.Length());
	if (index >= m_InputMapping.Length())
		return m_InputMapping.At(0);
	return m_InputMapping.At(index);
}


inline TRndTextureProcedure::InputMapping::InputMapping() : procedure(0), outputSlot(0)
{
}

inline const char* TRndTextureProcedure::XML_GetName() { return "TRndTextureProcedure"; }
inline const char* TRndTextureProcedure::XML_GetInstName() const // FUNCTION: SHH 0x1106de50 // FUNCTION: SHH360 0x828836b0
{
	return XML_GetName();
}

inline TRndTextureProcedure::ProcedureType TRndTextureProcedure::GetType() // FUNCTION: SHH360 0x82883d48
{
	return m_Type;
}

inline TIDString TRndTextureProcedure::GetName() const
{
	return m_Name;
}
#ifdef _XBOX
inline void TRndTextureProcedure::SynchronizeForMultithreading() // FUNCTION: SHH360 0x828867a0
{
	for (int i = 0; i < m_BufferedInputMapping.Length(); ++i)
		m_InputMapping.At(i) = m_BufferedInputMapping.At(i);
	m_Flags = m_BufferedFlags;

	SynchronizeForMultithreadingInternal();
}
#endif

inline void TRndTextureProcedure::ReferenceCountIncrement() // FUNCTION: SHH360 0x82883d80
{
	++m_ReferenceCount;
}

inline void TRndTextureProcedure::ReferenceCountDecrement()
{
	ASSERTMSG(m_ReferenceCount > 0, "Decrementing reference count under 0!");
	--m_ReferenceCount;
}

#endif
