import urllib.request
import json
import ssl

# Bypass SSL verification
ctx = ssl.create_default_context()
ctx.check_hostname = False
ctx.verify_mode = ssl.CERT_NONE

def get_json(url):
    try:
        req = urllib.request.Request(url, headers={'User-Agent': 'Mozilla/5.0'})
        with urllib.request.urlopen(req, context=ctx) as response:
            return json.loads(response.read().decode())
    except Exception as e:
        print(f"Error fetching {url}: {e}")
        return None

print("Fetching offsets...")
offsets_data = get_json('https://raw.githubusercontent.com/a2x/cs2-dumper/main/output/offsets.json')
client_data = get_json('https://raw.githubusercontent.com/a2x/cs2-dumper/main/output/client_dll.json')

if not offsets_data or not client_data:
    print("Failed to fetch data")
    exit(1)

print("\n// Client Offsets")
try:
    client = offsets_data['client.dll']
    print(f"constexpr uintptr_t dwEntityList = {client.get('dwEntityList', 0):#x};")
    print(f"constexpr uintptr_t dwLocalPlayerPawn = {client.get('dwLocalPlayerPawn', 0):#x};")
    print(f"constexpr uintptr_t dwLocalPlayerController = {client.get('dwLocalPlayerController', 0):#x};")
    print(f"constexpr uintptr_t dwViewMatrix = {client.get('dwViewMatrix', 0):#x};")
    print(f"constexpr uintptr_t dwViewAngles = {client.get('dwViewAngles', 0):#x};")
except KeyError:
    print("// Error: client.dll not found in offsets.json")

def find_field(cls_name, field_name):
    try:
        # Structure: client.dll -> classes -> ClassName -> fields -> FieldName
        cls = client_data['client.dll']['classes'].get(cls_name)
        if not cls:
            return None
        return cls['fields'].get(field_name)
    except:
        return None

def print_offset(ns, cls, field, name_override=None):
    val = find_field(cls, field)
    name = name_override if name_override else field
    if val is not None:
        print(f"constexpr uintptr_t {name} = {val:#x}; // {cls}::{field}")
    else:
        print(f"// constexpr uintptr_t {name} = ???; // {cls}::{field} NOT FOUND")

print("\n// C_BaseEntity")
print_offset("C_BaseEntity", "C_BaseEntity", "m_iHealth")
print_offset("C_BaseEntity", "C_BaseEntity", "m_iTeamNum")
print_offset("C_BaseEntity", "C_BaseEntity", "m_pGameSceneNode")
print_offset("C_BaseEntity", "C_BaseEntity", "m_lifeState")
print_offset("C_BaseEntity", "C_BaseEntity", "m_hOwnerEntity")

print("\n// C_CSPlayerPawn")
print_offset("C_CSPlayerPawn", "C_BaseModelEntity", "m_vecViewOffset")
print_offset("C_CSPlayerPawn", "C_CSPlayerPawn", "m_ArmorValue")
print_offset("C_CSPlayerPawn", "C_CSPlayerPawn", "m_bIsScoped")
print_offset("C_CSPlayerPawn", "C_CSPlayerPawn", "m_iShotsFired")
print_offset("C_CSPlayerPawn", "C_CSPlayerPawn", "m_aimPunchAngle")
print_offset("C_CSPlayerPawn", "C_CSPlayerPawnBase", "m_flFlashDuration")
print_offset("C_CSPlayerPawn", "C_CSPlayerPawnBase", "m_flFlashBangTime")
print_offset("C_CSPlayerPawn", "C_CSPlayerPawnBase", "m_flFlashMaxAlpha")
print_offset("C_CSPlayerPawn", "C_CSPlayerPawnBase", "m_flFlashScreenshotAlpha")
print_offset("C_CSPlayerPawn", "C_CSPlayerPawnBase", "m_flFlashOverlayAlpha")
print_offset("C_CSPlayerPawn", "C_CSPlayerPawn", "m_entitySpottedState")
print_offset("C_CSPlayerPawn", "C_CSPlayerPawnBase", "m_iIDEntIndex") # Usually C_CSPlayerPawnBase?
print_offset("C_CSPlayerPawn", "C_CSPlayerPawn", "m_pClippingWeapon")

print("\n// CGameSceneNode")
print_offset("CGameSceneNode", "CGameSceneNode", "m_vecAbsOrigin")

print("\n// CSkeletonInstance")
print_offset("CSkeletonInstance", "CSkeletonInstance", "m_modelState")

print("\n// CModelState")
print_offset("CModelState", "CModelState", "m_hModel")
# m_boneArray is often not in the dump, or named differently. It's usually 0x80.

print("\n// CCSPlayerController")
print_offset("CCSPlayerController", "CCSPlayerController", "m_hPlayerPawn")
print_offset("CCSPlayerController", "CCSPlayerController", "m_sSanitizedPlayerName")
print_offset("CCSPlayerController", "CCSPlayerController", "m_bPawnIsAlive")

print("\n// EntitySpottedState_t")
print_offset("EntitySpottedState_t", "EntitySpottedState_t", "m_bSpotted")
print_offset("EntitySpottedState_t", "EntitySpottedState_t", "m_bSpottedByMask")

print("\n// Weapon")
print_offset("C_BasePlayerPawn", "C_BasePlayerPawn", "m_pWeaponServices")
print_offset("CPlayer_WeaponServices", "CPlayer_WeaponServices", "m_hActiveWeapon")
print_offset("CPlayer_WeaponServices", "CPlayer_WeaponServices", "m_hMyWeapons")
print_offset("C_EconItemView", "C_EconItemView", "m_iItemDefinitionIndex")
print_offset("C_EconItemView", "C_EconItemView", "m_iEntityQuality")
print_offset("C_EconItemView", "C_EconItemView", "m_iItemIDHigh")
print_offset("C_EconItemView", "C_EconItemView", "m_iItemIDLow")
print_offset("C_EconItemView", "C_EconItemView", "m_iAccountID")
print_offset("C_EconItemView", "C_EconItemView", "m_szCustomName")
print_offset("C_EconEntity", "C_EconEntity", "m_AttributeManager")
print_offset("C_EconEntity", "C_EconEntity", "m_nFallbackPaintKit")
print_offset("C_EconEntity", "C_EconEntity", "m_nFallbackSeed")
print_offset("C_EconEntity", "C_EconEntity", "m_flFallbackWear")
print_offset("C_EconEntity", "C_EconEntity", "m_nFallbackStatTrak")
print_offset("C_AttributeContainer", "C_AttributeContainer", "m_Item")

print("\n// C_PlantedC4")
print_offset("C_PlantedC4", "C_PlantedC4", "m_bBombTicking")
print_offset("C_PlantedC4", "C_PlantedC4", "m_flC4Blow")
print_offset("C_PlantedC4", "C_PlantedC4", "m_nBombSite")
print_offset("C_PlantedC4", "C_PlantedC4", "m_bBeingDefused")
print_offset("C_PlantedC4", "C_PlantedC4", "m_flDefuseCountDown")
print_offset("C_PlantedC4", "C_PlantedC4", "m_hBombDefuser")
