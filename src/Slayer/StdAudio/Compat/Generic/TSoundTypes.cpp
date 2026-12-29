#include "TSoundTypes.h"
#include "../../../Standard/TProperty.h"
#include "../../StdAudioFilter.h"
namespace
{
// Inferred name for the default emitter falloff distance.
const float s_DefaultVolumeRange = 1500.0f;
}

struct X3DAUDIO_DISTANCE_CURVE_POINT
{
	float Distance;
	float DSPSetting;
};

struct X3DAUDIO_DISTANCE_CURVE
{
	X3DAUDIO_DISTANCE_CURVE_POINT* pPoints;
	unsigned int PointCount;
};

// GLOBAL: SHH 0x11b7e6b0
float g_EmitterAzimuths[1] = { 0.0f };





const float QUARTER_PI = 3.14159265358979323846f / 4.0f;
const float THREE_QUARTER_PI = QUARTER_PI * 3.0;
const float FIVE_QUARTER_PI = QUARTER_PI * 5.0;
const float SEVEN_QUARTER_PI = QUARTER_PI * 7.0;
const float TWO_PI = 6.28318530717958647692f;

float g_SixChannelEmitterAzimuths[6] = { SEVEN_QUARTER_PI, QUARTER_PI, 0.0f, TWO_PI, FIVE_QUARTER_PI, THREE_QUARTER_PI }; // GLOBAL: SHH 0x11b7e714
float g_FourChannelEmitterAzimuths[4] = { SEVEN_QUARTER_PI, QUARTER_PI, FIVE_QUARTER_PI, THREE_QUARTER_PI }; // GLOBAL: SHH 0x11b7e704


const float LOG_CURVE_REF_DISTANCE = 1e-6f;
const float ATTENUATION_3DB = 0.70794578f;

// GLOBAL: SHH 0x118f40c8
X3DAUDIO_DISTANCE_CURVE_POINT g_logCurveArray[20] =
{
	{ 0.0f, 1.0f },
	{ LOG_CURVE_REF_DISTANCE, 1.0f },
	{ LOG_CURVE_REF_DISTANCE * 2.0, ATTENUATION_3DB },
	{ LOG_CURVE_REF_DISTANCE * 4.0, 0.5f },
	{ LOG_CURVE_REF_DISTANCE * 8.0, ATTENUATION_3DB / 2.0 },
	{ LOG_CURVE_REF_DISTANCE * 16.0, 0.25f },
	{ LOG_CURVE_REF_DISTANCE * 32.0, ATTENUATION_3DB / 4.0 },
	{ LOG_CURVE_REF_DISTANCE * 64.0, 0.125f },
	{ LOG_CURVE_REF_DISTANCE * 128.0, ATTENUATION_3DB / 8.0 },
	{ LOG_CURVE_REF_DISTANCE * 256.0, 0.0625f },
	{ LOG_CURVE_REF_DISTANCE * 512.0, ATTENUATION_3DB / 16.0 },
	{ LOG_CURVE_REF_DISTANCE * 1024.0, 0.03125f },
	{ LOG_CURVE_REF_DISTANCE * 2048.0, ATTENUATION_3DB / 32.0 },
	{ LOG_CURVE_REF_DISTANCE * 4096.0, 0.015625f },
	{ LOG_CURVE_REF_DISTANCE * 8192.0, ATTENUATION_3DB / 64.0 },
	{ LOG_CURVE_REF_DISTANCE * 16384.0, 0.0078125f },
	{ LOG_CURVE_REF_DISTANCE * 32768.0, ATTENUATION_3DB / 128.0 },
	{ LOG_CURVE_REF_DISTANCE * 65536.0, 0.00390625f },
	{ LOG_CURVE_REF_DISTANCE * 131072.0, 1.0f / 131072.0f },
	{ 1.0f, 0.0f },
};
// GLOBAL: SHH 0x118f4068
X3DAUDIO_DISTANCE_CURVE g_logCurve = { g_logCurveArray, 20 };

