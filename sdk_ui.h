#pragma once

#include "sdk_engine.h"

#ifdef BF3_2013
// hud scale
#define OFF_g_uiSystem 0x02385CE0 // IUISystem::getInstance sub_FF6120
#define OFF_UISystem_renderJob 0x0100BC40 // cdecl (UISystem*, dt): viewport vs backbuffer rect -> onFramebufferResized sub_1005E10, then UIEngine::update
#define OFF_UIMovieInstance_onViewResized 0x01766A80 // thiscall (x, y, w, h): NoScale at >= 1280x720, ShowAll below
#define OFF_UI3dIcon_updatePosition 0x0094FAF0 // thiscall (dt, Vec2*, toMovie): toMovie pixel -> movie conversion only below 720p
#define OFF_UI3dIconComp_getScreenCoordinate 0x00952470 // thiscall (dt, UI3dIcon*, UI3dPosInfo*)
#define OFF_UIHud_draw3dIcons 0x00927A30 // thiscall (dt): nametags, vehicles, markers, laser tags - every UIHud draw follows a getScreenCoordinate
#define OFF_UIKillfeed_draw 0x0092D630 // thiscall (dt): right-aligned at floor(0.95 * w) + x, layout from y = 100
#define OFF_UIMinimap_updateScale 0x009366E0 // thiscall (): m_resolutionScale = min(1, w/1280, h/720)
#define OFF_UIMinimap_render 0x0094AB90 // thiscall (const Mat4*, a3, a4): icons (drawFromAtlas) and labels (drawText sub_940E00) into the minimap texture
#define OFF_UIMinimap_setLayer 0x00936410 // thiscall (render state, const UIMinimapDistanceFieldParams*, const float color[4]) retn 0Ch: a map layer's params and color, used by the base map (sub_9433E0) and vegetation (sub_9436B0) passes; the detail texture pass sub_9432C0 sets its own color
#define OFF_UIHud_drawFromAtlas 0x0077ACB0 // thiscall (Vec2* outSize, UIHudIconDrawParams*, time, pad, rotation)
#define OFF_UIHud_drawText 0x007849B0 // thiscall (GRectF* out, Vec2* pos, text, size, glow, halign, valign, snap): out = local text rect at the base size
#define OFF_UIHud_updateTextLine 0x0077C260 // thiscall (char* line, const Vec2* pos): drawText's cache hit (lines match by hash, text rgb, glow rgb), sets the line's GFxDrawText (+0x58) colour, matrix and glow, then displays it; the text alpha only reaches the glow
#define OFF_UIHud_drawPercentageBar 0x0077B640 // thiscall (Vec2* outSize, const Vec2* center, const Vec2* size, int relation, const Vec4* color, float scale, float percent): health bars, atlas icon 133
#define OFF_UI3dIconComp_updateFlashIcons 0x00955B20 // thiscall (dt): every Flash icon clip of the component gets a GFxDisplayInfo (distance scale, alpha) through GFxValue::SetDisplayInfo
#define OFF_UIHud3dIcons_drawPlayerIcon 0x00925140 // thiscall (player, dt, soldier, vehicle, bool fade, float health, int seat, int status): builds a player's or vehicle's UI3dIcon (relation, health, man down), projects it with getScreenCoordinate and draws it
#define OFF_UIScaleformRenderer_ctor 0x01770370 // thiscall (a2, a3, bool smallGlyphCache): glyph cache 1024 if set, else 2048; only caller UIEngine create sub_1770A80, whose init sub_1768640 hands it to GFxFontCacheManager::SetTextureConfig
#define OFF_UIScreenManager_setScreenVisible 0x0101B940 // thiscall (UIScreenData*, bool visible): "<screen>.instance1" visible through Get/SetDisplayInfo, other fields kept
#define OFF_UIWeaponComp_onMessage 0x0091CDA0 // thiscall (const Message*), this = comp + 72: UIDamageGivenToEnemyMessage (damage float +0x28) sets the hit indicator level key 0xA5FCCBD4
#define OFF_SoldierBulletHit_onMessage 0x0109AAB0 // thiscall (const Message*): client soldier component; BulletToSoldierComponentsHitMessage (type 0x47F6C6F0, ctor sub_1FD7220) from the bullet's own collision, BulletHitInfo at +0x30: BoneType +0x58 (1 head), ShooterPlayerId +0x5C
#define OFF_UICapturePoint_progressEpsilon 0x00948263 // disp32 of comisd xmm1, [qword_207FB70] (0.05) in sub_947C00 (vtable 0x20C3F48 slot 16 sub_94A420): |progress - last frame's| (0..100) above it pushes dirty bit 10, the last frame's +0x2C8 is stored either way
#define OFF_UIMessageComp_onMessage 0x00933C50 // thiscall (const Message*), this = comp + 72: HUD texts, UINetworkKilledOtherPlayerMessage is the local player's kill (headshot bool +0x4C, sub_931240)
#define OFF_UIScreenManager_initializeScreen 0x0102AAD0 // thiscall (const char* screen): the screen's WidgetNodes -> "<screen>.instance1.initializeScreen", which only sets up clips its movie already has
#define OFF_GFxMovieRoot_advance 0x01429DF0 // thiscall (dt, catchUp) -> float, vtable 0x2201DA8 slot 37; ActionScript runs here, Invoke is safe after it
#define OFF_GFxMovieRoot_display 0x014202F0 // thiscall (), vtable 0x2201DA8 slot 38; renderJob sub_176CF60 advances every movie, then displays them
#define OFF_GFxValue_getDisplayInfo 0x012F0000 // ObjectInterface thiscall (data, GFxDisplayInfo*)
#define OFF_GFxValue_setDisplayInfo 0x012F0240 // ObjectInterface thiscall (data, const GFxDisplayInfo*): only m_varsSet fields
#define OFF_GFxCharacterHandle_resolve 0x012FF2F0 // thiscall (GFxMovieRoot*) retn 4 -> GFxASCharacter*: the handle's cached character or a path lookup
#define OFF_GFxCharacter_getHandle 0x0130DCF0 // thiscall () -> GFxCharacterHandle*: the cached handle +148, made on first use
#define OFF_GFxValue_getCxform 0x012ED1A0 // ObjectInterface thiscall (data, GFxCxform* out): the clip's own color transform
#define OFF_GFxValue_setCxform 0x012ED1F0 // ObjectInterface thiscall (data, const GFxCxform*), then SetAcceptAnimMoves(false)
#define OFF_GFxValue_objectRelease 0x012F5310 // ObjectInterface thiscall (GFxValue*, data)
#define OFF_GFxValue_invoke 0x012F6440 // ObjectInterface thiscall (data, GFxValue* result, name, const GFxValue* args, nargs, bool isDisplayObject)
#define OFF_GFxValue_getMember 0x012F80F0 // ObjectInterface thiscall (data, name, GFxValue* out, bool isDisplayObject)
#define OFF_GFxValue_visitMembers 0x012F2400 // ObjectInterface thiscall (data, ObjVisitor*, bool isDisplayObject) retn 0Ch: visitor slot 1 Visit(const char* name, const GFxValue*)
#define OFF_GFxValue_setMember 0x012EFAE0 // ObjectInterface thiscall (data, name, const GFxValue* value, bool isDisplayObject)

