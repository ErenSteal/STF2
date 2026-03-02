import urllib.request
import json
import ssl
import sys

def fetch_offsets():
    ctx = ssl.create_default_context()
    ctx.check_hostname = False
    ctx.verify_mode = ssl.CERT_NONE

    base_url = "https://raw.githubusercontent.com/a2x/cs2-dumper/main/output"
    output_lines = []
    
    # 1. Fetch offsets.json
    print("Fetching offsets.json...")
    try:
        with urllib.request.urlopen(f"{base_url}/offsets.json", context=ctx) as response:
            data = json.loads(response.read().decode())
            client = data.get("client.dll", {})
            
            output_lines.append(f"dwEntityList = {hex(client.get('dwEntityList', 0))}")
            output_lines.append(f"dwLocalPlayerPawn = {hex(client.get('dwLocalPlayerPawn', 0))}")
            output_lines.append(f"dwViewMatrix = {hex(client.get('dwViewMatrix', 0))}")
            output_lines.append(f"dwLocalPlayerController = {hex(client.get('dwLocalPlayerController', 0))}")
            output_lines.append(f"dwViewAngles = {hex(client.get('dwViewAngles', 0))}")
            
    except Exception as e:
        print("Error fetching offsets.json:", e)

    # 2. Fetch buttons.json for Force offsets
    print("Fetching buttons.json...")
    try:
        with urllib.request.urlopen(f"{base_url}/buttons.json", context=ctx) as response:
            data = json.loads(response.read().decode())
            client = data.get("client.dll", {})
            output_lines.append(f"dwForceJump = {hex(client.get('jump', 0))}")
            output_lines.append(f"dwForceCrouch = {hex(client.get('duck', 0))}")
            output_lines.append(f"dwForceAttack = {hex(client.get('attack', 0))}")
    except Exception as e:
        print("Error fetching buttons.json:", e)

    # 3. Fetch client_dll.json
    print("Fetching client_dll.json...")
    try:
        with urllib.request.urlopen(f"{base_url}/client_dll.json", context=ctx) as response:
            data = json.loads(response.read().decode())
            classes = data.get("client.dll", {}).get("classes", {})
            
            # Helper to get field offset safely
            def get_field(cls_name, field_name, default=0):
                return classes.get(cls_name, {}).get("fields", {}).get(field_name, default)

            # C_BaseEntity
            output_lines.append(f"m_iHealth = {hex(get_field('C_BaseEntity', 'm_iHealth', 0x344))}")
            output_lines.append(f"m_iTeamNum = {hex(get_field('C_BaseEntity', 'm_iTeamNum', 0x3bf))}")
            output_lines.append(f"m_pGameSceneNode = {hex(get_field('C_BaseEntity', 'm_pGameSceneNode', 0))}")
            
            # C_BasePlayerPawn / CCSPlayerController
            output_lines.append(f"m_hPlayerPawn = {hex(get_field('CCSPlayerController', 'm_hPlayerPawn', 0))}")
            output_lines.append(f"m_pClippingWeapon = {hex(get_field('C_CSPlayerPawn', 'm_pClippingWeapon', 0))}")
            output_lines.append(f"m_vecViewOffset = {hex(get_field('C_BaseModelEntity', 'm_vecViewOffset', 0))}") # Note: C_BaseModelEntity
            
            # Flashbang
            output_lines.append(f"m_flFlashDuration = {hex(get_field('C_CSPlayerPawnBase', 'm_flFlashDuration', 0))}")
            output_lines.append(f"m_flFlashBangTime = {hex(get_field('C_CSPlayerPawnBase', 'm_flFlashBangTime', 0))}") # Added
            output_lines.append(f"m_flFlashMaxAlpha = {hex(get_field('C_CSPlayerPawnBase', 'm_flFlashMaxAlpha', 0))}") # Added
            output_lines.append(f"m_flFlashScreenshotAlpha = {hex(get_field('C_CSPlayerPawnBase', 'm_flFlashScreenshotAlpha', 0))}") # Added
            output_lines.append(f"m_flFlashOverlayAlpha = {hex(get_field('C_CSPlayerPawnBase', 'm_flFlashOverlayAlpha', 0))}") # Added
            
            # EntitySpottedState_t
            output_lines.append(f"m_entitySpottedState = {hex(get_field('C_CSPlayerPawn', 'm_entitySpottedState', 0))}")
            output_lines.append(f"m_bSpotted = {hex(get_field('EntitySpottedState_t', 'm_bSpotted', 0))}")
            output_lines.append(f"m_bSpottedByMask = {hex(get_field('EntitySpottedState_t', 'm_bSpottedByMask', 0))}")
            
            # Other
            output_lines.append(f"m_lifeState = {hex(get_field('C_BaseEntity', 'm_lifeState', 0))}")
            output_lines.append(f"m_hOwnerEntity = {hex(get_field('C_BaseEntity', 'm_hOwnerEntity', 0))}")
            output_lines.append(f"m_ArmorValue = {hex(get_field('C_CSPlayerPawn', 'm_ArmorValue', 0))}")
            output_lines.append(f"m_bIsScoped = {hex(get_field('C_CSPlayerPawn', 'm_bIsScoped', 0))}")
            output_lines.append(f"m_iShotsFired = {hex(get_field('C_CSPlayerPawn', 'm_iShotsFired', 0))}")
            output_lines.append(f"m_aimPunchAngle = {hex(get_field('C_CSPlayerPawn', 'm_aimPunchAngle', 0))}")
            output_lines.append(f"m_iIDEntIndex = {hex(get_field('C_CSPlayerPawn', 'm_iIDEntIndex', 0))}")
            
            # Weapon
            output_lines.append(f"m_AttributeManager = {hex(get_field('C_EconEntity', 'm_AttributeManager', 0))}")
            
            # Look for m_Item in C_AttributeContainer
            m_Item = get_field('C_AttributeContainer', 'm_Item', 0x50)
            if m_Item == 0: m_Item = 0x50 # Fallback
            output_lines.append(f"m_Item = {hex(m_Item)}")
            
            # Look for m_iItemDefinitionIndex in C_EconItemView
            m_iItemDefinitionIndex = get_field('C_EconItemView', 'm_iItemDefinitionIndex', 0x1BA)
            if m_iItemDefinitionIndex == 0: m_iItemDefinitionIndex = 0x1BA # Fallback
            output_lines.append(f"m_iItemDefinitionIndex = {hex(m_iItemDefinitionIndex)}")
            
            output_lines.append(f"m_pWeaponServices = {hex(get_field('C_BasePlayerPawn', 'm_pWeaponServices', 0))}")
            output_lines.append(f"m_hActiveWeapon = {hex(get_field('CPlayer_WeaponServices', 'm_hActiveWeapon', 0))}")
            output_lines.append(f"m_hMyWeapons = {hex(get_field('CPlayer_WeaponServices', 'm_hMyWeapons', 0))}")

            # C_EconItemView properties
            output_lines.append(f"m_iEntityQuality = {hex(get_field('C_EconItemView', 'm_iEntityQuality', 0))}")
            output_lines.append(f"m_iItemIDHigh = {hex(get_field('C_EconItemView', 'm_iItemIDHigh', 0))}")
            output_lines.append(f"m_iItemIDLow = {hex(get_field('C_EconItemView', 'm_iItemIDLow', 0))}")
            output_lines.append(f"m_iAccountID = {hex(get_field('C_EconItemView', 'm_iAccountID', 0))}")
            output_lines.append(f"m_szCustomName = {hex(get_field('C_EconItemView', 'm_szCustomName', 0))}")
            
            # Bomb
            output_lines.append(f"m_bBombTicking = {hex(get_field('C_PlantedC4', 'm_bBombTicking', 0))}")
            output_lines.append(f"m_flC4Blow = {hex(get_field('C_PlantedC4', 'm_flC4Blow', 0))}")
            output_lines.append(f"m_nBombSite = {hex(get_field('C_PlantedC4', 'm_nBombSite', 0))}")
            output_lines.append(f"m_bBeingDefused = {hex(get_field('C_PlantedC4', 'm_bBeingDefused', 0))}")
            output_lines.append(f"m_flDefuseCountDown = {hex(get_field('C_PlantedC4', 'm_flDefuseCountDown', 0))}")
            output_lines.append(f"m_hBombDefuser = {hex(get_field('C_PlantedC4', 'm_hBombDefuser', 0))}")


    except Exception as e:
        print("Error fetching client_dll.json:", e)

    # Write to file
    with open("offsets_latest.txt", "w") as f:
        for line in output_lines:
            f.write(line + "\n")
            # print(line) # Don't spam console
    
    print("\n[+] Offsets saved to offsets_latest.txt")

if __name__ == "__main__":
    fetch_offsets()