// GLOBAL: SHH 0x118f4070
X3DAUDIO_DISTANCE_CURVE_POINT g_linCurveArray[10] =
{
	{ 0.0f, 1.0f },
	{ 0.00390625f, 1.0f },
	{ 0.0078125f, 1.0f },
	{ 0.015625f, 1.0f },
	{ 0.03125f, 1.0f },
	{ 0.0625f, 1.0f },
	{ 0.125f, 0.5f },
	{ 0.25f, 0.125f },
	{ 0.5f, 0.0891250938f },
	{ 1.0f, 0.0f },
};
// GLOBAL: SHH 0x118f40c0
X3DAUDIO_DISTANCE_CURVE g_linCurve = { g_linCurveArray, 10 };






















TSoundEmitter::TSoundEmitter() // FUNCTION: SHH 0x10c8af10 // FUNCTION: SHH360 0x82bf6c50
{

}


TSoundEmitter::~TSoundEmitter() // FUNCTION: SHH 0x10c8af40 // FUNCTION: SHH360 0x82bf6aa8
{

}


void TSoundEmitter::SetPositionMatrix(const TMatrix4& position) // FUNCTION: SHH 0x10c8af60 // FUNCTION: SHH360 0x82bf6ac8
{

}


void TSoundEmitter::SetVelocity(const TVector& velocity) // FUNCTION: SHH 0x10c8af70 // FUNCTION: SHH360 0x82bf6ad0
{

}


void TSoundEmitter::GetHeading(TVector& v) // FUNCTION: SHH 0x10c8af80 // FUNCTION: SHH360 0x82bf6ad8
{

}

void TSoundEmitter::SetEmitterParams(const TSoundEmitterParams& params) // FUNCTION: SHH 0x10c8af90 // FUNCTION: SHH360 0x82bf6ae0
{

}


void TSoundEmitter::Reset() // FUNCTION: SHH 0x10c8afa0 // FUNCTION: SHH360 0x82bf6ae8
{


}


TSoundListener::TSoundListener() // FUNCTION: SHH 0x10c8afb0 // FUNCTION: SHH360 0x82bf6ba8
{

}


TSoundListener::~TSoundListener() // FUNCTION: SHH 0x10c8afd0 // FUNCTION: SHH360 0x82bf6b50
{

}


void TSoundListener::SetPositionMatrix(const TMatrix4& position) // FUNCTION: SHH 0x10c8aff0 // FUNCTION: SHH360 0x82bf6b60
{
}


void TSoundListener::SetVelocity(const TVector& velocity) // FUNCTION: SHH 0x10c8b000 // FUNCTION: SHH360 0x82bf6b68
{
}





TSoundEmitterParams::TSoundEmitterParams() // FUNCTION: SHH 0x10c8b010 // FUNCTION: SHH360 0x82bf6bb8
{
	fVolumeRange = s_DefaultVolumeRange;
}

void TSoundEmitterParams::Prop_Serialize(TPropertySystem* pPropSystem) // FUNCTION: SHH 0x10c8b040 // FUNCTION: SHH360 0x82bf6b70
{
	pPropSystem->Prop_AddFlt("Volume Falloff Range", fVolumeRange, 0, 0.0f, 1e38f)->SetHelpText("Distance from the source where volume will be 0");
}

// Xbox 360 inline and compiler-generated functions.
// FUNCTION: SHH360 0x82bf6af0 ??0TSoundListener_Base@@QAA@XZ
// FUNCTION: SHH360 0x82bf6be8 ??0TSoundEmitter_Base@@QAA@XZ

// FUNCTION: SHH360 0x8319f6b8 static ??__ESA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f6f8 static ??__ESA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f738 static ??__ESA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f778 static ??__ESA_NAME_OUTPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f7b8 static ??__EcsafStereoDownmixLeft@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x8319f898 static ??__Eg_FourChannelEmitterAzimuths@@YAXXZ
// FUNCTION: SHH360 0x832e1b88 static ??__FSA_NAME_DEFAULT_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1b98 static ??__FSA_NAME_LOADING_CONTEXT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1ba8 static ??__FSA_NAME_INPUT@StdAudio@@YAXXZ
// FUNCTION: SHH360 0x832e1bb8 static ??__FSA_NAME_OUTPUT@StdAudio@@YAXXZ