// options menu rows
#define OFF_UIComponentManager_registerComponentDataKeys 0x01020B60 // thiscall (UIComponentData*, IUIComponent*): key = djb2xor(upper("UI_<short>_<source>"))
#define OFF_UISettingsComp_getDataValue 0x00864FB0 // thiscall (key, UIDataValue*) -> bool, vtable 0x20B8F84 slot 9
#define OFF_UISettingsComp_setDataValue 0x0085D740 // thiscall (key, UIDataValue*) -> bool, slot 10; rows land here via SetOptionKey
#define OFF_UIDataValue_setMember 0x0100D140 // thiscall (name, const UIDataValue*): deep copy into this value's arena
#define OFF_UIDataValue_destroy 0x01005970 // thiscall ()
#define OFF_UIDataValue_makeContainer 0x01009A70 // thiscall (count)
#define OFF_UIDataValue_setType 0x01003CE0 // thiscall (type) retn 4: clears the value, sets hasChanged (+0x14 bit 0) when the type differs; 2 is bool (byte +0x8)
#define OFF_UISystem_refreshData_SLOT 24 // vtable +0x60 (key, bool keepOriginalType): false drops the cached value (refetched from its component) and marks it changed, then notifies the key's listeners
#define OFF_UIDataValue_setEnumItem 0x00906650 // cdecl (container, index, label, index value): {Index, Label} item
#define OFF_g_uiDataArena 0x022E8BE0 // arena object scalar UIDataValues are built with
#define OFF_g_profileOptions 0x02384D74 // ProfileOptions*, the profile options (PROF_SAVE_profile / PROF_SAVE_body)
#define OFF_SettingsGroup_setFloat 0x00FBB4D0 // thiscall (name, float): inserts unknown names (name copied)
#define OFF_SettingsGroup_getFloat 0x00FB8B40 // thiscall (name, float fallback) -> float in st0
#define OFF_SettingsGroup_findOption 0x00FB8C20 // thiscall (name) retn 4 -> its ProfileOptionData (profile/*), null if none; UISettingsComp sliders read the range from it
#define OFF_ProfileOptions_groupChanged 0x00FAFE50 // thiscall (group): what UISettingsComp::setDataValue calls to save a group
#define OFF_ProfileOptions_loadProfile 0x00FBB950 // thiscall (data, size, text, textSize): merges the saved profile into the live groups (+0x10), only caller is the load-done message in onMessage sub_FBF370
#define OFF_ProfileOptions_resetProfile 0x00FBD7A0 // thiscall (): clears all 4 banks of 9 groups, refills them from the settings asset; ctor sub_FBEC40 and profile resets
#define OFF_SettingsGroup_assign 0x00FBD680 // thiscall (const SettingsGroup* source): clear + copy; banks +0x10 live, +0x250 last loaded/saved, +0x490 defaults, +0x6D0 pending save
#define OFF_vt_GFxSprite 0x021F9878 // GFxASCharacter blend mode byte at +0xA8 (its GetBlendMode, slot 5; +0xA4 in the 2010 build)
#define OFF_vt_GFxGenericCharacter 0x021F6CC0 // a shape's character, made by GFxCharacterDef::CreateCharacterInstance sub_1308F40 (0x80 bytes, def at +0x7C)
#define OFF_vt_GFxConstShapeCharacterDef 0x021FE948 // what GFx_DefineShapeLoader sub_13EBD90 makes of a SWF shape: styles at +0x3C fill (40 bytes each, Type +0, solid color +4), +0x40 line (20 bytes, color +8), counts +0x44, +0x48
#define OFF_vt_UIStackArena 0x020C26AC // bump allocator, cursor at +0x208, no bounds check, free is a no-op
#else
// hud scale
#define OFF_g_uiSystem 0x023797F0 // IUISystem::getInstance sub_D16870
#define OFF_UISystem_renderJob 0x00D2C790 // cdecl (UISystem*, dt): viewport vs backbuffer rect -> onFramebufferResized sub_D26960, then UIEngine::update
#define OFF_UIMovieInstance_onViewResized 0x0180ECA0 // thiscall (x, y, w, h): NoScale at >= 1280x720, ShowAll below
#define OFF_UI3dIcon_updatePosition 0x00A2DAB0 // thiscall (dt, Vec2*, toMovie): toMovie pixel -> movie conversion only below 720p
#define OFF_UI3dIconComp_getScreenCoordinate 0x00A30430 // thiscall (dt, UI3dIcon*, UI3dPosInfo*)
#define OFF_UIHud_draw3dIcons 0x00A05A10 // thiscall (dt): nametags, vehicles, markers, laser tags - every UIHud draw follows a getScreenCoordinate
#define OFF_UIKillfeed_draw 0x00A0B5F0 // thiscall (dt): right-aligned at floor(0.95 * w) + x, layout from y = 100
#define OFF_UIMinimap_updateScale 0x00A146A0 // thiscall (): m_resolutionScale = min(1, w/1280, h/720)
#define OFF_UIMinimap_render 0x00A28B50 // thiscall (const Mat4*, a3, a4): icons (drawFromAtlas) and labels (drawText sub_A1EDC0) into the minimap texture
#define OFF_UIMinimap_setLayer 0x00A143D0 // thiscall (render state, const UIMinimapDistanceFieldParams*, const float color[4]) retn 0Ch: a map layer's params and color, used by the base map (sub_A213A0) and vegetation (sub_A21670) passes; the detail texture pass sub_A21280 sets its own color
#define OFF_UIHud_drawFromAtlas 0x0085A5A0 // thiscall (Vec2* outSize, UIHudIconDrawParams*, time, pad, rotation)
#define OFF_UIHud_drawText 0x00864240 // thiscall (GRectF* out, Vec2* pos, text, size, glow, halign, valign, snap): out = local text rect at the base size
#define OFF_UIHud_updateTextLine 0x0085BB50 // thiscall (char* line, const Vec2* pos): drawText's cache hit (lines match by hash, text rgb, glow rgb), sets the line's GFxDrawText (+0x58) colour, matrix and glow, then displays it; the text alpha only reaches the glow
#define OFF_UIHud_drawPercentageBar 0x0085AF30 // thiscall (Vec2* outSize, const Vec2* center, const Vec2* size, int relation, const Vec4* color, float scale, float percent): health bars, atlas icon 133
#define OFF_UI3dIconComp_updateFlashIcons 0x00A33AE0 // thiscall (dt): every Flash icon clip of the component gets a GFxDisplayInfo (distance scale, alpha) through GFxValue::SetDisplayInfo
#define OFF_UIHud3dIcons_drawPlayerIcon 0x00A03120 // thiscall (player, dt, soldier, vehicle, bool fade, float health, int seat, int status): builds a player's or vehicle's UI3dIcon (relation, health, man down), projects it with getScreenCoordinate and draws it
#define OFF_UIScaleformRenderer_ctor 0x01818590 // thiscall (a2, a3, bool smallGlyphCache): glyph cache 1024 if set, else 2048; only caller UIEngine create sub_1818CA0, whose init sub_1810860 hands it to GFxFontCacheManager::SetTextureConfig
#define OFF_UIScreenManager_setScreenVisible 0x00D3C600 // thiscall (UIScreenData*, bool visible): "<screen>.instance1" visible through Get/SetDisplayInfo, other fields kept
#define OFF_UIWeaponComp_onMessage 0x009FAD80 // thiscall (const Message*), this = comp + 72: UIDamageGivenToEnemyMessage (damage float +0x28) sets the hit indicator level key 0xA5FCCBD4
#define OFF_SoldierBulletHit_onMessage 0x00DC0240 // thiscall (const Message*): client soldier component; BulletToSoldierComponentsHitMessage (type 0x47F6C6F0, ctor sub_1F65900) from the bullet's own collision, BulletHitInfo at +0x30: BoneType +0x58 (1 head), ShooterPlayerId +0x5C
#define OFF_UICapturePoint_progressEpsilon 0x00A26223 // disp32 of comisd xmm1, [qword_207FBD0] (0.05) in sub_A25BC0 (vtable 0x212B5D8 slot 16 sub_A283E0): |progress - last frame's| (0..100) above it pushes dirty bit 10, the last frame's +0x2C8 is stored either way
#define OFF_UIMessageComp_onMessage 0x00A11C10 // thiscall (const Message*), this = comp + 72: HUD texts, UINetworkKilledOtherPlayerMessage is the local player's kill (headshot bool +0x4C, sub_A0F200)
#define OFF_UIScreenManager_initializeScreen 0x00D4B790 // thiscall (const char* screen): the screen's WidgetNodes -> "<screen>.instance1.initializeScreen", which only sets up clips its movie already has
#define OFF_GFxMovieRoot_advance 0x014D2170 // thiscall (dt, catchUp) -> float, vtable 0x2208770 slot 37; ActionScript runs here, Invoke is safe after it
#define OFF_GFxMovieRoot_display 0x014C8670 // thiscall (), vtable 0x2208770 slot 38; renderJob sub_1815180 advances every movie, then displays them
#define OFF_GFxValue_getDisplayInfo 0x01398380 // ObjectInterface thiscall (data, GFxDisplayInfo*)
#define OFF_GFxValue_setDisplayInfo 0x013985C0 // ObjectInterface thiscall (data, const GFxDisplayInfo*): only m_varsSet fields
#define OFF_GFxCharacterHandle_resolve 0x013A7670 // thiscall (GFxMovieRoot*) retn 4 -> GFxASCharacter*: the handle's cached character or a path lookup
#define OFF_GFxCharacter_getHandle 0x013B6070 // thiscall () -> GFxCharacterHandle*: the cached handle +148, made on first use
#define OFF_GFxValue_getCxform 0x01395520 // ObjectInterface thiscall (data, GFxCxform* out): the clip's own color transform
#define OFF_GFxValue_setCxform 0x01395570 // ObjectInterface thiscall (data, const GFxCxform*), then SetAcceptAnimMoves(false)
#define OFF_GFxValue_objectRelease 0x0139D690 // ObjectInterface thiscall (GFxValue*, data)
#define OFF_GFxValue_invoke 0x0139E7C0 // ObjectInterface thiscall (data, GFxValue* result, name, const GFxValue* args, nargs, bool isDisplayObject)
#define OFF_GFxValue_getMember 0x013A0470 // ObjectInterface thiscall (data, name, GFxValue* out, bool isDisplayObject)
#define OFF_GFxValue_visitMembers 0x0139A780 // ObjectInterface thiscall (data, ObjVisitor*, bool isDisplayObject) retn 0Ch: visitor slot 1 Visit(const char* name, const GFxValue*)
#define OFF_GFxValue_setMember 0x01397E60 // ObjectInterface thiscall (data, name, const GFxValue* value, bool isDisplayObject)

