#include "Commands.h"

const TIDString g_idsCommandInvalid = TIDStringLiteral("COMMAND_INVALID");
const TIDString g_idsCommandForward = TIDStringLiteral("COMMAND_FORWARD");
const TIDString g_idsCommandBackward = TIDStringLiteral("COMMAND_BACKWARD");
const TIDString g_idsCommandLeft = TIDStringLiteral("COMMAND_LEFT");
const TIDString g_idsCommandRight = TIDStringLiteral("COMMAND_RIGHT");
const TIDString g_idsCommandPunch = TIDStringLiteral("COMMAND_PUNCH");
const TIDString g_idsCommandKick = TIDStringLiteral("COMMAND_KICK");
const TIDString g_idsCommandJump = TIDStringLiteral("COMMAND_JUMP");
const TIDString g_idsCommandStalk = TIDStringLiteral("COMMAND_STALK");
const TIDString g_idsCommandBlock = TIDStringLiteral("COMMAND_BLOCK");
const TIDString g_idsCommandUse = TIDStringLiteral("COMMAND_USE");
const TIDString g_idsCommandReload = TIDStringLiteral("COMMAND_RELOAD");
const TIDString g_idsCommandInventory = TIDStringLiteral("COMMAND_INVENTORY");
const TIDString g_idsCommandInventoryPrev = TIDStringLiteral("COMMAND_INVENTORY_PREV");
const TIDString g_idsCommandInventoryNext = TIDStringLiteral("COMMAND_INVENTORY_NEXT");
const TIDString g_idsCommandInventoryUse = TIDStringLiteral("COMMAND_INVENTORY_USE");
const TIDString g_idsCommandInventoryExamine = TIDStringLiteral("COMMAND_INVENTORY_EXAMINE");
const TIDString g_idsCommandInventorySelect = TIDStringLiteral("COMMAND_INVENTORY_SELECT");
const TIDString g_idsCommandInventoryExit = TIDStringLiteral("COMMAND_INVENTORY_EXIT");
const TIDString g_idsCommandCamera = TIDStringLiteral("COMMAND_CAMERA");
const TIDString g_idsCommandCameraX = TIDStringLiteral("COMMAND_CAMERA_X");
const TIDString g_idsCommandCameraY = TIDStringLiteral("COMMAND_CAMERA_Y");
const TIDString g_idsCommandCameraZ = TIDStringLiteral("COMMAND_CAMERA_Z");
const TIDString g_idsCommandGameStart = TIDStringLiteral("COMMAND_GAME_START");
const TIDString g_idsCommandGameBack = TIDStringLiteral("COMMAND_GAME_BACK");
const TIDString g_idsCommandExt1 = TIDStringLiteral("COMMAND_EXT_1");
const TIDString g_idsCommandExt2 = TIDStringLiteral("COMMAND_EXT_2");

const TIDString g_idsCommandExt3 = TIDStringLiteral("COMMAND_EXT_3");
const TIDString g_idsCommandExt4 = TIDStringLiteral("COMMAND_EXT_4");
const TIDString g_idsCommandExt5 = TIDStringLiteral("COMMAND_EXT_5");
const TIDString g_idsCommandExt6 = TIDStringLiteral("COMMAND_EXT_6");

const TIDString g_idsCommandExt7 = TIDStringLiteral("COMMAND_EXT_7");
const TIDString g_idsCommandExt8 = TIDStringLiteral("COMMAND_EXT_8");

const TIDString g_idsCommandPeekLeft = TIDStringLiteral("COMMAND_PEEK_LEFT");
const TIDString g_idsCommandPeekRight = TIDStringLiteral("COMMAND_PEEK_RIGHT");
const TIDString g_idsCommandRoll = TIDStringLiteral("COMMAND_ROLL");

const TIDString g_idsCommandCameraLeft = TIDStringLiteral("COMMAND_CAMERA_LEFT");
const TIDString g_idsCommandCameraRight = TIDStringLiteral("COMMAND_CAMERA_RIGHT");
const TIDString g_idsCommandShowHud = TIDStringLiteral("COMMAND_SHOWHUD");
const TIDString g_idsCommandUILeft = TIDStringLiteral("COMMAND_UI_LEFT");
const TIDString g_idsCommandUIRight = TIDStringLiteral("COMMAND_UI_RIGHT");
const TIDString g_idsCommandUIUp = TIDStringLiteral("COMMAND_UI_UP");
const TIDString g_idsCommandUIDown = TIDStringLiteral("COMMAND_UI_DOWN");
const TIDString g_idsCommandUISelect = TIDStringLiteral("COMMAND_UI_SELECT");
const TIDString g_idsCommandUIDelete = TIDStringLiteral("COMMAND_UI_DELETE");
const TIDString g_idsCommandUIStart = TIDStringLiteral("COMMAND_UI_START");
const TIDString g_idsCommandUIBack = TIDStringLiteral("COMMAND_UI_BACK");
const TIDString g_idsCommandUITabNext = TIDStringLiteral("COMMAND_UI_TABNEXT");
const TIDString g_idsCommandUITabPrev = TIDStringLiteral("COMMAND_UI_TABPREV");
const TIDString g_idsCommandUIBlack = TIDStringLiteral("COMMAND_UI_BLACK");
const TIDString g_idsCommandUIWhite = TIDStringLiteral("COMMAND_UI_WHITE");
const TIDString g_idsCommandUIX = TIDStringLiteral("COMMAND_UI_X");
const TIDString g_idsCommandUIY = TIDStringLiteral("COMMAND_UI_Y");
const TIDString g_idsCommandUIStickDown = TIDStringLiteral("COMMAND_UI_STICKDOWN");

const TIDString g_idsCommandWeaponPrev = TIDStringLiteral("COMMAND_WEAPON_PREV");
const TIDString g_idsCommandWeaponNext = TIDStringLiteral("COMMAND_WEAPON_NEXT");
const TIDString g_idsCommandWeaponSelect = TIDStringLiteral("COMMAND_WEAPON_SELECT");
const TIDString g_idsCommandWeaponPack = TIDStringLiteral("COMMAND_WEAPON_PACK");
const TIDString g_idsCommandTurnLeft = TIDStringLiteral("COMMAND_TURNLEFT");
const TIDString g_idsCommandTurnRight = TIDStringLiteral("COMMAND_TURNRIGHT");

