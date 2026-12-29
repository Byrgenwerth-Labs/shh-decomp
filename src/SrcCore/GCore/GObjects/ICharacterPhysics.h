#ifndef ICHARACTERPHYSICS_H
#define ICHARACTERPHYSICS_H

#include "../../../Slayer/Standard/StdRTTI.h"

struct ICharacter;
struct TVector;
struct TMatrix4;
struct TEventParams_PostPhysics;
struct TEventParams_Bump;
struct TEventOutput_Bump;
struct TDebugDrawOptions;
struct TWatchText;
struct TScriptMessage;
struct TCTweakUIAvatar;
template <class T> struct TArray;
namespace scripting { struct TSequence; }

enum TGCommitCharacterPhysicsType
{
	GCOMMIT_None = 0,
	GCOMMIT_GRAPPLEDEFEND = 1,
	GCOMMIT_MAGNET = 2,
	GCOMMIT_STALK = 3,
	GCOMMIT_WALLHUG = 4,
	GCOMMIT_UserType = 5,
	GCOMMIT_Count = 6
};



struct TCommitCharacterPhysics : public TRTTI /* +0x0 */
{
	ICharacter* pCharacter; /* +0x004 */









	RTTI_DECLARE(TCommitCharacterPhysics, TRTTI) // FUNCTION: SHH 0x106e98f0 // FUNCTION: SHH 0x106e9920 // FUNCTION: SHH 0x106e99c0 // FUNCTION: SHH 0x106e99f0 // FUNCTION: SHH360 0x82670f40 // FUNCTION: SHH360 0x82670f78 // FUNCTION: SHH360 0x82671010 // FUNCTION: SHH360 0x82670b98





	TCommitCharacterPhysics(ICharacter* _pCharacter) : pCharacter(_pCharacter) { }
	virtual ~TCommitCharacterPhysics() { }

	virtual bool AllowWallBumping() { return false; } // FUNCTION: SHH 0x106e9a10 // FUNCTION: SHH360 0x82670bb8
	virtual bool Tick(float) = 0;
	virtual void ApplyAnimationDelta(TVector& translation, float& rotationAngle, float t) { } // FUNCTION: SHH 0x106e9a20 // FUNCTION: SHH360 0x82670bc0
	virtual bool DoGroundDropCheck() { return false; } // FUNCTION: SHH 0x106e9a30 // FUNCTION: SHH360 0x82670bc8
	virtual bool FirstPersonIsValid() { return false; } // FUNCTION: SHH 0x106e9a40 // FUNCTION: SHH360 0x82670bd0

	virtual void Event_PostPhysics(TEventParams_PostPhysics& physics) { } // FUNCTION: SHH 0x106e9a50 // FUNCTION: SHH360 0x82670bd8


	virtual bool Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) { return false; } // FUNCTION: SHH 0x106e9a60 // FUNCTION: SHH360 0x82670be0

	virtual bool ChangeSequence(const scripting::TSequence* pNewSequence) { return true; } // FUNCTION: SHH 0x106e9a80 // FUNCTION: SHH360 0x82670be8

	virtual bool Removed() { return true; } // FUNCTION: SHH 0x106e9aa0 // FUNCTION: SHH360 0x82670bf0
	virtual bool CharacterAlwaysVertical() { return true; } // FUNCTION: SHH 0x106e9ab0 // FUNCTION: SHH360 0x82670bf8
	virtual TGCommitCharacterPhysicsType GetType() const = 0;
	virtual const char* Desc() = 0;


	virtual bool BlockVelocityChanges() { return false; } // FUNCTION: SHH 0x106e9ac0 // FUNCTION: SHH360 0x82670c00
	virtual void DoRenderFixup(TMatrix4& mPlayer) { } // FUNCTION: SHH 0x106e9ad0 // FUNCTION: SHH360 0x82670c08
	virtual bool WantRenderFixup() { return false; } // FUNCTION: SHH 0x106e9ae0 // FUNCTION: SHH360 0x82670c10
	virtual void PreAnimTranslation() { } // FUNCTION: SHH 0x106e9af0 // FUNCTION: SHH360 0x82670c18
	virtual void PostAnimTranslation() { } // FUNCTION: SHH 0x106e9b00 // FUNCTION: SHH360 0x82670c20
	virtual bool RequiresFixedTick() { return false; } // FUNCTION: SHH 0x106e9b10 // FUNCTION: SHH360 0x82670c28
	virtual bool RequiresBoneUpdates() { return false; } // FUNCTION: SHH 0x106e9b20 // FUNCTION: SHH360 0x82670c30
	virtual void HandleCapsulesBump(const TEventParams_Bump& params) { } // FUNCTION: SHH 0x106e9b30 // FUNCTION: SHH360 0x82670c38

	virtual void Render_Debug(const TDebugDrawOptions& options) { } // FUNCTION: SHH 0x106e9b40 // FUNCTION: SHH360 0x82670c40

	virtual bool GetDebugWatchInfo(TArray<TWatchText>& dList, TVector& worldOrigin) { return false; } // FUNCTION: SHH 0x106e9b50 // FUNCTION: SHH360 0x82670c48
	virtual void Event_ReceivedMessage_Script(TScriptMessage* pMessage) { } // FUNCTION: SHH 0x106e9b70 // FUNCTION: SHH360 0x82670c50
	virtual bool OverrideCharFixTicking() { return false; } // FUNCTION: SHH 0x106e9b80 // FUNCTION: SHH360 0x82670c58

	virtual void Prop_TweakUI(TCTweakUIAvatar* pAvatar) { } // FUNCTION: SHH 0x106e9b90 // FUNCTION: SHH360 0x82670c60
}; // sizeof 0x8

#endif