// options menu rows
#define OFF_UIComponentManager_registerComponentDataKeys 0x00D41820 // thiscall (UIComponentData*, IUIComponent*): key = djb2xor(upper("UI_<short>_<source>"))
#define OFF_UISettingsComp_getDataValue 0x00946420 // thiscall (key, UIDataValue*) -> bool, vtable 0x2120B14 slot 9
#define OFF_UISettingsComp_setDataValue 0x0093EBB0 // thiscall (key, UIDataValue*) -> bool, slot 10; rows land here via SetOptionKey
#define OFF_UIDataValue_setMember 0x00D2DC90 // thiscall (name, const UIDataValue*): deep copy into this value's arena
#define OFF_UIDataValue_destroy 0x00D264C0 // thiscall ()
#define OFF_UIDataValue_makeContainer 0x00D2A5C0 // thiscall (count)
#define OFF_UIDataValue_setType 0x00D24830 // thiscall (type) retn 4: clears the value, sets hasChanged (+0x14 bit 0) when the type differs; 2 is bool (byte +0x8)
#define OFF_UISystem_refreshData_SLOT 24 // vtable +0x60 (key, bool keepOriginalType): false drops the cached value (refetched from its component) and marks it changed, then notifies the key's listeners
#define OFF_UIDataValue_setEnumItem 0x009E47D0 // cdecl (container, index, label, index value): {Index, Label} item
#define OFF_g_uiDataArena 0x022E8C60 // arena object scalar UIDataValues are built with
#define OFF_g_profileOptions 0x02378884 // ProfileOptions*, the profile options (PROF_SAVE_profile / PROF_SAVE_body)
#define OFF_SettingsGroup_setFloat 0x00CD9610 // thiscall (name, float): inserts unknown names (name copied)
#define OFF_SettingsGroup_getFloat 0x00CD6C60 // thiscall (name, float fallback) -> float in st0
#define OFF_SettingsGroup_findOption 0x00CD6D40 // thiscall (name) retn 4 -> its ProfileOptionData (profile/*), null if none; UISettingsComp sliders read the range from it
#define OFF_ProfileOptions_groupChanged 0x00CCDC50 // thiscall (group): what UISettingsComp::setDataValue calls to save a group
#define OFF_ProfileOptions_loadProfile 0x00CD9A90 // thiscall (data, size, text, textSize): merges the saved profile into the live groups (+0x10), only caller is the load-done message in onMessage sub_CDD4B0
#define OFF_ProfileOptions_resetProfile 0x00CDB8E0 // thiscall (): clears all 4 banks of 9 groups, refills them from the settings asset; ctor sub_CDCD80 and profile resets
#define OFF_SettingsGroup_assign 0x00CDB7C0 // thiscall (const SettingsGroup* source): clear + copy; banks +0x10 live, +0x250 last loaded/saved, +0x490 defaults, +0x6D0 pending save
#define OFF_vt_GFxSprite 0x02200238 // GFxASCharacter blend mode byte at +0xA8 (its GetBlendMode, slot 5; +0xA4 in the 2010 build)
#define OFF_vt_GFxGenericCharacter 0x021FD680 // a shape's character, made by GFxCharacterDef::CreateCharacterInstance sub_13B12C0 (0x80 bytes, def at +0x7C)
#define OFF_vt_GFxConstShapeCharacterDef 0x02205308 // what GFx_DefineShapeLoader sub_1494110 makes of a SWF shape: styles at +0x3C fill (40 bytes each, Type +0, solid color +4), +0x40 line (20 bytes, color +8), counts +0x44, +0x48
#define OFF_vt_UIStackArena 0x02129DA4 // bump allocator, cursor at +0x208, no bounds check, free is a no-op
#endif