const TIDString g_idsCommandClimbUp = TIDStringLiteral("COMMAND_CLIMB_UP");
const TIDString g_idsCommandClimbDown = TIDStringLiteral("COMMAND_CLIMB_DOWN");

const TIDString g_idsCommandToggleHeld = TIDStringLiteral("COMMAND_TOGGLEHELD");
const TIDString g_idsCommandChangeWeaponMode = TIDStringLiteral("COMMAND_CHANGEWEAPONMODE");

const TIDString g_idsCommandLeftThumbStickButton = TIDStringLiteral("COMMAND_LEFT_THUMBSTICK_BUTTON");
const TIDString g_idsCommandRightThumbStickButton = TIDStringLiteral("COMMAND_RIGHT_THUMBSTICK_BUTTON");
const TIDString g_idsCommandSkipCutscene = TIDStringLiteral("COMMAND_SKIP_CUTSCENE");
const TIDString g_idsCommandToggleRun = TIDStringLiteral("COMMAND_TOGGLERUN");
const TIDString g_idsCommandCrouch = TIDStringLiteral("COMMAND_CROUCH");

#ifdef _XBOX
COMMAND TIDStringToCommand(const TIDString& idsCommand) // FUNCTION: SHH360 0x823d51b8
{
	if (idsCommand == g_idsCommandInvalid) return COMMAND_INVALID;
	else if (idsCommand == g_idsCommandForward) return COMMAND_FORWARD;
	else if (idsCommand == g_idsCommandBackward) return COMMAND_BACKWARD;
	else if (idsCommand == g_idsCommandLeft) return COMMAND_LEFT;
	else if (idsCommand == g_idsCommandRight) return COMMAND_RIGHT;
	else if (idsCommand == g_idsCommandPunch) return COMMAND_PUNCH;
	else if (idsCommand == g_idsCommandKick) return COMMAND_KICK;
	else if (idsCommand == g_idsCommandJump) return COMMAND_JUMP;
	else if (idsCommand == g_idsCommandStalk) return COMMAND_STALK;
	else if (idsCommand == g_idsCommandBlock) return COMMAND_BLOCK;
	else if (idsCommand == g_idsCommandUse) return COMMAND_USE;
	else if (idsCommand == g_idsCommandReload) return COMMAND_RELOAD;
	else if (idsCommand == g_idsCommandInventory) return COMMAND_INVENTORY;
	else if (idsCommand == g_idsCommandInventoryPrev) return COMMAND_INVENTORY_PREV;
	else if (idsCommand == g_idsCommandInventoryNext) return COMMAND_INVENTORY_NEXT;
	else if (idsCommand == g_idsCommandInventoryUse) return COMMAND_INVENTORY_USE;
	else if (idsCommand == g_idsCommandInventoryExamine) return COMMAND_INVENTORY_EXAMINE;
	else if (idsCommand == g_idsCommandInventorySelect) return COMMAND_INVENTORY_SELECT;
	else if (idsCommand == g_idsCommandInventoryExit) return COMMAND_INVENTORY_EXIT;
	else if (idsCommand == g_idsCommandCamera) return COMMAND_CAMERA;
	else if (idsCommand == g_idsCommandCameraX) return COMMAND_CAMERA_X;
	else if (idsCommand == g_idsCommandCameraY) return COMMAND_CAMERA_Y;
	else if (idsCommand == g_idsCommandCameraZ) return COMMAND_CAMERA_Z;
	else if (idsCommand == g_idsCommandGameStart) return COMMAND_GAME_START;
	else if (idsCommand == g_idsCommandGameBack) return COMMAND_GAME_BACK;
	else if (idsCommand == g_idsCommandExt1) return COMMAND_EXT_1;
	else if (idsCommand == g_idsCommandExt2) return COMMAND_EXT_2;

	else if (idsCommand == g_idsCommandExt3) return COMMAND_EXT_3;
	else if (idsCommand == g_idsCommandExt4) return COMMAND_EXT_4;
	else if (idsCommand == g_idsCommandExt5) return COMMAND_EXT_5;
	else if (idsCommand == g_idsCommandExt6) return COMMAND_EXT_6;

	else if (idsCommand == g_idsCommandExt7) return COMMAND_EXT_7;
	else if (idsCommand == g_idsCommandExt8) return COMMAND_EXT_8;

	else if (idsCommand == g_idsCommandPeekLeft) return COMMAND_PEEK_LEFT;
	else if (idsCommand == g_idsCommandPeekRight) return COMMAND_PEEK_RIGHT;
	else if (idsCommand == g_idsCommandRoll) return COMMAND_ROLL;

	else if (idsCommand == g_idsCommandCameraLeft) return COMMAND_CAMERA_LEFT;
	else if (idsCommand == g_idsCommandCameraRight) return COMMAND_CAMERA_RIGHT;
	else if (idsCommand == g_idsCommandShowHud) return COMMAND_SHOWHUD;
	else if (idsCommand == g_idsCommandUILeft) return COMMAND_UI_LEFT;
	else if (idsCommand == g_idsCommandUIRight) return COMMAND_UI_RIGHT;
	else if (idsCommand == g_idsCommandUIUp) return COMMAND_UI_UP;
	else if (idsCommand == g_idsCommandUIDown) return COMMAND_UI_DOWN;
	else if (idsCommand == g_idsCommandUISelect) return COMMAND_UI_SELECT;
	else if (idsCommand == g_idsCommandUIDelete) return COMMAND_UI_DELETE;
	else if (idsCommand == g_idsCommandUIStart) return COMMAND_UI_START;
	else if (idsCommand == g_idsCommandUIBack) return COMMAND_UI_BACK;
	else if (idsCommand == g_idsCommandUITabNext) return COMMAND_UI_TABNEXT;
	else if (idsCommand == g_idsCommandUITabPrev) return COMMAND_UI_TABPREV;
	else if (idsCommand == g_idsCommandUIBlack) return COMMAND_UI_BLACK;
	else if (idsCommand == g_idsCommandUIWhite) return COMMAND_UI_WHITE;
	else if (idsCommand == g_idsCommandUIX) return COMMAND_UI_X;
	else if (idsCommand == g_idsCommandUIY) return COMMAND_UI_Y;
	else if (idsCommand == g_idsCommandUIStickDown) return COMMAND_UI_STICKDOWN;

	else if (idsCommand == g_idsCommandWeaponPrev) return COMMAND_WEAPON_PREV;
	else if (idsCommand == g_idsCommandWeaponNext) return COMMAND_WEAPON_NEXT;
	else if (idsCommand == g_idsCommandWeaponSelect) return COMMAND_WEAPON_SELECT;
	else if (idsCommand == g_idsCommandWeaponPack) return COMMAND_WEAPON_PACK;
	else if (idsCommand == g_idsCommandTurnLeft) return COMMAND_TURNLEFT;
	else if (idsCommand == g_idsCommandTurnRight) return COMMAND_TURNRIGHT;

	else if (idsCommand == g_idsCommandClimbUp) return COMMAND_CLIMB_UP;
	else if (idsCommand == g_idsCommandClimbDown) return COMMAND_CLIMB_DOWN;

	else if (idsCommand == g_idsCommandToggleHeld) return COMMAND_TOGGLEHELD;
	else if (idsCommand == g_idsCommandChangeWeaponMode) return COMMAND_CHANGEWEAPONMODE;

	else if (idsCommand == g_idsCommandLeftThumbStickButton) return COMMAND_LEFT_THUMBSTICK_BUTTON;
	else if (idsCommand == g_idsCommandRightThumbStickButton) return COMMAND_RIGHT_THUMBSTICK_BUTTON;
	else if (idsCommand == g_idsCommandSkipCutscene) return COMMAND_SKIP_CUTSCENE;
	else if (idsCommand == g_idsCommandToggleRun) return COMMAND_TOGGLERUN;
	else if (idsCommand == g_idsCommandCrouch) return COMMAND_CROUCH;

	else return COMMAND_INVALID;
}

