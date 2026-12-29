#include "TColorProperty.h"









TColorProperty::TColorProperty() // FUNCTION: SHH 0x10322280 // FUNCTION: SHH360 0x823ea938
{
	r = 255; g = 255; b = 255; a = 255;
}

TColorProperty::~TColorProperty() // FUNCTION: SHH 0x103222c0 // FUNCTION: SHH360 0x823ea890
{

}
void TColorProperty::Serialize(TArchive& aArchive) // FUNCTION: SHH 0x103222e0 // FUNCTION: SHH360 0x823ea8a0
{
	aArchive << b;
	aArchive << g;
	aArchive << r;
	aArchive << a;
}

// FUNCTION: SHH 0x10322370 ?UpdateRefLinks@TRefLinkBase@@UAEXAAU?$THash@PAE@@I@Z // FUNCTION: SHH360 0x823ea870
// FUNCTION: SHH 0x10322380 ?IsRef@TRefLinkBase@@UAE_NPAEI@Z // FUNCTION: SHH360 0x823ea878
// FUNCTION: SHH 0x103223a0 ?UpdateRef@TRefLinkBase@@UAEXPAE0I@Z // FUNCTION: SHH360 0x823ea880
// FUNCTION: SHH 0x103223b0 ?AccumulateRef@TRefLinkBase@@UAEXAAU?$TArray@PAE@@I@Z // FUNCTION: SHH360 0x823ea888

// FUNCTION: SHH360 0x823ea860 ??0TRefLinkBase@@QAA@XZ