namespace fb
{
	// GFx 3.x GViewport, copied whole by GFxMovieRoot::SetViewport sub_14CE4E0
	struct GViewport
	{
		int m_bufferWidth; //0x0000
		int m_bufferHeight; //0x0004
		int m_left; //0x0008
		int m_top; //0x000C
		int m_width; //0x0010
		int m_height; //0x0014
		int m_scissorLeft; //0x0018
		int m_scissorTop; //0x001C
		int m_scissorWidth; //0x0020
		int m_scissorHeight; //0x0024
		float m_scale; //0x0028 NoScale visible frame = viewport * m_scale * m_aspectRatio (UpdateViewport sub_14C3450)
		float m_aspectRatio; //0x002C
		unsigned int m_flags; //0x0030
	};//Size=0x0034

	struct GRectF
	{
		float m_left; //0x0000
		float m_top; //0x0004
		float m_right; //0x0008
		float m_bottom; //0x000C
	};//Size=0x0010

	enum GFxScaleMode { GFxScaleMode_NoScale = 0, GFxScaleMode_ShowAll = 1 };
	enum GFxAlign { GFxAlign_Center = 0 };

	// m_type & 0x40 release with ObjectInterface::ObjectRelease
	struct GFxValue
	{
		void* m_objectInterface; //0x0000
		unsigned int m_type; //0x0004 3 number, 8 display object, 0x40 managed
		union
		{
			void* m_data;
			double m_number;
		}; //0x0008
	};//Size=0x0010