const TIDString& CommandToTIDString(COMMAND command) // FUNCTION: SHH360 0x823d61f8
{
	if (command == COMMAND_INVALID) return g_idsCommandInvalid;
	else if (command == COMMAND_FORWARD) return g_idsCommandForward;
	else if (command == COMMAND_BACKWARD) return g_idsCommandBackward;
	else if (command == COMMAND_LEFT) return g_idsCommandLeft;
	else if (command == COMMAND_RIGHT) return g_idsCommandRight;
	else if (command == COMMAND_PUNCH) return g_idsCommandPunch;
	else if (command == COMMAND_KICK) return g_idsCommandKick;
	else if (command == COMMAND_JUMP) return g_idsCommandJump;
	else if (command == COMMAND_STALK) return g_idsCommandStalk;
	else if (command == COMMAND_BLOCK) return g_idsCommandBlock;
	else if (command == COMMAND_USE) return g_idsCommandUse;
	else if (command == COMMAND_RELOAD) return g_idsCommandReload;
	else if (command == COMMAND_INVENTORY) return g_idsCommandInventory;
	else if (command == COMMAND_INVENTORY_PREV) return g_idsCommandInventoryPrev;
	else if (command == COMMAND_INVENTORY_NEXT) return g_idsCommandInventoryNext;
	else if (command == COMMAND_INVENTORY_USE) return g_idsCommandInventoryUse;
	else if (command == COMMAND_INVENTORY_EXAMINE) return g_idsCommandInventoryExamine;
	else if (command == COMMAND_INVENTORY_SELECT) return g_idsCommandInventorySelect;
	else if (command == COMMAND_INVENTORY_EXIT) return g_idsCommandInventoryExit;
	else if (command == COMMAND_CAMERA) return g_idsCommandCamera;
	else if (command == COMMAND_CAMERA_X) return g_idsCommandCameraX;
	else if (command == COMMAND_CAMERA_Y) return g_idsCommandCameraY;
	else if (command == COMMAND_CAMERA_Z) return g_idsCommandCameraZ;
	else if (command == COMMAND_GAME_START) return g_idsCommandGameStart;
	else if (command == COMMAND_GAME_BACK) return g_idsCommandGameBack;
	else if (command == COMMAND_EXT_1) return g_idsCommandExt1;
	else if (command == COMMAND_EXT_2) return g_idsCommandExt2;

	else if (command == COMMAND_EXT_3) return g_idsCommandExt3;
	else if (command == COMMAND_EXT_4) return g_idsCommandExt4;
	else if (command == COMMAND_EXT_5) return g_idsCommandExt5;
	else if (command == COMMAND_EXT_6) return g_idsCommandExt6;

	else if (command == COMMAND_EXT_7) return g_idsCommandExt7;
	else if (command == COMMAND_EXT_8) return g_idsCommandExt8;

	else if (command == COMMAND_PEEK_LEFT) return g_idsCommandPeekLeft;
	else if (command == COMMAND_PEEK_RIGHT) return g_idsCommandPeekRight;
	else if (command == COMMAND_ROLL) return g_idsCommandRoll;

	else if (command == COMMAND_CAMERA_LEFT) return g_idsCommandCameraLeft;
	else if (command == COMMAND_CAMERA_RIGHT) return g_idsCommandCameraRight;
	else if (command == COMMAND_SHOWHUD) return g_idsCommandShowHud;
	else if (command == COMMAND_UI_LEFT) return g_idsCommandUILeft;
	else if (command == COMMAND_UI_RIGHT) return g_idsCommandUIRight;
	else if (command == COMMAND_UI_UP) return g_idsCommandUIUp;
	else if (command == COMMAND_UI_DOWN) return g_idsCommandUIDown;
	else if (command == COMMAND_UI_SELECT) return g_idsCommandUISelect;
	else if (command == COMMAND_UI_DELETE) return g_idsCommandUIDelete;
	else if (command == COMMAND_UI_START) return g_idsCommandUIStart;
	else if (command == COMMAND_UI_BACK) return g_idsCommandUIBack;
	else if (command == COMMAND_UI_TABNEXT) return g_idsCommandUITabNext;
	else if (command == COMMAND_UI_TABPREV) return g_idsCommandUITabPrev;
	else if (command == COMMAND_UI_BLACK) return g_idsCommandUIBlack;
	else if (command == COMMAND_UI_WHITE) return g_idsCommandUIWhite;
	else if (command == COMMAND_UI_X) return g_idsCommandUIX;
	else if (command == COMMAND_UI_Y) return g_idsCommandUIY;
	else if (command == COMMAND_UI_STICKDOWN) return g_idsCommandUIStickDown;

	else if (command == COMMAND_WEAPON_PREV) return g_idsCommandWeaponPrev;
	else if (command == COMMAND_WEAPON_NEXT) return g_idsCommandWeaponNext;
	else if (command == COMMAND_WEAPON_SELECT) return g_idsCommandWeaponSelect;
	else if (command == COMMAND_WEAPON_PACK) return g_idsCommandWeaponPack;
	else if (command == COMMAND_TURNLEFT) return g_idsCommandTurnLeft;
	else if (command == COMMAND_TURNRIGHT) return g_idsCommandTurnRight;

	else if (command == COMMAND_CLIMB_UP) return g_idsCommandClimbUp;
	else if (command == COMMAND_CLIMB_DOWN) return g_idsCommandClimbDown;

	else if (command == COMMAND_TOGGLEHELD) return g_idsCommandToggleHeld;
	else if (command == COMMAND_CHANGEWEAPONMODE) return g_idsCommandChangeWeaponMode;

	else if (command == COMMAND_LEFT_THUMBSTICK_BUTTON) return g_idsCommandLeftThumbStickButton;
	else if (command == COMMAND_RIGHT_THUMBSTICK_BUTTON) return g_idsCommandRightThumbStickButton;
	else if (command == COMMAND_SKIP_CUTSCENE) return g_idsCommandSkipCutscene;
	else if (command == COMMAND_TOGGLERUN) return g_idsCommandToggleRun;
	else if (command == COMMAND_CROUCH) return g_idsCommandCrouch;

	else return g_idsCommandInvalid;
}
#else
const TIDString g_idsCommandMouseX = TIDStringLiteral("COMMAND_MOUSE_X");
const TIDString g_idsCommandMouseY = TIDStringLiteral("COMMAND_MOUSE_Y");
const TIDString g_idsCommandMouseLeftClick = TIDStringLiteral("COMMAND_MOUSE_LEFT_CLICK");
const TIDString g_idsCommandMouseRightClick = TIDStringLiteral("COMMAND_MOUSE_RIGHT_CLICK");

