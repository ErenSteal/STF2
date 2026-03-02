#pragma once
#include "Overlay.h"
#include "Memory.h"
#include "WeaponIcons.h"
#include "Offsets.h"
#include <vector>
#include <string>

class OverlayESP {
private:
    Memory* mem;
    SimpleOverlay* overlay;
    
    struct Player {
        Vec3 position;
        Vec3 headPos;
        Vec2 footScreen;
        Vec2 headScreen;
        int health;
        int team;
        float distance;
        bool valid;
        std::string weaponName;
        int weaponID;
    };
    
    std::vector<Player> players;
    ViewMatrix viewMatrix;
    Vec3 localPos;
    int localTeam;
    
    bool WorldToScreen(const Vec3& world, Vec2& screen) {
        float w = viewMatrix.matrix[3][0] * world.x + 
                  viewMatrix.matrix[3][1] * world.y + 
                  viewMatrix.matrix[3][2] * world.z + 
                  viewMatrix.matrix[3][3];
        
        if (w < 0.01f) return false;
        
        float x = viewMatrix.matrix[0][0] * world.x + 
                  viewMatrix.matrix[0][1] * world.y + 
                  viewMatrix.matrix[0][2] * world.z + 
                  viewMatrix.matrix[0][3];
                  
        float y = viewMatrix.matrix[1][0] * world.x + 
                  viewMatrix.matrix[1][1] * world.y + 
                  viewMatrix.matrix[1][2] * world.z + 
                  viewMatrix.matrix[1][3];
        
        x /= w;
        y /= w;
        
        screen.x = (overlay->width / 2.0f) + (x * overlay->width / 2.0f);
        screen.y = (overlay->height / 2.0f) - (y * overlay->height / 2.0f);
        
        return true;
    }

    int GetWeaponIDFromPawn(uintptr_t pawn) {
        uintptr_t weaponServices = mem->Read<uintptr_t>(pawn + Offsets::weapon.m_pWeaponServices);
        if (!weaponServices) return 0;
        
        uint32_t activeWeaponHandle = mem->Read<uint32_t>(weaponServices + Offsets::weapon.m_hActiveWeapon);
        if (!activeWeaponHandle || activeWeaponHandle == 0xFFFFFFFF) return 0;
        
        uintptr_t client = mem->GetClient();
        uintptr_t entityList = mem->Read<uintptr_t>(client + Offsets::client.dwEntityList);
        
        uintptr_t listEntry = mem->Read<uintptr_t>(entityList + (8 * ((activeWeaponHandle & 0x7FFF) >> 9) + 16));
        if (!listEntry) return 0;
        
        uintptr_t weaponEntity = mem->Read<uintptr_t>(listEntry + 120 * (activeWeaponHandle & 0x1FF));
        if (!weaponEntity) return 0;
        
        uintptr_t attributeManager = weaponEntity + Offsets::weapon.m_AttributeManager;
        uintptr_t item = attributeManager + Offsets::weapon.m_Item;
        short defIndex = mem->Read<short>(item + Offsets::weapon.m_iItemDefinitionIndex);
        
        return (int)defIndex;
    }
    
public:
    bool enabled = false;
    bool boxes = true;
    bool health = true;
    bool distance = true;
    bool teamCheck = true;
    bool weaponText = false;
    bool weaponIcons = true;
    
    OverlayESP(Memory* m, SimpleOverlay* o) : mem(m), overlay(o) {}
    