	// ObjectInterface::GetDisplayInfo sub_1398380 / SetDisplayInfo sub_13985C0
	struct alignas(16) GFxDisplayInfo
	{
		double m_x; //0x0000
		double m_y; //0x0008
		double m_rotation; //0x0010
		double m_xScale; //0x0018 percent
		double m_yScale; //0x0020
		double m_alpha; //0x0028
		bool m_visible; //0x0030
		char _0x0031[7];
		double m_z; //0x0038
		double m_xRotation; //0x0040
		double m_yRotation; //0x0048
		double m_zScale; //0x0050
		double m_fov; //0x0058
		float m_viewMatrix3D[16]; //0x0060
		float m_perspectiveMatrix3D[16]; //0x00A0
		unsigned short m_varsSet; //0x00E0 BITFLAG 1 x, 2 y, 8 xscale, 0x10 yscale
	};

	// GRenderer::Cxform
	struct GFxCxform
	{
		float m_rows[4][2]; //0x0000 rgba rows of { multiply, add }
	};//Size=0x0020

	struct GFxStringNode
	{
		const char* m_data; //0x0000
	};

	struct GFxCharacterHandle
	{
		char _0x0000[0x8];
		GFxStringNode* m_name; //0x0008
	};

	// GFx 3.x display list node
	class GFxCharacter
	{
	public:
		void* m_vtable; //0x0000
		char _0x0004[0x10];
		int m_depth; //0x0014
		char _0x0018[0xC];
		GFxCxform m_cxform; //0x0024
		float m_matrix[6]; //0x0044 rows { a, b, tx }, { c, d, ty }, twips
		char _0x005C[0x1C];
		unsigned short m_clipDepth; //0x0078 a timeline mask's: it masks the children after it up to that depth (the hit test mask list sub_1426EF0)
		unsigned char m_flags; //0x007A 0x80 scripted
		char _0x007B[0x1];