const TIDString g_idsCommandWeapon1 = TIDStringLiteral("COMMAND_WEAPON_1");
const TIDString g_idsCommandWeapon2 = TIDStringLiteral("COMMAND_WEAPON_2");
const TIDString g_idsCommandWeapon3 = TIDStringLiteral("COMMAND_WEAPON_3");
const TIDString g_idsCommandWeapon4 = TIDStringLiteral("COMMAND_WEAPON_4");
const TIDString g_idsCommandWeapon5 = TIDStringLiteral("COMMAND_WEAPON_5");
const TIDString g_idsCommandWeapon6 = TIDStringLiteral("COMMAND_WEAPON_6");
const TIDString g_idsCommandWeapon7 = TIDStringLiteral("COMMAND_WEAPON_7");
const TIDString g_idsCommandWeapon8 = TIDStringLiteral("COMMAND_WEAPON_8");

static const TIDString s_idsCommand_0x59 = TIDStringLiteral("COMMAND_SWEET_HACK_TURN_LEFT"); // 0x11a9451c
static const TIDString s_idsCommand_0x5a = TIDStringLiteral("COMMAND_SWEET_HACK_TURN_RIGHT"); // 0x11a943b4
static const TIDString s_idsCommand_0x5b = TIDStringLiteral("COMMAND_SWEET_HACK_LOOK_UP"); // 0x11a9442c
static const TIDString s_idsCommand_0x5c = TIDStringLiteral("COMMAND_SWEET_HACK_LOOK_DOWN"); // 0x11a94504

