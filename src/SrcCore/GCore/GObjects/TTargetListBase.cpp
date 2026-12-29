#include "TTargetListBase.h"
#include "StdDynArray.hpp"




void TTargetListBase::Reset() // FUNCTION: SHH 0x106f2010 // FUNCTION: SHH360 0x82678578
{
	m_dTargetList.Clear();
}

IObject* TTargetListBase::GetTarget() // FUNCTION: SHH 0x106f2030 // FUNCTION: SHH360 0x82678530
{
	if (m_nSelectedTarget != static_cast<unsigned int>(-1))
		return m_dTargetList[m_nSelectedTarget];
	return 0;
}




void TTargetListOfNeabyCharacters::UpdateList() // FUNCTION: SHH 0x106f2070 // FUNCTION: SHH360 0x82678510
{

}

void TTargetListOfNeabyCharacters::SelectBestTarget() // FUNCTION: SHH 0x106f2080 // FUNCTION: SHH360 0x82678518
{

}




void TTargetListOfCinematicFocusObjects::UpdateList() // FUNCTION: SHH 0x106f2090 // FUNCTION: SHH360 0x82678520
{

}

void TTargetListOfCinematicFocusObjects::SelectBestTarget() // FUNCTION: SHH 0x106f20a0 // FUNCTION: SHH360 0x82678528
{

}