		VFUNC(float*, getBounds, 13, (float* out, const float* matrix), (this, out, matrix)); // rect through matrix, twips
	};//Size=0x007C

	// GASObjectInterface
	class GFxObjectInterface
	{
	public:
		void* m_vtable; //0x0000

		VFUNC(int, getObjectType, 2, (), (this)); // 2 sprite
	};

	class GFxASCharacter : public GFxCharacter
	{
	public:
		GFxObjectInterface m_object; //0x007C
		char _0x0080[0x14];
		GFxCharacterHandle* m_handle; //0x0094 made on first use (getHandle)
		char _0x0098[0x8];
		unsigned int m_asFlags; //0x00A0 GetAcceptAnimMoves sub_13BF0C0
		char _0x00A4[0x4];
		unsigned char m_blendMode; //0x00A8 GRenderer::BlendType, GetBlendMode slot 5
		char _0x00A9[0x3];

		GFxCharacterHandle* getHandle()
		{
			return reinterpret_cast<GFxCharacterHandle*(__thiscall*)(GFxASCharacter*)>(OFF_GFxCharacter_getHandle)(this);
		}
	};//Size=0x00AC

	// GetInstanceAtDepth sub_1416010
	class GFxSprite : public GFxASCharacter
	{
	public:
		char _0x00AC[0x18];
		GFxCharacter** m_children; //0x00C4 the display list
		unsigned int m_childCount; //0x00C8
		char _0x00CC[0x100];
		GFxCharacter* m_mask; //0x01CC setMask's
	};