unsigned char TIDStringToCommand(const TIDString& id) // FUNCTION: SHH 0x1030d460
{
	if (id == g_idsCommandInvalid) return 0x5d;
	else if (id == g_idsCommandForward) return 0;
	else if (id == g_idsCommandBackward) return 1;
	else if (id == g_idsCommandLeft) return 2;
	else if (id == g_idsCommandRight) return 3;
	else if (id == g_idsCommandPunch) return 4;
	else if (id == g_idsCommandKick) return 5;
	else if (id == g_idsCommandJump) return 6;
	else if (id == g_idsCommandStalk) return 7;
	else if (id == g_idsCommandBlock) return 8;
	else if (id == g_idsCommandUse) return 9;
	else if (id == g_idsCommandReload) return 0xa;
	else if (id == g_idsCommandInventory) return 0xb;
	else if (id == g_idsCommandInventoryPrev) return 0xc;
	else if (id == g_idsCommandInventoryNext) return 0xd;
	else if (id == g_idsCommandInventoryUse) return 0xe;
	else if (id == g_idsCommandInventoryExamine) return 0xf;
	else if (id == g_idsCommandInventorySelect) return 0x10;
	else if (id == g_idsCommandInventoryExit) return 0x11;
	else if (id == g_idsCommandCamera) return 0x12;
	else if (id == g_idsCommandCameraX) return 0x13;
	else if (id == g_idsCommandCameraY) return 0x14;
	else if (id == g_idsCommandCameraZ) return 0x15;
	else if (id == g_idsCommandGameStart) return 0x16;
	else if (id == g_idsCommandGameBack) return 0x17;
	else if (id == g_idsCommandExt1) return 0x18;
	else if (id == g_idsCommandExt2) return 0x19;
	else if (id == g_idsCommandExt3) return 0x1a;
	else if (id == g_idsCommandExt4) return 0x1b;
	else if (id == g_idsCommandExt5) return 0x1c;
	else if (id == g_idsCommandExt6) return 0x1d;
	else if (id == g_idsCommandExt7) return 0x1e;
	else if (id == g_idsCommandExt8) return 0x1f;
	else if (id == g_idsCommandPeekLeft) return 0x20;
	else if (id == g_idsCommandPeekRight) return 0x21;
	else if (id == g_idsCommandRoll) return 0x22;
	else if (id == g_idsCommandCameraLeft) return 0x23;
	else if (id == g_idsCommandCameraRight) return 0x24;
	else if (id == g_idsCommandShowHud) return 0x25;
	else if (id == g_idsCommandUILeft) return 0x26;
	else if (id == g_idsCommandUIRight) return 0x27;
	else if (id == g_idsCommandUIUp) return 0x28;
	else if (id == g_idsCommandUIDown) return 0x29;
	else if (id == g_idsCommandUISelect) return 0x2e;
	else if (id == g_idsCommandUIDelete) return 0x2f;
	else if (id == g_idsCommandUIStart) return 0x30;
	else if (id == g_idsCommandUIBack) return 0x31;
	else if (id == g_idsCommandUITabNext) return 0x32;
	else if (id == g_idsCommandUITabPrev) return 0x33;
	else if (id == g_idsCommandUIBlack) return 0x34;
	else if (id == g_idsCommandUIWhite) return 0x35;
	else if (id == g_idsCommandUIX) return 0x36;
	else if (id == g_idsCommandUIY) return 0x37;
	else if (id == g_idsCommandUIStickDown) return 0x38;
	else if (id == g_idsCommandWeaponPrev) return 0x39;
	else if (id == g_idsCommandWeaponNext) return 0x3a;
	else if (id == g_idsCommandWeaponSelect) return 0x3b;
	else if (id == g_idsCommandWeaponPack) return 0x3c;
	else if (id == g_idsCommandTurnLeft) return 0x3d;
	else if (id == g_idsCommandTurnRight) return 0x3e;
	else if (id == g_idsCommandClimbUp) return 0x3f;
	else if (id == g_idsCommandClimbDown) return 0x40;
	else if (id == g_idsCommandToggleHeld) return 0x41;
	else if (id == g_idsCommandChangeWeaponMode) return 0x42;
	else if (id == g_idsCommandLeftThumbStickButton) return 0x43;
	else if (id == g_idsCommandRightThumbStickButton) return 0x44;
	else if (id == g_idsCommandSkipCutscene) return 0x45;
	else if (id == g_idsCommandToggleRun) return 0x46;
	else if (id == g_idsCommandCrouch) return 0x47;
	else if (id == g_idsCommandMouseX) return 0x4d;
	else if (id == g_idsCommandMouseY) return 0x4e;
	else if (id == g_idsCommandMouseLeftClick) return 0x4f;
	else if (id == g_idsCommandMouseRightClick) return 0x50;
	else if (id == g_idsCommandWeapon1) return 0x51;
	else if (id == g_idsCommandWeapon2) return 0x52;
	else if (id == g_idsCommandWeapon3) return 0x53;
	else if (id == g_idsCommandWeapon4) return 0x54;
	else if (id == g_idsCommandWeapon5) return 0x55;
	else if (id == g_idsCommandWeapon6) return 0x56;
	else if (id == g_idsCommandWeapon7) return 0x57;
	else if (id == g_idsCommandWeapon8) return 0x58;
	else if (id == s_idsCommand_0x59) return 0x59;
	else if (id == s_idsCommand_0x5a) return 0x5a;
	else if (id == s_idsCommand_0x5b) return 0x5b;
	else if (id == s_idsCommand_0x5c) return 0x5c;
	else return 0x5d;
}

const TIDString& CommandToTIDString(unsigned char cmd) // FUNCTION: SHH 0x1030e050
{
	if (cmd == 0x5d) return g_idsCommandInvalid;
	else if (cmd == 0) return g_idsCommandForward;
	else if (cmd == 1) return g_idsCommandBackward;
	else if (cmd == 2) return g_idsCommandLeft;
	else if (cmd == 3) return g_idsCommandRight;
	else if (cmd == 4) return g_idsCommandPunch;
	else if (cmd == 5) return g_idsCommandKick;
	else if (cmd == 6) return g_idsCommandJump;
	else if (cmd == 7) return g_idsCommandStalk;
	else if (cmd == 8) return g_idsCommandBlock;
	else if (cmd == 9) return g_idsCommandUse;
	else if (cmd == 0xa) return g_idsCommandReload;
	else if (cmd == 0xb) return g_idsCommandInventory;
	else if (cmd == 0xc) return g_idsCommandInventoryPrev;
	else if (cmd == 0xd) return g_idsCommandInventoryNext;
	else if (cmd == 0xe) return g_idsCommandInventoryUse;
	else if (cmd == 0xf) return g_idsCommandInventoryExamine;
	else if (cmd == 0x10) return g_idsCommandInventorySelect;
	else if (cmd == 0x11) return g_idsCommandInventoryExit;
	else if (cmd == 0x12) return g_idsCommandCamera;
	else if (cmd == 0x13) return g_idsCommandCameraX;
	else if (cmd == 0x14) return g_idsCommandCameraY;
	else if (cmd == 0x15) return g_idsCommandCameraZ;
	else if (cmd == 0x16) return g_idsCommandGameStart;
	else if (cmd == 0x17) return g_idsCommandGameBack;
	else if (cmd == 0x18) return g_idsCommandExt1;
	else if (cmd == 0x19) return g_idsCommandExt2;
	else if (cmd == 0x1a) return g_idsCommandExt3;
	else if (cmd == 0x1b) return g_idsCommandExt4;
	else if (cmd == 0x1c) return g_idsCommandExt5;
	else if (cmd == 0x1d) return g_idsCommandExt6;
	else if (cmd == 0x1e) return g_idsCommandExt7;
	else if (cmd == 0x1f) return g_idsCommandExt8;
	else if (cmd == 0x20) return g_idsCommandPeekLeft;
	else if (cmd == 0x21) return g_idsCommandPeekRight;
	else if (cmd == 0x22) return g_idsCommandRoll;
	else if (cmd == 0x23) return g_idsCommandCameraLeft;
	else if (cmd == 0x24) return g_idsCommandCameraRight;
	else if (cmd == 0x25) return g_idsCommandShowHud;
	else if (cmd == 0x26) return g_idsCommandUILeft;
	else if (cmd == 0x27) return g_idsCommandUIRight;
	else if (cmd == 0x28) return g_idsCommandUIUp;
	else if (cmd == 0x29) return g_idsCommandUIDown;
	else if (cmd == 0x2e) return g_idsCommandUISelect;
	else if (cmd == 0x2f) return g_idsCommandUIDelete;
	else if (cmd == 0x30) return g_idsCommandUIStart;
	else if (cmd == 0x31) return g_idsCommandUIBack;
	else if (cmd == 0x32) return g_idsCommandUITabNext;
	else if (cmd == 0x33) return g_idsCommandUITabPrev;
	else if (cmd == 0x34) return g_idsCommandUIBlack;
	else if (cmd == 0x35) return g_idsCommandUIWhite;
	else if (cmd == 0x36) return g_idsCommandUIX;
	else if (cmd == 0x37) return g_idsCommandUIY;
	else if (cmd == 0x38) return g_idsCommandUIStickDown;
	else if (cmd == 0x39) return g_idsCommandWeaponPrev;
	else if (cmd == 0x3a) return g_idsCommandWeaponNext;
	else if (cmd == 0x3b) return g_idsCommandWeaponSelect;
	else if (cmd == 0x3c) return g_idsCommandWeaponPack;
	else if (cmd == 0x3d) return g_idsCommandTurnLeft;
	else if (cmd == 0x3e) return g_idsCommandTurnRight;
	else if (cmd == 0x3f) return g_idsCommandClimbUp;
	else if (cmd == 0x40) return g_idsCommandClimbDown;
	else if (cmd == 0x41) return g_idsCommandToggleHeld;
	else if (cmd == 0x42) return g_idsCommandChangeWeaponMode;
	else if (cmd == 0x43) return g_idsCommandLeftThumbStickButton;
	else if (cmd == 0x44) return g_idsCommandRightThumbStickButton;
	else if (cmd == 0x45) return g_idsCommandSkipCutscene;
	else if (cmd == 0x46) return g_idsCommandToggleRun;
	else if (cmd == 0x47) return g_idsCommandCrouch;
	else if (cmd == 0x4d) return g_idsCommandMouseX;
	else if (cmd == 0x4e) return g_idsCommandMouseY;
	else if (cmd == 0x4f) return g_idsCommandMouseLeftClick;
	else if (cmd == 0x50) return g_idsCommandMouseRightClick;
	else if (cmd == 0x51) return g_idsCommandWeapon1;
	else if (cmd == 0x52) return g_idsCommandWeapon2;
	else if (cmd == 0x53) return g_idsCommandWeapon3;
	else if (cmd == 0x54) return g_idsCommandWeapon4;
	else if (cmd == 0x55) return g_idsCommandWeapon5;
	else if (cmd == 0x56) return g_idsCommandWeapon6;
	else if (cmd == 0x57) return g_idsCommandWeapon7;
	else if (cmd == 0x58) return g_idsCommandWeapon8;
	else if (cmd == 0x59) return s_idsCommand_0x59;
	else if (cmd == 0x5a) return s_idsCommand_0x5a;
	else if (cmd == 0x5b) return s_idsCommand_0x5b;
	else if (cmd == 0x5c) return s_idsCommand_0x5c;
	else return g_idsCommandInvalid;
}
#endif

