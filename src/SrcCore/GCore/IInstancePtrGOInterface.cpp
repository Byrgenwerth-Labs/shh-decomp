#include "IInstancePtrGOInterface.h"
#include "GObjects/GO.h"






IObject* IInstancePtrGOInterface::GetIObject(int nId) // FUNCTION: SHH 0x10224c20 // FUNCTION: SHH360 0x823218b8
{
	IObject* pObject = TGO::GetObject(nId, true); return pObject;
}