	struct GFxFillStyle
	{
		unsigned char m_type; //0x0000 0 solid
		char _0x0001[0x3];
		unsigned int m_color; //0x0004 GColor 0xAARRGGBB
		char _0x0008[0x20];
	};//Size=0x0028

	struct GFxLineStyle
	{
		char _0x0000[0x8];
		unsigned int m_color; //0x0008
		char _0x000C[0x8];
	};//Size=0x0014

	// OFF_vt_GFxConstShapeCharacterDef
	class GFxConstShapeCharacterDef
	{
	public:
		void* m_vtable; //0x0000
		char _0x0004[0x38];
		GFxFillStyle* m_fillStyles; //0x003C
		GFxLineStyle* m_lineStyles; //0x0040
		unsigned int m_fillStyleCount; //0x0044
		unsigned int m_lineStyleCount; //0x0048
	};

	// OFF_vt_GFxGenericCharacter, a shape's character
	class GFxGenericCharacter : public GFxCharacter
	{
	public:
		GFxConstShapeCharacterDef* m_def; //0x007C
	};

	// vtable 0x2208770 GFxMovieRoot view slots - 5
	class GFxMovieView
	{
	public:
		VFUNC(void, createObject, 13, (GFxValue* out, const char* className, const GFxValue* args, unsigned int count), (this, out, className, args, count)); // sub_13A0080, null class: Object
		VFUNC(void, createArray, 14, (GFxValue* out), (this, out)); // sub_139E630
		VFUNC(bool, getVariable, 17, (GFxValue* out, const char* path), (this, out, path));
		VFUNC(void, setViewport, 25, (const GViewport* vp), (this, vp));
		VFUNC(void, setViewScaleMode, 27, (GFxScaleMode mode), (this, mode));
		VFUNC(void, setViewAlignment, 29, (GFxAlign align), (this, align));
		VFUNC(GRectF*, getVisibleFrameRect, 31, (GRectF* out), (this, out)); // stage units
		VFUNC(void, setSafeRect, 35, (const GRectF* rect), (this, rect));
	};

	// ctor sub_180EB20, onViewResized sub_180ECA0
	class UIMovieInstance
	{
	public:
		char _0x0000[0xC];
		GFxMovieView* m_movieView; //0x000C
		float m_safeAreaFractionWidth; //0x0010 ScreenSafeAreaWidth setting
		float m_safeAreaFractionHeight; //0x0014
	};

	// setWidgetFocus sub_D37100
	// this is where widget live
	class UIScreenData
	{
	public:
		char _0x0000[0x8];
		unsigned int m_guid[4]; //0x0008 showScreen sub_D3EEA0 finds screens by it
		char _0x0018[0x10];
		WidgetNode** m_widgetsBegin; //0x0028
		WidgetNode** m_widgetsEnd; //0x002C
		char _0x0030[0x24];
		bool m_renderToTexture; //0x0054 drawn into the cockpit HUD mesh's texture (HudData UseRenderTarget), set by pushScreen sub_D45390
		char _0x0055[0x17];
		char m_instanceName[64]; //0x006C
	};

	// screen list scanned by showScreen's caller sub_D3EEA0
	class UIScreenManager
	{
	public:
		char _0x0000[0xC];
		UIScreenData** m_screensBegin; //0x000C
		UIScreenData** m_screensEnd; //0x0010
		char _0x0014[0x1C];
		UIMovieInstance* m_rootMovie; //0x0030
	};

	// IUISystem::getInstance sub_D16870, renderJob sub_D2C790
	class UISystem
	{
	public:
		char _0x0000[0x28];
		UIScreenManager* m_screenManager; //0x0028 UISystem vtable 0x2178198 forwards to it
		char _0x002C[0xC];
		unsigned int m_backbufferX; //0x0038
		unsigned int m_backbufferY; //0x003C
		unsigned int m_backbufferWidth; //0x0040
		unsigned int m_backbufferHeight; //0x0044 postInit sub_D2B1D0 zeroes it to force onFramebufferResized

		VFUNC(void, dataKeyChanged, 24, (int key, bool immediate), (this, key, immediate)); // sub_D16800, re-reads the key's bound rows

		static UISystem* GetInstance()
		{
			return *(UISystem**)OFF_g_uiSystem;
		}
	};

	// name -> value map, one per options page; sub_CD4050 lookup under the lock at +0
	class SettingsGroup
	{
	public:
		char _0x0000[0x40];
	};//Size=0x0040