// FUNCTION: SHH360 0x8318e1f8 static ??__Eg_idsCommandInvalid@@YAXXZ
// FUNCTION: SHH360 0x8318e238 static ??__Eg_idsCommandForward@@YAXXZ
// FUNCTION: SHH360 0x8318e278 static ??__Eg_idsCommandBackward@@YAXXZ
// FUNCTION: SHH360 0x8318e2b8 static ??__Eg_idsCommandLeft@@YAXXZ
// FUNCTION: SHH360 0x8318e2f8 static ??__Eg_idsCommandRight@@YAXXZ
// FUNCTION: SHH360 0x8318e338 static ??__Eg_idsCommandPunch@@YAXXZ
// FUNCTION: SHH360 0x8318e378 static ??__Eg_idsCommandKick@@YAXXZ
// FUNCTION: SHH360 0x8318e3b8 static ??__Eg_idsCommandJump@@YAXXZ
// FUNCTION: SHH360 0x8318e3f8 static ??__Eg_idsCommandStalk@@YAXXZ
// FUNCTION: SHH360 0x8318e438 static ??__Eg_idsCommandBlock@@YAXXZ
// FUNCTION: SHH360 0x8318e478 static ??__Eg_idsCommandUse@@YAXXZ
// FUNCTION: SHH360 0x8318e4b8 static ??__Eg_idsCommandReload@@YAXXZ
// FUNCTION: SHH360 0x8318e4f8 static ??__Eg_idsCommandInventory@@YAXXZ
// FUNCTION: SHH360 0x8318e538 static ??__Eg_idsCommandInventoryPrev@@YAXXZ
// FUNCTION: SHH360 0x8318e578 static ??__Eg_idsCommandInventoryNext@@YAXXZ
// FUNCTION: SHH360 0x8318e5b8 static ??__Eg_idsCommandInventoryUse@@YAXXZ
// FUNCTION: SHH360 0x8318e5f8 static ??__Eg_idsCommandInventoryExamine@@YAXXZ
// FUNCTION: SHH360 0x8318e638 static ??__Eg_idsCommandInventorySelect@@YAXXZ
// FUNCTION: SHH360 0x8318e678 static ??__Eg_idsCommandInventoryExit@@YAXXZ
// FUNCTION: SHH360 0x8318e6b8 static ??__Eg_idsCommandCamera@@YAXXZ
// FUNCTION: SHH360 0x8318e6f8 static ??__Eg_idsCommandCameraX@@YAXXZ
// FUNCTION: SHH360 0x8318e738 static ??__Eg_idsCommandCameraY@@YAXXZ
// FUNCTION: SHH360 0x8318e778 static ??__Eg_idsCommandCameraZ@@YAXXZ
// FUNCTION: SHH360 0x8318e7b8 static ??__Eg_idsCommandGameStart@@YAXXZ
// FUNCTION: SHH360 0x8318e7f8 static ??__Eg_idsCommandGameBack@@YAXXZ
// FUNCTION: SHH360 0x8318e838 static ??__Eg_idsCommandExt1@@YAXXZ
// FUNCTION: SHH360 0x8318e878 static ??__Eg_idsCommandExt2@@YAXXZ
// FUNCTION: SHH360 0x8318e8b8 static ??__Eg_idsCommandExt3@@YAXXZ
// FUNCTION: SHH360 0x8318e8f8 static ??__Eg_idsCommandExt4@@YAXXZ
// FUNCTION: SHH360 0x8318e938 static ??__Eg_idsCommandExt5@@YAXXZ
// FUNCTION: SHH360 0x8318e978 static ??__Eg_idsCommandExt6@@YAXXZ
// FUNCTION: SHH360 0x8318e9b8 static ??__Eg_idsCommandExt7@@YAXXZ
// FUNCTION: SHH360 0x8318e9f8 static ??__Eg_idsCommandExt8@@YAXXZ
// FUNCTION: SHH360 0x8318ea38 static ??__Eg_idsCommandPeekLeft@@YAXXZ
// FUNCTION: SHH360 0x8318ea78 static ??__Eg_idsCommandPeekRight@@YAXXZ
// FUNCTION: SHH360 0x8318eab8 static ??__Eg_idsCommandRoll@@YAXXZ
// FUNCTION: SHH360 0x8318eaf8 static ??__Eg_idsCommandCameraLeft@@YAXXZ
// FUNCTION: SHH360 0x8318eb38 static ??__Eg_idsCommandCameraRight@@YAXXZ
// FUNCTION: SHH360 0x8318eb78 static ??__Eg_idsCommandShowHud@@YAXXZ
// FUNCTION: SHH360 0x8318ebb8 static ??__Eg_idsCommandUILeft@@YAXXZ
// FUNCTION: SHH360 0x8318ebf8 static ??__Eg_idsCommandUIRight@@YAXXZ
// FUNCTION: SHH360 0x8318ec38 static ??__Eg_idsCommandUIUp@@YAXXZ
// FUNCTION: SHH360 0x8318ec78 static ??__Eg_idsCommandUIDown@@YAXXZ
// FUNCTION: SHH360 0x8318ecb8 static ??__Eg_idsCommandUISelect@@YAXXZ
// FUNCTION: SHH360 0x8318ecf8 static ??__Eg_idsCommandUIDelete@@YAXXZ
// FUNCTION: SHH360 0x8318ed38 static ??__Eg_idsCommandUIStart@@YAXXZ
// FUNCTION: SHH360 0x8318ed78 static ??__Eg_idsCommandUIBack@@YAXXZ
// FUNCTION: SHH360 0x8318edb8 static ??__Eg_idsCommandUITabNext@@YAXXZ
// FUNCTION: SHH360 0x8318edf8 static ??__Eg_idsCommandUITabPrev@@YAXXZ
// FUNCTION: SHH360 0x8318ee38 static ??__Eg_idsCommandUIBlack@@YAXXZ
// FUNCTION: SHH360 0x8318ee78 static ??__Eg_idsCommandUIWhite@@YAXXZ
// FUNCTION: SHH360 0x8318eeb8 static ??__Eg_idsCommandUIX@@YAXXZ
// FUNCTION: SHH360 0x8318eef8 static ??__Eg_idsCommandUIY@@YAXXZ
// FUNCTION: SHH360 0x8318ef38 static ??__Eg_idsCommandUIStickDown@@YAXXZ
// FUNCTION: SHH360 0x8318ef78 static ??__Eg_idsCommandWeaponPrev@@YAXXZ
// FUNCTION: SHH360 0x8318efb8 static ??__Eg_idsCommandWeaponNext@@YAXXZ
// FUNCTION: SHH360 0x8318eff8 static ??__Eg_idsCommandWeaponSelect@@YAXXZ
// FUNCTION: SHH360 0x8318f038 static ??__Eg_idsCommandWeaponPack@@YAXXZ
// FUNCTION: SHH360 0x8318f078 static ??__Eg_idsCommandTurnLeft@@YAXXZ
// FUNCTION: SHH360 0x8318f0b8 static ??__Eg_idsCommandTurnRight@@YAXXZ
// FUNCTION: SHH360 0x8318f0f8 static ??__Eg_idsCommandClimbUp@@YAXXZ
// FUNCTION: SHH360 0x8318f138 static ??__Eg_idsCommandClimbDown@@YAXXZ
// FUNCTION: SHH360 0x8318f178 static ??__Eg_idsCommandToggleHeld@@YAXXZ
// FUNCTION: SHH360 0x8318f1b8 static ??__Eg_idsCommandChangeWeaponMode@@YAXXZ
// FUNCTION: SHH360 0x8318f1f8 static ??__Eg_idsCommandLeftThumbStickButton@@YAXXZ
// FUNCTION: SHH360 0x8318f238 static ??__Eg_idsCommandRightThumbStickButton@@YAXXZ
// FUNCTION: SHH360 0x8318f278 static ??__Eg_idsCommandSkipCutscene@@YAXXZ
// FUNCTION: SHH360 0x8318f2b8 static ??__Eg_idsCommandToggleRun@@YAXXZ
// FUNCTION: SHH360 0x8318f2f8 static ??__Eg_idsCommandCrouch@@YAXXZ
// FUNCTION: SHH360 0x832de180 static ??__Fg_idsCommandInvalid@@YAXXZ
// FUNCTION: SHH360 0x832de190 static ??__Fg_idsCommandForward@@YAXXZ
// FUNCTION: SHH360 0x832de1a0 static ??__Fg_idsCommandBackward@@YAXXZ
// FUNCTION: SHH360 0x832de1b0 static ??__Fg_idsCommandLeft@@YAXXZ
// FUNCTION: SHH360 0x832de1c0 static ??__Fg_idsCommandRight@@YAXXZ
// FUNCTION: SHH360 0x832de1d0 static ??__Fg_idsCommandPunch@@YAXXZ
// FUNCTION: SHH360 0x832de1e0 static ??__Fg_idsCommandKick@@YAXXZ
// FUNCTION: SHH360 0x832de1f0 static ??__Fg_idsCommandJump@@YAXXZ
// FUNCTION: SHH360 0x832de200 static ??__Fg_idsCommandStalk@@YAXXZ
// FUNCTION: SHH360 0x832de210 static ??__Fg_idsCommandBlock@@YAXXZ
// FUNCTION: SHH360 0x832de220 static ??__Fg_idsCommandUse@@YAXXZ
// FUNCTION: SHH360 0x832de230 static ??__Fg_idsCommandReload@@YAXXZ
// FUNCTION: SHH360 0x832de240 static ??__Fg_idsCommandInventory@@YAXXZ
// FUNCTION: SHH360 0x832de250 static ??__Fg_idsCommandInventoryPrev@@YAXXZ
// FUNCTION: SHH360 0x832de260 static ??__Fg_idsCommandInventoryNext@@YAXXZ
// FUNCTION: SHH360 0x832de270 static ??__Fg_idsCommandInventoryUse@@YAXXZ
// FUNCTION: SHH360 0x832de280 static ??__Fg_idsCommandInventoryExamine@@YAXXZ
// FUNCTION: SHH360 0x832de290 static ??__Fg_idsCommandInventorySelect@@YAXXZ
// FUNCTION: SHH360 0x832de2a0 static ??__Fg_idsCommandInventoryExit@@YAXXZ
// FUNCTION: SHH360 0x832de2b0 static ??__Fg_idsCommandCamera@@YAXXZ
// FUNCTION: SHH360 0x832de2c0 static ??__Fg_idsCommandCameraX@@YAXXZ
// FUNCTION: SHH360 0x832de2d0 static ??__Fg_idsCommandCameraY@@YAXXZ
// FUNCTION: SHH360 0x832de2e0 static ??__Fg_idsCommandCameraZ@@YAXXZ
// FUNCTION: SHH360 0x832de2f0 static ??__Fg_idsCommandGameStart@@YAXXZ
// FUNCTION: SHH360 0x832de300 static ??__Fg_idsCommandGameBack@@YAXXZ
// FUNCTION: SHH360 0x832de310 static ??__Fg_idsCommandExt1@@YAXXZ
// FUNCTION: SHH360 0x832de320 static ??__Fg_idsCommandExt2@@YAXXZ
// FUNCTION: SHH360 0x832de330 static ??__Fg_idsCommandExt3@@YAXXZ
// FUNCTION: SHH360 0x832de340 static ??__Fg_idsCommandExt4@@YAXXZ
// FUNCTION: SHH360 0x832de350 static ??__Fg_idsCommandExt5@@YAXXZ
// FUNCTION: SHH360 0x832de360 static ??__Fg_idsCommandExt6@@YAXXZ
// FUNCTION: SHH360 0x832de370 static ??__Fg_idsCommandExt7@@YAXXZ
// FUNCTION: SHH360 0x832de380 static ??__Fg_idsCommandExt8@@YAXXZ
// FUNCTION: SHH360 0x832de390 static ??__Fg_idsCommandPeekLeft@@YAXXZ
// FUNCTION: SHH360 0x832de3a0 static ??__Fg_idsCommandPeekRight@@YAXXZ
// FUNCTION: SHH360 0x832de3b0 static ??__Fg_idsCommandRoll@@YAXXZ
// FUNCTION: SHH360 0x832de3c0 static ??__Fg_idsCommandCameraLeft@@YAXXZ
// FUNCTION: SHH360 0x832de3d0 static ??__Fg_idsCommandCameraRight@@YAXXZ
// FUNCTION: SHH360 0x832de3e0 static ??__Fg_idsCommandShowHud@@YAXXZ
// FUNCTION: SHH360 0x832de3f0 static ??__Fg_idsCommandUILeft@@YAXXZ
// FUNCTION: SHH360 0x832de400 static ??__Fg_idsCommandUIRight@@YAXXZ
// FUNCTION: SHH360 0x832de410 static ??__Fg_idsCommandUIUp@@YAXXZ
// FUNCTION: SHH360 0x832de420 static ??__Fg_idsCommandUIDown@@YAXXZ
// FUNCTION: SHH360 0x832de430 static ??__Fg_idsCommandUISelect@@YAXXZ
// FUNCTION: SHH360 0x832de440 static ??__Fg_idsCommandUIDelete@@YAXXZ
// FUNCTION: SHH360 0x832de450 static ??__Fg_idsCommandUIStart@@YAXXZ
// FUNCTION: SHH360 0x832de460 static ??__Fg_idsCommandUIBack@@YAXXZ
// FUNCTION: SHH360 0x832de470 static ??__Fg_idsCommandUITabNext@@YAXXZ
// FUNCTION: SHH360 0x832de480 static ??__Fg_idsCommandUITabPrev@@YAXXZ
// FUNCTION: SHH360 0x832de490 static ??__Fg_idsCommandUIBlack@@YAXXZ
// FUNCTION: SHH360 0x832de4a0 static ??__Fg_idsCommandUIWhite@@YAXXZ
// FUNCTION: SHH360 0x832de4b0 static ??__Fg_idsCommandUIX@@YAXXZ
// FUNCTION: SHH360 0x832de4c0 static ??__Fg_idsCommandUIY@@YAXXZ
// FUNCTION: SHH360 0x832de4d0 static ??__Fg_idsCommandUIStickDown@@YAXXZ
// FUNCTION: SHH360 0x832de4e0 static ??__Fg_idsCommandWeaponPrev@@YAXXZ
// FUNCTION: SHH360 0x832de4f0 static ??__Fg_idsCommandWeaponNext@@YAXXZ
// FUNCTION: SHH360 0x832de500 static ??__Fg_idsCommandWeaponSelect@@YAXXZ
// FUNCTION: SHH360 0x832de510 static ??__Fg_idsCommandWeaponPack@@YAXXZ
// FUNCTION: SHH360 0x832de520 static ??__Fg_idsCommandTurnLeft@@YAXXZ
// FUNCTION: SHH360 0x832de530 static ??__Fg_idsCommandTurnRight@@YAXXZ
// FUNCTION: SHH360 0x832de540 static ??__Fg_idsCommandClimbUp@@YAXXZ
// FUNCTION: SHH360 0x832de550 static ??__Fg_idsCommandClimbDown@@YAXXZ
// FUNCTION: SHH360 0x832de560 static ??__Fg_idsCommandToggleHeld@@YAXXZ
// FUNCTION: SHH360 0x832de570 static ??__Fg_idsCommandChangeWeaponMode@@YAXXZ
// FUNCTION: SHH360 0x832de580 static ??__Fg_idsCommandLeftThumbStickButton@@YAXXZ
// FUNCTION: SHH360 0x832de590 static ??__Fg_idsCommandRightThumbStickButton@@YAXXZ
// FUNCTION: SHH360 0x832de5a0 static ??__Fg_idsCommandSkipCutscene@@YAXXZ
// FUNCTION: SHH360 0x832de5b0 static ??__Fg_idsCommandToggleRun@@YAXXZ
// FUNCTION: SHH360 0x832de5c0 static ??__Fg_idsCommandCrouch@@YAXXZ