    void Update() {
        if (!enabled || !mem->IsValid()) {
            players.clear();
            return;
        }
        
        uintptr_t client = mem->GetClient();
        
        // Local player
        uintptr_t localPawn = mem->Read<uintptr_t>(client + Offsets::client.dwLocalPlayerPawn);
        if (localPawn) {
            uintptr_t localSceneNode = mem->Read<uintptr_t>(localPawn + Offsets::entity.m_pGameSceneNode);
            if (localSceneNode) {
                localPos = mem->Read<Vec3>(localSceneNode + Offsets::scene.m_vecAbsOrigin);
            }
            localTeam = mem->Read<int>(localPawn + Offsets::entity.m_iTeamNum);
        }
        
        // View matrix
        mem->ReadBuffer(client + Offsets::client.dwViewMatrix, &viewMatrix, sizeof(ViewMatrix));
        
        // Scan players
        players.clear();
        uintptr_t entityList = mem->Read<uintptr_t>(client + Offsets::client.dwEntityList);
        
        for (int i = 1; i < 64; i++) {
            uintptr_t listEntry = mem->Read<uintptr_t>(entityList + (8 * (i & 0x7FFF) >> 9) + 16);
            if (!listEntry) continue;
            
            uintptr_t controller = mem->Read<uintptr_t>(listEntry + 120 * (i & 0x1FF));
            if (!controller) controller = mem->Read<uintptr_t>(listEntry + 112 * (i & 0x1FF));
            if (!controller) continue;
            
            uint32_t pawnHandle = mem->Read<uint32_t>(controller + Offsets::client.dwLocalPlayerController); // Wait, this offset name is confusing in original code but here it's checking pawn handle
            // Actually usually it's m_hPlayerPawn from controller
            // Checking Offsets.h: m_hPlayerPawn = 0x90c in EntityOffsets? No, in CCSPlayerController?
            // In my new Offsets.h, I put m_hPlayerPawn in EntityOffsets.
            // Let's use Offsets::entity.m_hPlayerPawn which is 0x90c.
            pawnHandle = mem->Read<uint32_t>(controller + Offsets::entity.m_hPlayerPawn);

            if (!pawnHandle) continue;
            
            uintptr_t listEntry2 = mem->Read<uintptr_t>(entityList + 0x8 * ((pawnHandle & 0x7FFF) >> 9) + 16);
            if (!listEntry2) continue;
            
            uintptr_t pawn = mem->Read<uintptr_t>(listEntry2 + 120 * (pawnHandle & 0x1FF));
            if (!pawn) pawn = mem->Read<uintptr_t>(listEntry2 + 112 * (pawnHandle & 0x1FF));
            if (!pawn || pawn == localPawn) continue;
            
            int hp = mem->Read<int>(pawn + Offsets::entity.m_iHealth);
            if (hp <= 0 || hp > 100) continue;
            
            int team = mem->Read<int>(pawn + Offsets::entity.m_iTeamNum);
            if (teamCheck && team == localTeam) continue;
            
            uintptr_t gameSceneNode = mem->Read<uintptr_t>(pawn + Offsets::entity.m_pGameSceneNode);
            if (!gameSceneNode) continue;

            Vec3 pos = mem->Read<Vec3>(gameSceneNode + Offsets::scene.m_vecAbsOrigin);
            Vec3 headPos = pos;
            headPos.z += 75.0f; // Simple head position estimation
            
            float dist = localPos.Distance(pos);
            
            Player p;
            p.position = pos;
            p.headPos = headPos;
            p.health = hp;
            p.team = team;
            p.distance = dist;
            p.valid = true;
            
            if (weaponText || weaponIcons) {
                p.weaponID = GetWeaponIDFromPawn(pawn);
                if (p.weaponID > 0) {
                    p.weaponName = GetWeaponName(p.weaponID);
                }
            }
            
            players.push_back(p);
        }
    }
    
    void Render() {
        if (!enabled) return;
        
        overlay->BeginDraw();
        
        for (auto& p : players) { // non-const to allow modifying if needed, though we don't
            if (!WorldToScreen(p.position, p.footScreen)) continue;
            if (!WorldToScreen(p.headPos, p.headScreen)) continue;
            
            float boxHeight = p.footScreen.y - p.headScreen.y;
            float boxWidth = boxHeight * 0.4f;
            
            // Box
            if (boxes) {
                overlay->DrawBox(
                    (int)(p.footScreen.x - boxWidth / 2),
                    (int)p.headScreen.y,
                    (int)boxWidth,
                    (int)boxHeight,
                    RGB(255, 0, 0)
                );
            }
            
            // Health
            if (health) {
                char hpText[32];
                sprintf_s(hpText, "%d HP", p.health);
                overlay->DrawText(hpText, (int)(p.footScreen.x - 20), (int)(p.headScreen.y - 20), RGB(0, 255, 0));
            }
            
            // Distance
            if (distance) {
                char distText[32];
                sprintf_s(distText, "%.0fm", p.distance / 100.0f);
                overlay->DrawText(distText, (int)(p.footScreen.x - 15), (int)(p.footScreen.y + 5), RGB(255, 255, 255));
            }

            // Weapon Text/Icon
            if (weaponIcons && p.weaponID > 0 && overlay->hIconFont) {
                const char* icon = WeaponIcons::GetIcon(p.weaponID);
                overlay->DrawIcon(icon, (int)(p.footScreen.x - 10), (int)(p.footScreen.y + 16), RGB(255, 255, 0));
            } else if ((weaponText || (weaponIcons && !overlay->hIconFont)) && !p.weaponName.empty()) {
                overlay->DrawText(p.weaponName.c_str(), (int)(p.footScreen.x - 20), (int)(p.footScreen.y + 20), RGB(255, 255, 0));
            }
        }
        
        overlay->EndDraw();
    }
};