	class ProfileOptions
	{
	public:
		char _0x0000[0x10];
		SettingsGroup m_groups[9]; //0x0010 0 audio, 1 render, 2 input, 4 gameplay

		static ProfileOptions* GetInstance()
		{
			return *(ProfileOptions**)OFF_g_profileOptions;
		}
	};

	// drawText sub_864240 packs both colors to bytes per call, alpha into the top byte
	class UIHud
	{
	public:
		char _0x0000[0x10];
		float m_textColor[4]; //0x0010 rgba
		float m_glowColor[4]; //0x0020 rgba
	};

	// UIHudIcon enum values (reflection 0x23D6BC4)
	enum UIHudIcon
	{
		UIHudIcon_Revive = 119,
		UIHudIcon_PercentageBarBackground = 133,
		UIHudIcon_PlayerDead = 150, // man down
		UIHudIcon_Player = 151
	};

	// what drawIconInfo sub_A029D0 switches on
	enum UI3dIconRelation
	{
		UI3dIconRelation_Enemy = 1,
		UI3dIconRelation_Friendly = 2,
		UI3dIconRelation_Squad = 4
	};

	// vtable 0x21137EC, filled by the player icon builder sub_A03120
	class UI3dIcon
	{
	public:
		char _0x0000[0x2AC];
		UI3dIconRelation m_relation; //0x02AC
	};

	// GFx 3 GFxDrawText, impl vtable 0x21FD7A8
	class GFxDrawText
	{
	public:
		// float[4][2]: rgba rows of { multiply, add }, the whole line and its glow filter
		VFUNC(void, setCxform, 22, (const float* cxform), (this, cxform));
		VFUNC(const float*, getCxform, 23, (), (this));
	};

	//updateTextLine sub_85BB50
	struct UIHudTextLine
	{
		char _0x0000[0x58];
		GFxDrawText* m_drawText; //0x0058
	};

	// UIHud::drawFromAtlas sub_85A5A0 params
	struct UIHudIconDrawParams
	{
		Vec2 m_pos; //0x0000
		Vec2 m_size; //0x0008 0 = atlas size
		Vec2 m_flip; //0x0010
		int m_icon; //0x0018
		int m_state; //0x001C
		float m_scale; //0x0020
		unsigned int m_color; //0x0024 vertex color, alpha in the top byte
	};//Size=0x0028

	// UIDataValue: 1 container, 3 double, 4 int, 6 C string (not owned); flags low bits 1 container, 3 scalar
	struct UIDataValue
	{
		void* m_arena; //0x0000
		char _0x0004[4];
		union
		{
			double m_number;
			int m_int;
			const char* m_string;
		}; //0x0008
		int m_type; //0x0010
		unsigned char m_flags; //0x0014
		char _0x0015[3];
	};//Size=0x0018

	// getDataValue's temporary arena sub_9E4950
	// cursor only used
	struct UIStackArena
	{
		void* m_vtable; //0x0000
		int m_refCount; //0x0004
		char m_buffer[0x200]; //0x0008
		char* m_cursor; //0x0208
	};//Size=0x020C

	// UI3dIconComp::getScreenCoordinate sub_A30430 output
	struct UI3dPosInfo
	{
		Vec2 m_pos; //0x0000
		float m_scale; //0x0008 distance scale ONLY!
		float m_alpha; //0x000C
	};//Size=0x0010

	// sub_A146A0 writes min(1, w/1280, h/720) every minimap render, sub_A29020 resets it to 1
	class UIMinimap
	{
	public:
		char _0x0000[0x380];
		float m_resolutionScale; //0x0380 icon and label scale
		char _0x0384[0x38];
		float m_textureOpacity; //0x03BC MinimapTextureOpacity, read every update (sub_A22680)
	};

	// message expire is -1 always
	struct MessageInfo
	{
		char* m_RowTypeName; //0x0000
		uint32_t m_MessageQueueSize; //0x0004 rows kept on screen
		float m_NormalMessageTime; //0x0008
		float m_ShortMessageTime; //0x000C
	};//Size=0x0010

	// UIMessageComp reads it through getMessageInfoForType sub_A0BB10: +0x20 for type 0 (chat), +0x20 + type * 0x10 up to 15
	class UIMessageCompData : public DataContainer
	{
	public:
		char _0x0008[0x14];
		float m_ScoreAggregateTime; //0x001C
		MessageInfo m_ChatMessageInfo; //0x0020
	};
}
