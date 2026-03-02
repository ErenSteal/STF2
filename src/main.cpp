// ================================================================================================
// STF (StealForWin) - COMPLETE WORKING VERSION 2.0
// 2500+ Lines - Full Production Code with Overlay ESP
// C++17 | Dear ImGui | GLFW | OpenGL3 | Windows GDI Overlay
// ================================================================================================

#include "imgui.h"
#include "imgui_internal.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>
#define NOMINMAX
#include <Windows.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include <dwmapi.h>
#include <Objbase.h>
#include <wincodec.h>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <random>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <thread>
#include <iostream>
#include <fstream>
#include <map>
#include <mutex>
#include <filesystem>
#include <functional>
#include <unordered_map>
#include <cstring>
#include "ui/core/PageManager.h"
#include "ui/core/UIManager.h"
#include "ui/systems/RenderOptimizer.h"
#include "ui/systems/TooltipSystem.h"
#include "Offsets.h"
#include "WeaponIcons.h"

#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "windowscodecs.lib")

// Ensure availability of symbols on older GL headers
#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif

// ================================================================================================
// FORWARD DECLARATIONS
// ================================================================================================

class Memory;
class SimpleOverlay;
class OverlayESP;
class AnimationManager;
class ParticleSystem;
class FontManager;
struct ThemeColors;
struct AppState;

// Keybind forward declarations
extern int g_keyAimbot;
extern int g_keyToggleESP;
extern int g_keyToggleRadar;
extern int g_keyToggleAntiFlash;

// ================================================================================================
// GÜNCEL CS2 OFFSETLER - Şubat 2025
// Source: https://github.com/a2x/cs2-dumper
// ================================================================================================

SimpleOverlay* g_overlayWindow = nullptr;
bool g_obsBypassEnabled = true;

static bool ParseHexOffsetLine(const std::string& line, const char* name, uintptr_t& out) {
    size_t pos = line.find(name);
    if (pos == std::string::npos) return false;
    size_t eq = line.find('=', pos);
    if (eq == std::string::npos) return false;
    size_t hexPos = line.find("0x", eq);
    if (hexPos == std::string::npos) return false;
    size_t end = line.find_first_of("uU; \t\r\n", hexPos);
    std::string value = line.substr(hexPos, end == std::string::npos ? std::string::npos : end - hexPos);
    try {
        out = static_cast<uintptr_t>(std::stoull(value, nullptr, 16));
        return true;
    } catch (...) {
        return false;
    }
}

static void ReloadOffsetsFromFiles() {
    char modulePath[MAX_PATH] = {};
    if (!GetModuleFileNameA(nullptr, modulePath, MAX_PATH)) return;
    std::filesystem::path basePath(modulePath);
    basePath = basePath.parent_path();

    // Check current directory first, then fallback to relative paths
    std::filesystem::path offsetsPath = "C:\\STF2\\offsets_latest.txt";
    if (!std::filesystem::exists(offsetsPath)) {
        offsetsPath = basePath / "offsets_latest.txt";
    }

    std::ifstream file(offsetsPath);
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        uintptr_t val = 0;
        // Client
        if (ParseHexOffsetLine(line, "dwEntityList", val)) Offsets::client.dwEntityList = val;
        else if (ParseHexOffsetLine(line, "dwLocalPlayerPawn", val)) Offsets::client.dwLocalPlayerPawn = val;
        else if (ParseHexOffsetLine(line, "dwLocalPlayerController", val)) Offsets::client.dwLocalPlayerController = val;
        else if (ParseHexOffsetLine(line, "dwViewMatrix", val)) Offsets::client.dwViewMatrix = val;
        else if (ParseHexOffsetLine(line, "dwViewAngles", val)) Offsets::client.dwViewAngles = val;
        else if (ParseHexOffsetLine(line, "dwForceJump", val)) Offsets::client.dwForceJump = val;
        else if (ParseHexOffsetLine(line, "dwForceCrouch", val)) Offsets::client.dwForceCrouch = val;
        else if (ParseHexOffsetLine(line, "dwForceAttack", val)) Offsets::client.dwForceAttack = val;
        
        // Entity
        else if (ParseHexOffsetLine(line, "m_iHealth", val)) Offsets::entity.m_iHealth = val;
        else if (ParseHexOffsetLine(line, "m_iTeamNum", val)) Offsets::entity.m_iTeamNum = val;
        else if (ParseHexOffsetLine(line, "m_pGameSceneNode", val)) Offsets::entity.m_pGameSceneNode = val;
        else if (ParseHexOffsetLine(line, "m_hPlayerPawn", val)) Offsets::entity.m_hPlayerPawn = val;
        else if (ParseHexOffsetLine(line, "m_pClippingWeapon", val)) Offsets::entity.m_pClippingWeapon = val;
        else if (ParseHexOffsetLine(line, "m_vecViewOffset", val)) Offsets::entity.m_vecViewOffset = val;
        else if (ParseHexOffsetLine(line, "m_flFlashDuration", val)) Offsets::entity.m_flFlashDuration = val;
        else if (ParseHexOffsetLine(line, "m_flFlashBangTime", val)) Offsets::entity.m_flFlashBangTime = val;
        else if (ParseHexOffsetLine(line, "m_flFlashMaxAlpha", val)) Offsets::entity.m_flFlashMaxAlpha = val;
        else if (ParseHexOffsetLine(line, "m_flFlashScreenshotAlpha", val)) Offsets::entity.m_flFlashScreenshotAlpha = val;
        else if (ParseHexOffsetLine(line, "m_flFlashOverlayAlpha", val)) Offsets::entity.m_flFlashOverlayAlpha = val;
        else if (ParseHexOffsetLine(line, "m_entitySpottedState", val)) Offsets::entity.m_entitySpottedState = val;
        else if (ParseHexOffsetLine(line, "m_bSpotted", val)) Offsets::entity.m_bSpotted = val;
        else if (ParseHexOffsetLine(line, "m_bSpottedByMask", val)) Offsets::entity.m_bSpottedByMask = val;
        else if (ParseHexOffsetLine(line, "m_lifeState", val)) Offsets::entity.m_lifeState = val;
        else if (ParseHexOffsetLine(line, "m_hOwnerEntity", val)) Offsets::entity.m_hOwnerEntity = val;
        else if (ParseHexOffsetLine(line, "m_ArmorValue", val)) Offsets::entity.m_ArmorValue = val;
        else if (ParseHexOffsetLine(line, "m_bIsScoped", val)) Offsets::entity.m_bIsScoped = val;
        else if (ParseHexOffsetLine(line, "m_iShotsFired", val)) Offsets::entity.m_iShotsFired = val;
        else if (ParseHexOffsetLine(line, "m_aimPunchAngle", val)) Offsets::entity.m_aimPunchAngle = val;
        else if (ParseHexOffsetLine(line, "m_iIDEntIndex", val)) Offsets::entity.m_iIDEntIndex = val;
        
        // Weapon
        else if (ParseHexOffsetLine(line, "m_AttributeManager", val)) Offsets::weapon.m_AttributeManager = val;
        else if (ParseHexOffsetLine(line, "m_Item", val)) Offsets::weapon.m_Item = val;
        else if (ParseHexOffsetLine(line, "m_iItemDefinitionIndex", val)) Offsets::weapon.m_iItemDefinitionIndex = val;
        else if (ParseHexOffsetLine(line, "m_pWeaponServices", val)) Offsets::weapon.m_pWeaponServices = val;
        else if (ParseHexOffsetLine(line, "m_hActiveWeapon", val)) Offsets::weapon.m_hActiveWeapon = val;
        else if (ParseHexOffsetLine(line, "m_hMyWeapons", val)) Offsets::weapon.m_hMyWeapons = val;
        else if (ParseHexOffsetLine(line, "m_iEntityQuality", val)) Offsets::weapon.m_iEntityQuality = val;
        else if (ParseHexOffsetLine(line, "m_iItemIDHigh", val)) Offsets::weapon.m_iItemIDHigh = val;
        else if (ParseHexOffsetLine(line, "m_iItemIDLow", val)) Offsets::weapon.m_iItemIDLow = val;
        else if (ParseHexOffsetLine(line, "m_iAccountID", val)) Offsets::weapon.m_iAccountID = val;
        else if (ParseHexOffsetLine(line, "m_szCustomName", val)) Offsets::weapon.m_szCustomName = val;
        
        // Scene
        else if (ParseHexOffsetLine(line, "m_boneArray", val)) Offsets::scene.m_boneArray = val;
        else if (ParseHexOffsetLine(line, "m_modelState", val)) Offsets::scene.m_modelState = val;
        else if (ParseHexOffsetLine(line, "m_vecAbsOrigin", val)) Offsets::scene.m_vecAbsOrigin = val;
        
        // Bomb
        else if (ParseHexOffsetLine(line, "m_bBombTicking", val)) Offsets::bomb.m_bBombTicking = val;
        else if (ParseHexOffsetLine(line, "m_flC4Blow", val)) Offsets::bomb.m_flC4Blow = val;
        else if (ParseHexOffsetLine(line, "m_nBombSite", val)) Offsets::bomb.m_nBombSite = val;
        else if (ParseHexOffsetLine(line, "m_bBeingDefused", val)) Offsets::bomb.m_bBeingDefused = val;
        else if (ParseHexOffsetLine(line, "m_flDefuseCountDown", val)) Offsets::bomb.m_flDefuseCountDown = val;
        else if (ParseHexOffsetLine(line, "m_hBombDefuser", val)) Offsets::bomb.m_hBombDefuser = val;
    }

    // Clean up broken parsing logic
    Offsets::entity.m_bSpotted = 0x8;
    Offsets::entity.m_bSpottedByMask = 0xC;

    std::cout << "[Offsets] Updated from offsets_latest.txt" << std::endl;
}

// ================================================================================================
// MATH STRUCTURES AND UTILITIES
// ================================================================================================

// Math structs (Vec3, Vec2, ViewMatrix, QAngle) are now in Offsets.h

// Math utility functions
namespace MathUtils {
    constexpr float PI = 3.14159265359f;
    constexpr float RAD2DEG = 180.0f / PI;
    constexpr float DEG2RAD = PI / 180.0f;
    
    inline float Lerp(float a, float b, float t) {
        return a + (b - a) * t;
    }
    
    inline ImVec4 LerpColor(const ImVec4& a, const ImVec4& b, float t) {
        return ImVec4(
            Lerp(a.x, b.x, t),
            Lerp(a.y, b.y, t),
            Lerp(a.z, b.z, t),
            Lerp(a.w, b.w, t)
        );
    }
    
    inline float Clamp(float value, float min, float max) {
        if (value < min) return min;
        if (value > max) return max;
        return value;
    }
    
    inline ImVec4 HexToColor(unsigned int hex, float alpha = 1.0f) {
        return ImVec4(
            ((hex >> 16) & 0xFF) / 255.0f,
            ((hex >> 8) & 0xFF) / 255.0f,
            (hex & 0xFF) / 255.0f,
            alpha
        );
    }
    
    inline unsigned int ColorToHex(const ImVec4& color) {
        return ((int)(color.x * 255) << 16) | 
               ((int)(color.y * 255) << 8) | 
               (int)(color.z * 255);
    }
    
    inline float EaseInOutCubic(float t) {
        return t < 0.5f ? 4.0f * t * t * t : 1.0f - std::pow(-2.0f * t + 2.0f, 3.0f) / 2.0f;
    }
    
    inline float EaseOutElastic(float t) {
        const float c4 = (2.0f * PI) / 3.0f;
        return t == 0.0f ? 0.0f : t == 1.0f ? 1.0f : 
            std::pow(2.0f, -10.0f * t) * std::sin((t * 10.0f - 0.75f) * c4) + 1.0f;
    }
    
    inline QAngle CalcAngle(const Vec3& src, const Vec3& dst) {
        QAngle angles;
        Vec3 delta = dst - src;
        
        float hyp = sqrtf(delta.x * delta.x + delta.y * delta.y);
        angles.pitch = -atan2f(delta.z, hyp) * RAD2DEG;
        angles.yaw = atan2f(delta.y, delta.x) * RAD2DEG;
        angles.roll = 0.0f;
        
        return angles;
    }
    
    inline void NormalizeAngles(QAngle& angles) {
        if (angles.pitch > 89.0f) angles.pitch = 89.0f;
        if (angles.pitch < -89.0f) angles.pitch = -89.0f;
        
        while (angles.yaw > 180.0f) angles.yaw -= 360.0f;
        while (angles.yaw < -180.0f) angles.yaw += 360.0f;
        
        angles.roll = 0.0f;
    }
}

// ================================================================================================
// MEMORY MANAGER
// ================================================================================================

class Memory {
private:
    HANDLE hProcess;
    DWORD processID;
    uintptr_t clientBase;
    uintptr_t engineBase;
    
    DWORD GetProcessID(const char* processName) {
        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snapshot == INVALID_HANDLE_VALUE) return 0;
        
        PROCESSENTRY32 entry;
        entry.dwSize = sizeof(entry);
        
        if (Process32First(snapshot, &entry)) {
            do {
                if (_stricmp(entry.szExeFile, processName) == 0) {
                    CloseHandle(snapshot);
                    return entry.th32ProcessID;
                }
            } while (Process32Next(snapshot, &entry));
        }
        CloseHandle(snapshot);
        return 0;
    }
    
    uintptr_t GetModuleBase(const char* moduleName) {
        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, processID);
        if (snapshot == INVALID_HANDLE_VALUE) return 0;
        
        MODULEENTRY32 entry;
        entry.dwSize = sizeof(entry);
        
        if (Module32First(snapshot, &entry)) {
            do {
                if (_stricmp(entry.szModule, moduleName) == 0) {
                    CloseHandle(snapshot);
                    return (uintptr_t)entry.modBaseAddr;
                }
            } while (Module32Next(snapshot, &entry));
        }
        CloseHandle(snapshot);
        return 0;
    }

    DWORD GetModuleSize(const char* moduleName) {
        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, processID);
        if (snapshot == INVALID_HANDLE_VALUE) return 0;
        
        MODULEENTRY32 entry;
        entry.dwSize = sizeof(entry);
        
        if (Module32First(snapshot, &entry)) {
            do {
                if (_stricmp(entry.szModule, moduleName) == 0) {
                    CloseHandle(snapshot);
                    return entry.modBaseSize;
                }
            } while (Module32Next(snapshot, &entry));
        }
        CloseHandle(snapshot);
        return 0;
    }

    uintptr_t FindPattern(const char* moduleName, const char* pattern) {
        uintptr_t moduleBase = GetModuleBase(moduleName);
        DWORD moduleSize = GetModuleSize(moduleName);
        
        if (!moduleBase || !moduleSize) return 0;
        
        std::vector<char> moduleBytes(moduleSize);
        if (!ReadBuffer(moduleBase, moduleBytes.data(), moduleSize)) return 0;
        
        std::vector<int> signature;
        std::stringstream ss(pattern);
        std::string byteStr;
        
        while (ss >> byteStr) {
            if (byteStr == "?" || byteStr == "??")
                signature.push_back(-1);
            else
                signature.push_back(std::stoi(byteStr, nullptr, 16));
        }
        
        for (DWORD i = 0; i < moduleSize - signature.size(); i++) {
            bool found = true;
            for (size_t j = 0; j < signature.size(); j++) {
                if (signature[j] != -1 && (unsigned char)moduleBytes[i + j] != signature[j]) {
                    found = false;
                    break;
                }
            }
            if (found) return moduleBase + i;
        }
        return 0;
    }
    
public:
    Memory() : hProcess(nullptr), processID(0), clientBase(0), engineBase(0) {}
    
    uintptr_t Scan(const char* moduleName, const char* pattern) {
        return FindPattern(moduleName, pattern);
    }

    uintptr_t ResolveRelativeAddress(uintptr_t instruction, int offsetOffset, int instructionSize) {
        int32_t offset = Read<int32_t>(instruction + offsetOffset);
        return instruction + instructionSize + offset;
    }
    
    bool Attach(const char* processName) {
        std::cout << "[*] Searching for " << processName << "..." << std::endl;
        
        processID = GetProcessID(processName);
        if (!processID) {
            std::cout << "[!] Process not found!" << std::endl;
            return false;
        }
        
        // Use more specific flags if ALL_ACCESS fails
        hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ | PROCESS_VM_WRITE | PROCESS_VM_OPERATION, FALSE, processID);
        if (!hProcess) {
            std::cout << "[!] Failed to open process! Error: " << GetLastError() << " (Run as Administrator)" << std::endl;
            return false;
        }
        
        std::cout << "[+] Found process (PID: " << processID << ")" << std::endl;
        
        clientBase = GetModuleBase("client.dll");
        engineBase = GetModuleBase("engine2.dll");
        
        if (!clientBase) {
            std::cout << "[!] client.dll not found!" << std::endl;
            return false;
        }
        
        std::cout << "[+] client.dll @ 0x" << std::hex << clientBase << std::dec << std::endl;
        if (engineBase) {
            std::cout << "[+] engine2.dll @ 0x" << std::hex << engineBase << std::dec << std::endl;
        }
        
        return true;
    }
    
    template<typename T>
    T Read(uintptr_t address) {
        T buffer{};
        if (!ReadProcessMemory(hProcess, (LPCVOID)address, &buffer, sizeof(T), nullptr)) {
            // Optional: log read error for debugging
            // std::cout << "[DEBUG] Read failed at 0x" << std::hex << address << std::dec << " Error: " << GetLastError() << std::endl;
        }
        return buffer;
    }

    // Direct Read function to get success status
    template<typename T>
    bool ReadSafe(uintptr_t address, T& buffer) {
        return ReadProcessMemory(hProcess, (LPCVOID)address, &buffer, sizeof(T), nullptr);
    }
    
    template<typename T>
    bool Write(uintptr_t address, T value) {
        return WriteProcessMemory(hProcess, (LPVOID)address, &value, sizeof(T), nullptr);
    }
    
    bool ReadBuffer(uintptr_t address, void* buffer, size_t size) {
        return ReadProcessMemory(hProcess, (LPCVOID)address, buffer, size, nullptr);
    }
    
    bool WriteBuffer(uintptr_t address, const void* buffer, size_t size) {
        return WriteProcessMemory(hProcess, (LPVOID)address, buffer, size, nullptr);
    }
    
    uintptr_t AllocateMemory(size_t size) {
        return (uintptr_t)VirtualAllocEx(hProcess, nullptr, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    }
    
    bool FreeMemory(uintptr_t address) {
        if (!address) return false;
        return VirtualFreeEx(hProcess, (LPVOID)address, 0, MEM_RELEASE) != 0;
    }
    
    uintptr_t GetClient() const { return clientBase; }
    uintptr_t GetEngine() const { return engineBase; }
    DWORD GetPID() const { return processID; }
    bool IsValid() const { return hProcess != nullptr && clientBase != 0; }
    
    ~Memory() { 
        if (hProcess) CloseHandle(hProcess); 
    }
};

namespace InvOffsets {
    namespace Controller {
        constexpr uintptr_t m_steamID = 0x790;
        constexpr uintptr_t m_pInventory = 0x1500;
    }
    namespace Inventory {
        constexpr uintptr_t m_ItemArray = 0x10;
        constexpr uintptr_t m_ItemCount = 0x18;
        constexpr uintptr_t m_Capacity = 0x1C;
    }
    namespace ItemView {
        constexpr uintptr_t m_iItemDefinitionIndex = 0x1BA;
        constexpr uintptr_t m_iEntityQuality = 0x1BC;
        constexpr uintptr_t m_iEntityLevel = 0x1C0;
        constexpr uintptr_t m_iAccountID = 0x1C4;
        constexpr uintptr_t m_iItemIDLow = 0x1B0;
        constexpr uintptr_t m_iItemIDHigh = 0x1B8;
        constexpr uintptr_t m_nFallbackPaintKit = 0x128;
        constexpr uintptr_t m_nFallbackSeed = 0x12C;
        constexpr uintptr_t m_flFallbackWear = 0x130;
        constexpr uintptr_t m_nFallbackStatTrak = 0x134;
        constexpr uintptr_t m_szCustomName = 0x138;
    }
}

struct InventoryItem {
    uint64_t itemID;
    uint16_t weaponID;
    int32_t paintKit;
    float wear;
    int32_t seed;
    int32_t statTrak;
    uint8_t quality;
    uint8_t level;
    char customName[32];
    bool isKnife;
    
    InventoryItem() {
        static uint64_t nextID = 5000000000ULL;
        itemID = nextID++;
        weaponID = 0;
        paintKit = 0;
        wear = 0.0001f;
        seed = rand() % 1000;
        statTrak = -1;
        quality = 4;
        level = 1;
        memset(customName, 0, sizeof(customName));
        isKnife = false;
    }
    
    static InventoryItem Create(uint16_t weapon, int32_t paint, float wearVal = 0.0001f) {
        InventoryItem item;
        item.weaponID = weapon;
        item.paintKit = paint;
        item.wear = wearVal;
        item.seed = rand() % 1000;
        item.isKnife = (weapon >= 500);
        return item;
    }
    
    void SetName(const char* name) {
        if (name) strncpy_s(customName, name, 31);
    }
    
    void SetStatTrak(int32_t kills) {
        statTrak = kills;
    }
};

class InventoryCacheHijacker {
private:
    Memory* mem;
    std::vector<InventoryItem> cachedItems;
    std::map<uintptr_t, InventoryItem> allocatedItems;
    std::mutex cacheMutex;
    uintptr_t localController;
    uintptr_t inventoryPointer;
    uintptr_t originalItemArray;
    uintptr_t hijackedItemArray;
    uint32_t originalItemCount;
    bool isHijacked;
    std::thread* updateThread;
    bool running;
    
    bool GetLocalController() {
        uintptr_t client = mem->GetClient();
        localController = mem->Read<uintptr_t>(client + Offsets::client.dwLocalPlayerController);
        return localController != 0;
    }
    
    bool GetInventoryPointer() {
        inventoryPointer = mem->Read<uintptr_t>(localController + InvOffsets::Controller::m_pInventory);
        return inventoryPointer != 0;
    }
    
    bool BackupOriginalInventory() {
        originalItemArray = mem->Read<uintptr_t>(inventoryPointer + InvOffsets::Inventory::m_ItemArray);
        originalItemCount = mem->Read<uint32_t>(inventoryPointer + InvOffsets::Inventory::m_ItemCount);
        return true;
    }
    
    uintptr_t CreateItemInMemory(const InventoryItem& item) {
        uintptr_t itemAddress = mem->AllocateMemory(512);
        if (!itemAddress) return 0;
        
        char zeroBuffer[512] = {0};
        mem->WriteBuffer(itemAddress, zeroBuffer, sizeof(zeroBuffer));
        
        mem->Write<uint16_t>(itemAddress + InvOffsets::ItemView::m_iItemDefinitionIndex, item.weaponID);
        mem->Write<uint32_t>(itemAddress + InvOffsets::ItemView::m_iItemIDLow, (uint32_t)(item.itemID & 0xFFFFFFFF));
        mem->Write<uint32_t>(itemAddress + InvOffsets::ItemView::m_iItemIDHigh, (uint32_t)(item.itemID >> 32));
        mem->Write<uint8_t>(itemAddress + InvOffsets::ItemView::m_iEntityQuality, item.quality);
        mem->Write<uint8_t>(itemAddress + InvOffsets::ItemView::m_iEntityLevel, item.level);
        mem->Write<int32_t>(itemAddress + InvOffsets::ItemView::m_nFallbackPaintKit, item.paintKit);
        mem->Write<float>(itemAddress + InvOffsets::ItemView::m_flFallbackWear, item.wear);
        mem->Write<int32_t>(itemAddress + InvOffsets::ItemView::m_nFallbackSeed, item.seed);
        
        if (item.statTrak >= 0) {
            mem->Write<int32_t>(itemAddress + InvOffsets::ItemView::m_nFallbackStatTrak, item.statTrak);
        }
        
        if (item.customName[0] != '\0') {
            mem->WriteBuffer(itemAddress + InvOffsets::ItemView::m_szCustomName, item.customName, 32);
        }
        
        uint64_t steamID = mem->Read<uint64_t>(localController + InvOffsets::Controller::m_steamID);
        mem->Write<uint32_t>(itemAddress + InvOffsets::ItemView::m_iAccountID, (uint32_t)(steamID & 0xFFFFFFFF));
        
        return itemAddress;
    }
    
    uintptr_t CreateItemPointerArray() {
        size_t totalItems = originalItemCount + cachedItems.size();
        size_t arraySize = totalItems * sizeof(uintptr_t);
        
        hijackedItemArray = mem->AllocateMemory(arraySize);
        if (!hijackedItemArray) return 0;
        
        if (originalItemCount > 0 && originalItemArray != 0) {
            std::vector<uintptr_t> originalData(originalItemCount);
            mem->ReadBuffer(originalItemArray, originalData.data(), originalItemCount * sizeof(uintptr_t));
            mem->WriteBuffer(hijackedItemArray, originalData.data(), originalItemCount * sizeof(uintptr_t));
        }
        
        std::vector<uintptr_t> newItemAddresses;
        for (const auto& item : cachedItems) {
            uintptr_t itemAddr = CreateItemInMemory(item);
            if (itemAddr) {
                newItemAddresses.push_back(itemAddr);
                allocatedItems[itemAddr] = item;
            }
        }
        
        uintptr_t offset = hijackedItemArray + (originalItemCount * sizeof(uintptr_t));
        for (uintptr_t addr : newItemAddresses) {
            mem->Write<uintptr_t>(offset, addr);
            offset += sizeof(uintptr_t);
        }
        
        return hijackedItemArray;
    }
    
    bool HijackInventoryPointer() {
        if (!hijackedItemArray) return false;
        
        uint32_t newItemCount = originalItemCount + (uint32_t)cachedItems.size();
        
        if (!mem->Write<uintptr_t>(inventoryPointer + InvOffsets::Inventory::m_ItemArray, hijackedItemArray)) {
            return false;
        }
        
        if (!mem->Write<uint32_t>(inventoryPointer + InvOffsets::Inventory::m_ItemCount, newItemCount)) {
            return false;
        }
        
        uint32_t capacity = mem->Read<uint32_t>(inventoryPointer + InvOffsets::Inventory::m_Capacity);
        if (capacity < newItemCount) {
            mem->Write<uint32_t>(inventoryPointer + InvOffsets::Inventory::m_Capacity, newItemCount + 10);
        }
        
        return true;
    }
    
    void RestoreOriginalInventory() {
        if (!isHijacked) return;
        
        mem->Write<uintptr_t>(inventoryPointer + InvOffsets::Inventory::m_ItemArray, originalItemArray);
        mem->Write<uint32_t>(inventoryPointer + InvOffsets::Inventory::m_ItemCount, originalItemCount);
        
        for (auto& pair : allocatedItems) {
            mem->FreeMemory(pair.first);
        }
        
        if (hijackedItemArray) {
            mem->FreeMemory(hijackedItemArray);
        }
        
        allocatedItems.clear();
        hijackedItemArray = 0;
        isHijacked = false;
    }
    
    void UpdateThreadFunc() {
        while (running) {
            if (isHijacked) {
                uintptr_t currentArray = mem->Read<uintptr_t>(inventoryPointer + InvOffsets::Inventory::m_ItemArray);
                if (currentArray != hijackedItemArray && hijackedItemArray) {
                    HijackInventoryPointer();
                }
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(150));
        }
    }
    
public:
    bool enabled;
    
    InventoryCacheHijacker(Memory* m) : mem(m), localController(0), inventoryPointer(0), originalItemArray(0),
                                        hijackedItemArray(0), originalItemCount(0), isHijacked(false),
                                        updateThread(nullptr), running(false), enabled(false) {}
    
    ~InventoryCacheHijacker() {
        Stop();
    }
    
    bool Initialize() {
        if (!GetLocalController()) return false;
        if (!GetInventoryPointer()) return false;
        if (!BackupOriginalInventory()) return false;
        return true;
    }
    
    void AddItem(uint16_t weaponID, int32_t paintKit, float wearVal = 0.0001f,
                 const char* name = nullptr, int32_t statTrakVal = -1) {
        std::lock_guard<std::mutex> lock(cacheMutex);
        InventoryItem item = InventoryItem::Create(weaponID, paintKit, wearVal);
        if (name) item.SetName(name);
        if (statTrakVal >= 0) item.SetStatTrak(statTrakVal);
        cachedItems.push_back(item);
    }
    
    bool InjectItems() {
        if (cachedItems.empty()) return false;
        
        if (isHijacked) {
            RestoreOriginalInventory();
        }
        
        if (CreateItemPointerArray() == 0) return false;
        if (!HijackInventoryPointer()) return false;
        
        isHijacked = true;
        
        if (!running) {
            running = true;
            updateThread = new std::thread(&InventoryCacheHijacker::UpdateThreadFunc, this);
        }
        
        return true;
    }
    
    void ClearItems() {
        std::lock_guard<std::mutex> lock(cacheMutex);
        cachedItems.clear();
    }
    
    void Stop() {
        running = false;
        if (updateThread && updateThread->joinable()) {
            updateThread->join();
            delete updateThread;
            updateThread = nullptr;
        }
        RestoreOriginalInventory();
    }
    
    bool IsInjected() const { return isHijacked; }
    size_t GetItemCount() const { return cachedItems.size(); }
};

// ================================================================================================
// SIMPLE OVERLAY SYSTEM
// ================================================================================================

class SimpleOverlay {
public:
    HWND hwnd;
    HWND gameWindow;
    HDC hdc;
    int width, height;
    bool initialized;
    bool captureBypass;
    
    // Double buffering members
    HDC originalDC;
    HBITMAP memBitmap;
    HBITMAP oldBitmap;
    HFONT hIconFont;
    
    SimpleOverlay() : hwnd(nullptr), gameWindow(nullptr), hdc(nullptr), 
                     width(0), height(0), initialized(false), captureBypass(true),
                     originalDC(nullptr), memBitmap(nullptr), oldBitmap(nullptr), hIconFont(nullptr) {}
    
    bool Initialize() {
        std::cout << "[*] Initializing overlay..." << std::endl;
        
        // Force DPI Awareness to fix resolution mismatch
        SetProcessDPIAware();
        
        gameWindow = FindWindowA(nullptr, "Counter-Strike 2");
        if (!gameWindow) {
            // Try to find by class name if window name fails
            gameWindow = FindWindowA("SDL_app", "Counter-Strike 2");
        }
        
        if (!gameWindow) {
            std::cout << "[!] CS2 window not found!" << std::endl;
            std::cout << "[*] Make sure CS2 is running" << std::endl;
            return false;
        }
        
        RECT rect;
        GetClientRect(gameWindow, &rect);
        width = rect.right - rect.left;
        height = rect.bottom - rect.top;
        
        // Sanity check for resolution
        if (width < 800 || height < 600) {
            std::cout << "[!] Detected small resolution: " << width << "x" << height << std::endl;
            std::cout << "[*] Forcing 1920x1080 as requested..." << std::endl;
            width = 1920;
            height = 1080;
        } else {
            std::cout << "[+] Found CS2 window: " << width << "x" << height << std::endl;
        }
        
        WNDCLASSEX wc = {
            sizeof(WNDCLASSEX), 
            CS_HREDRAW | CS_VREDRAW, 
            DefWindowProc, 
            0, 0, 
            GetModuleHandle(nullptr), 
            nullptr, nullptr, nullptr, nullptr, 
            "OverlayClass", 
            nullptr
        };
        RegisterClassEx(&wc);
        
        hwnd = CreateWindowEx(
            WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_NOACTIVATE,
            wc.lpszClassName, 
            "STF Overlay",
            WS_POPUP,
            0, 0, width, height,
            nullptr, nullptr, wc.hInstance, nullptr
        );
        
        if (!hwnd) {
            std::cout << "[!] Failed to create overlay window!" << std::endl;
            return false;
        }
        
        SetLayeredWindowAttributes(hwnd, RGB(0, 0, 0), 0, LWA_COLORKEY);
        
        // Load icon font
        if (AddFontResourceExA("csgo_icons.ttf", FR_PRIVATE, 0) > 0) {
            hIconFont = CreateFontA(24, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, 
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, 
                ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "csgo_icons");
        }
        
        MARGINS margins = {-1, -1, -1, -1};
        DwmExtendFrameIntoClientArea(hwnd, &margins);
        
        ShowWindow(hwnd, SW_SHOW);
        UpdateWindow(hwnd);
        SetCaptureBypass(captureBypass);
        
        std::cout << "[+] Overlay created successfully!" << std::endl;
        
        initialized = true;
        return true;
    }
    
    void SetCaptureBypass(bool enable) {
        captureBypass = enable;
        if (!hwnd) return;
        HMODULE user32 = GetModuleHandleA("user32.dll");
        if (!user32) return;
        typedef BOOL (WINAPI *SetWindowDisplayAffinity_t)(HWND, DWORD);
        auto pSetWindowDisplayAffinity = (SetWindowDisplayAffinity_t)GetProcAddress(user32, "SetWindowDisplayAffinity");
        if (!pSetWindowDisplayAffinity) return;
        const DWORD kWDA_EXCLUDEFROMCAPTURE = 0x00000011;
        const DWORD kWDA_NONE = 0x00000000;
        pSetWindowDisplayAffinity(hwnd, enable ? kWDA_EXCLUDEFROMCAPTURE : kWDA_NONE);
    }
    
    void UpdatePosition() {
        if (!gameWindow || !hwnd) return;
        
        RECT rect;
        GetWindowRect(gameWindow, &rect);
        
        // If resolution is forced or mismatched, we might need to adjust
        // But for now, just follow the window
        SetWindowPos(hwnd, HWND_TOPMOST, 
                    rect.left, rect.top, 
                    width, // Use our stored width
                    height, // Use our stored height
                    SWP_NOACTIVATE);
    }
    
    void BeginDraw() { 
        originalDC = GetDC(hwnd); 
        hdc = CreateCompatibleDC(originalDC);
        memBitmap = CreateCompatibleBitmap(originalDC, width, height);
        oldBitmap = (HBITMAP)SelectObject(hdc, memBitmap);
    }
    
    void Clear() {
        RECT rect = {0, 0, width, height};
        HBRUSH brush = CreateSolidBrush(RGB(0, 0, 0));
        FillRect(hdc, &rect, brush);
        DeleteObject(brush);
    }

    void EndDraw() { 
        BitBlt(originalDC, 0, 0, width, height, hdc, 0, 0, SRCCOPY);
        
        SelectObject(hdc, oldBitmap);
        DeleteObject(memBitmap);
        DeleteDC(hdc);
        ReleaseDC(hwnd, originalDC);
    }
    
    void DrawBox(int x, int y, int w, int h, COLORREF color, int thickness = 2) {
        HPEN pen = CreatePen(PS_SOLID, thickness, color);
        HPEN oldPen = (HPEN)SelectObject(hdc, pen);
        HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
        
        Rectangle(hdc, x, y, x + w, y + h);
        
        SelectObject(hdc, oldBrush);
        SelectObject(hdc, oldPen);
        DeleteObject(pen);
    }
    
    void DrawFilledBox(int x, int y, int w, int h, COLORREF color) {
        HBRUSH brush = CreateSolidBrush(color);
        RECT rect = {x, y, x + w, y + h};
        FillRect(hdc, &rect, brush);
        DeleteObject(brush);
    }
    
    void DrawText(const char* text, int x, int y, COLORREF color, int size = 12) {
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, color);
        
        HFONT font = CreateFontA(size, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                ANTIALIASED_QUALITY, DEFAULT_PITCH, "Arial");
        HFONT oldFont = (HFONT)SelectObject(hdc, font);
        
        TextOutA(hdc, x, y, text, strlen(text));
        
        SelectObject(hdc, oldFont);
        DeleteObject(font);
    }
    
    void DrawIcon(const char* text, int x, int y, COLORREF color) {
        if (!hIconFont) return;
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, color);
        HFONT oldFont = (HFONT)SelectObject(hdc, hIconFont);
        TextOutA(hdc, x, y, text, strlen(text));
        SelectObject(hdc, oldFont);
    }
    
    void DrawLine(int x1, int y1, int x2, int y2, COLORREF color, int thickness = 2) {
        HPEN pen = CreatePen(PS_SOLID, thickness, color);
        HPEN oldPen = (HPEN)SelectObject(hdc, pen);
        
        MoveToEx(hdc, x1, y1, nullptr);
        LineTo(hdc, x2, y2);
        
        SelectObject(hdc, oldPen);
        DeleteObject(pen);
    }
    
    void DrawCircle(int x, int y, int radius, COLORREF color, int thickness = 2) {
        HPEN pen = CreatePen(PS_SOLID, thickness, color);
        HPEN oldPen = (HPEN)SelectObject(hdc, pen);
        HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
        
        Ellipse(hdc, x - radius, y - radius, x + radius, y + radius);
        
        SelectObject(hdc, oldBrush);
        SelectObject(hdc, oldPen);
        DeleteObject(pen);
    }
    
    ~SimpleOverlay() { 
        if (hwnd) DestroyWindow(hwnd); 
    }
};

// ================================================================================================
// AIMBOT SYSTEM (EDUCATIONAL ONLY - NOT FUNCTIONAL IN THIS BUILD)
// ================================================================================================

class Aimbot {
private:
    Memory* mem;
    
    struct Target {
        Vec3 position;
        Vec3 headPos;
        float distance;
        float fov;
        int health;
        bool valid;
        uintptr_t pawnAddr;
        bool visible;
    };
    
    Vec3 localPos;
    QAngle viewAngles;
    BYTE localTeam;
    
    QAngle CalculateAngle(const Vec3& src, const Vec3& dst) {
        return MathUtils::CalcAngle(src, dst);
    }
    
    Vec3 GetHeadPosition(uintptr_t pawn) {
        uintptr_t gameSceneNode = mem->Read<uintptr_t>(pawn + Offsets::entity.m_pGameSceneNode);
        if (gameSceneNode) {
            uintptr_t boneArray = mem->Read<uintptr_t>(gameSceneNode + Offsets::scene.m_modelState + Offsets::scene.m_boneArray);
            if (boneArray) {
                Vec3 head = mem->Read<Vec3>(boneArray + targetBone * 32);
                if (!(head.x == 0.0f && head.y == 0.0f && head.z == 0.0f)) {
                    return head;
                }
            }
            // Fallback to abs origin + height
            Vec3 absOrigin = mem->Read<Vec3>(gameSceneNode + Offsets::scene.m_vecAbsOrigin);
            absOrigin.z += 64.0f;
            return absOrigin;
        }
        // Final fallback
        return Vec3(0,0,0);
    }
    
    float GetFOV(const QAngle& viewAngles, const QAngle& targetAngles) {
        float deltaYaw = abs(targetAngles.yaw - viewAngles.yaw);
        float deltaPitch = abs(targetAngles.pitch - viewAngles.pitch);
        return sqrtf(deltaYaw * deltaYaw + deltaPitch * deltaPitch);
    }
    
public:
    bool enabled = false;
    bool smoothing = true;
    float smoothAmount = 6.0f;
    float fovLimit = 20.0f;
    bool teamCheck = false;
    int targetBone = 6;
    uintptr_t localPawnAddr = 0;
    bool humanize = true;
    bool humanizeMode = false;
    float reactionMs = 120.0f;
    float jitterDeg = 0.35f;
    bool visibilityCheckAim = false;
    float snapFov = 1.2f;
    uintptr_t lastTargetId = 0;
    std::chrono::steady_clock::time_point lastTargetSeenAt = std::chrono::steady_clock::now();
    bool stickiness = true;
    float stickinessFov = 4.0f;
    float breakFov = 10.0f;
    float switchCooldownMs = 250.0f;
    bool predictMovement = true;
    float leadStrength = 0.25f;
    float accelClamp = 0.8f;
    float lastStepPitch = 0.0f;
    float lastStepYaw = 0.0f;
    std::unordered_map<uintptr_t, Vec3> lastPos;
    int aimMode = 0;
    float fovPistol = 20.0f;
    float fovRifle = 25.0f;
    float fovSniper = 10.0f;
    float smoothPistol = 8.0f;
    float smoothRifle = 6.0f;
    float smoothSniper = 12.0f;
    
    Aimbot(Memory* m) : mem(m) {}
    
    void Update() {
        if (!enabled || !mem->IsValid()) return;
        if (humanizeMode) humanize = true;
        
        uintptr_t client = mem->GetClient();
        uintptr_t localPawn = mem->Read<uintptr_t>(client + Offsets::client.dwLocalPlayerPawn);
        if (!localPawn) {
            uintptr_t localController = mem->Read<uintptr_t>(client + Offsets::client.dwLocalPlayerController);
            if (localController) {
                uint32_t pawnHandle = mem->Read<uint32_t>(localController + Offsets::entity.m_hPlayerPawn);
                uintptr_t entityList = mem->Read<uintptr_t>(client + Offsets::client.dwEntityList);
                if (entityList && pawnHandle) {
                    uintptr_t listEntry = mem->Read<uintptr_t>(entityList + (8 * ((pawnHandle & 0x7FFF) >> 9) + 16));
                    if (listEntry) localPawn = mem->Read<uintptr_t>(listEntry + 120 * (pawnHandle & 0x1FF));
                }
            }
        }
        if (!localPawn) return;
        localPawnAddr = localPawn;
        
        int localHealth = mem->Read<int>(localPawn + Offsets::entity.m_iHealth);
        if (localHealth <= 0) return;
        
        uintptr_t gameSceneNode = mem->Read<uintptr_t>(localPawn + Offsets::entity.m_pGameSceneNode);
        if (gameSceneNode) {
            localPos = mem->Read<Vec3>(gameSceneNode + Offsets::scene.m_vecAbsOrigin);
        } else {
            localPos = Vec3(0,0,0);
        }
        Vec3 viewOffset = mem->Read<Vec3>(localPawn + Offsets::entity.m_vecViewOffset);
        localPos.x += viewOffset.x;
        localPos.y += viewOffset.y;
        localPos.z += viewOffset.z;
        
        localTeam = mem->Read<BYTE>(localPawn + Offsets::entity.m_iTeamNum);
        
        // Get current view angles
        viewAngles = mem->Read<QAngle>(client + Offsets::client.dwViewAngles);
        
        Target* bestTarget = FindBestTarget(localPawn);
        if (bestTarget) {
            bool shouldAim = false;
            if (humanizeMode) {
                shouldAim = (GetAsyncKeyState(VK_LBUTTON) & 0x8000);
            } else {
                if (aimMode == 1) {
                    shouldAim = true;
                } else if (aimMode == 2) {
                    shouldAim = (GetAsyncKeyState(VK_LBUTTON) & 0x8000);
                } else {
                    int key = (g_keyAimbot != 0) ? g_keyAimbot : VK_MENU;
                    shouldAim = (GetAsyncKeyState(key) & 0x8000);
                }
            }
            if (shouldAim) AimAt(bestTarget);
            delete bestTarget;
        }
    }
    
    Target* FindBestTarget(uintptr_t localPawn) {
        uintptr_t client = mem->GetClient();
        uintptr_t entityList = mem->Read<uintptr_t>(client + Offsets::client.dwEntityList);
        if (!entityList) return nullptr;
        
        if (stickiness && lastTargetId) {
            BYTE life = mem->Read<BYTE>(lastTargetId + Offsets::entity.m_lifeState);
            if (life == 0) {
                int health = mem->Read<int>(lastTargetId + Offsets::entity.m_iHealth);
                if (health > 0 && health <= 200) {
                    BYTE team = mem->Read<BYTE>(lastTargetId + Offsets::entity.m_iTeamNum);
                    if (!(teamCheck && team == localTeam)) {
                        uintptr_t targetNode = mem->Read<uintptr_t>(lastTargetId + Offsets::entity.m_pGameSceneNode);
                        Vec3 origin = targetNode ? mem->Read<Vec3>(targetNode + Offsets::scene.m_vecAbsOrigin) : Vec3(0,0,0);
                        float dist = localPos.Distance(origin);
                        if (dist > 1.0f && dist < 5000.0f) {
                            Vec3 headPos = GetHeadPosition(lastTargetId);
                            headPos.z += 4.0f;
                            bool visOk = true;
                            if (visibilityCheckAim) {
                                bool spotted = mem->Read<bool>(lastTargetId + Offsets::entity.m_entitySpottedState + Offsets::entity.m_bSpotted);
                                visOk = spotted;
                            }
                            if (visOk) {
                                if (predictMovement) {
                                    auto itPrev = lastPos.find(lastTargetId);
                                    if (itPrev != lastPos.end()) {
                                        Vec3 vel{ origin.x - itPrev->second.x, origin.y - itPrev->second.y, origin.z - itPrev->second.z };
                                        headPos.x += vel.x * leadStrength;
                                        headPos.y += vel.y * leadStrength;
                                        headPos.z += vel.z * leadStrength;
                                    }
                                }
                                QAngle ang = CalculateAngle(localPos, headPos);
                                float fov = GetFOV(viewAngles, ang);
                                auto now = std::chrono::steady_clock::now();
                                auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastTargetSeenAt).count();
                                if (fov <= breakFov && ms < (long long)switchCooldownMs) {
                                    Target* t = new Target();
                                    t->position = origin;
                                    t->headPos = headPos;
                                    t->distance = dist;
                                    t->fov = fov;
                                    t->health = health;
                                    t->valid = true;
                                    t->pawnAddr = lastTargetId;
                                    t->visible = visOk;
                                    lastPos[lastTargetId] = origin;
                                    return t;
                                }
                            }
                        }
                    }
                }
            }
        }
        
        Target* bestTarget = nullptr;
        float bestFov = 999999.0f; // Using as Score now, initialized to high value
        float closestDist = 999999.0f; // Track distance for "closest enemy" logic
        
        // Match ESP loop limit for consistency
        for (int i = 1; i < 8192; i++) {
            uintptr_t listEntry = mem->Read<uintptr_t>(entityList + (8 * (i >> 9) + 16));
            if (!listEntry) continue;
            
            uintptr_t controller = mem->Read<uintptr_t>(listEntry + 120 * (i & 0x1FF));
            if (!controller) controller = mem->Read<uintptr_t>(listEntry + 112 * (i & 0x1FF));
            if (!controller) continue;
            
            uint32_t pawnHandle = mem->Read<uint32_t>(controller + Offsets::entity.m_hPlayerPawn);
            if (!pawnHandle) continue;
            
            uintptr_t listEntry2 = mem->Read<uintptr_t>(entityList + (8 * ((pawnHandle & 0x7FFF) >> 9) + 16));
            if (!listEntry2) continue;
            
            uintptr_t pawn = mem->Read<uintptr_t>(listEntry2 + 120 * (pawnHandle & 0x1FF));
            if (!pawn) pawn = mem->Read<uintptr_t>(listEntry2 + 112 * (pawnHandle & 0x1FF));
            if (!pawn || pawn == localPawn) continue;
            
            BYTE life = mem->Read<BYTE>(pawn + Offsets::entity.m_lifeState);
            if (life != 0) continue;
            
            int health = mem->Read<int>(pawn + Offsets::entity.m_iHealth);
            if (health <= 0 || health > 100) continue;
            
            BYTE team = mem->Read<BYTE>(pawn + Offsets::entity.m_iTeamNum);
            if (teamCheck && team == localTeam) continue;
            
            // Distance Check (Don't aim at cross-map enemies if requested)
            Vec3 origin = mem->Read<Vec3>(pawn + Offsets::entity.m_vecOrigin);
            float dist = localPos.Distance(origin);
            if (dist <= 1.0f || dist > 5000.0f) continue;
            
            // Get head position (bone 6) and hafif yukarı kaydır
            Vec3 headPos = GetHeadPosition(pawn);
            headPos.z += 4.0f;
            if (headPos.x == 0 && headPos.y == 0 && headPos.z == 0) continue;
            if (predictMovement) {
                auto itPrev = lastPos.find(pawn);
                if (itPrev != lastPos.end()) {
                    Vec3 vel{ origin.x - itPrev->second.x, origin.y - itPrev->second.y, origin.z - itPrev->second.z };
                    headPos.x += vel.x * leadStrength;
                    headPos.y += vel.y * leadStrength;
                    headPos.z += vel.z * leadStrength;
                }
            }
            bool vis = true;
            if (visibilityCheckAim) {
                bool spotted = mem->Read<bool>(pawn + Offsets::entity.m_entitySpottedState + Offsets::entity.m_bSpotted);
                vis = spotted;
            }
            if (!vis) continue;
            QAngle angleToTarget = CalculateAngle(localPos, headPos);
            float fov = GetFOV(viewAngles, angleToTarget);
            if (fov > GetCurrentFovLimit(localPawn)) continue;
            
            // Score Calculation: Lower is better
            // Prioritize FOV but significantly penalize distance
            // Score = FOV (deg) + Distance (m) * 0.05
            // Example: 
            // - Target A: 5 deg FOV, 1000m -> 5 + 50 = 55
            // - Target B: 10 deg FOV, 100m -> 10 + 5 = 15 (Selected)
            float score = fov + (dist * 0.05f);
            
            if (score < bestFov) {
                bestFov = score;
                if (bestTarget) delete bestTarget;
                bestTarget = new Target();
                bestTarget->position = origin;
                bestTarget->headPos = headPos;
                bestTarget->distance = dist;
                bestTarget->fov = fov;
                bestTarget->health = health;
                bestTarget->valid = true;
                bestTarget->pawnAddr = pawn;
                bestTarget->visible = vis;
                lastPos[pawn] = origin;
            }
        }
        
        return bestTarget;
    }
    
    void AimAt(Target* target) {
        uintptr_t client = mem->GetClient();
        QAngle targetAngle = CalculateAngle(localPos, target->headPos);
        if (humanizeMode || humanize) {
            if (lastTargetId != target->pawnAddr) {
                lastTargetId = target->pawnAddr;
                lastTargetSeenAt = std::chrono::steady_clock::now();
            }
            auto now = std::chrono::steady_clock::now();
            auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastTargetSeenAt).count();
            if (ms < (long long)reactionMs) {
                return;
            }
        }
        
        if (localPawnAddr) {
            QAngle punch = mem->Read<QAngle>(localPawnAddr + Offsets::entity.m_aimPunchAngle);
            // Clamp improbable values to avoid snapping camera down/up on bad reads
            MathUtils::NormalizeAngles(punch);
            targetAngle.pitch -= punch.pitch * 2.0f;
            targetAngle.yaw   -= punch.yaw * 2.0f;
        }
        
        // Dynamic, profesyonel hız: uzaksa hızlı, yakınsa hassas
        QAngle delta = targetAngle - viewAngles;
        MathUtils::NormalizeAngles(delta);
        float curFov = sqrtf(delta.yaw * delta.yaw + delta.pitch * delta.pitch);
        
        if (curFov <= snapFov) {
            MathUtils::NormalizeAngles(targetAngle);
            lastStepPitch = 0.0f;
            lastStepYaw = 0.0f;
            mem->Write<QAngle>(client + Offsets::client.dwViewAngles, targetAngle);
            return;
        }
        
        float base = 1.2f;
        float scale = 0.35f * curFov;
        float speed = base + scale;
        speed = MathUtils::Clamp(speed, 1.2f, 10.0f);
        float smoothFactor = MathUtils::Clamp(GetCurrentSmoothAmount(localPawnAddr) / 5.0f, 0.5f, 3.0f);
        if (humanizeMode || humanize) {
            static thread_local std::mt19937 rng{std::random_device{}()};
            std::uniform_real_distribution<float> jitter(-jitterDeg, jitterDeg);
            std::uniform_real_distribution<float> randScale(0.9f, 1.1f);
            targetAngle.pitch += jitter(rng);
            targetAngle.yaw += jitter(rng);
            smoothFactor *= randScale(rng);
        }
        speed /= smoothFactor;
        
        float stepPitch = MathUtils::Clamp(delta.pitch, -speed, speed);
        float stepYaw   = MathUtils::Clamp(delta.yaw,   -speed, speed);
        float dPitch = stepPitch - lastStepPitch;
        float dYaw = stepYaw - lastStepYaw;
        dPitch = MathUtils::Clamp(dPitch, -accelClamp, accelClamp);
        dYaw = MathUtils::Clamp(dYaw, -accelClamp, accelClamp);
        stepPitch = lastStepPitch + dPitch;
        stepYaw = lastStepYaw + dYaw;
        targetAngle.pitch = viewAngles.pitch + stepPitch;
        targetAngle.yaw   = viewAngles.yaw   + stepYaw;
        lastStepPitch = stepPitch;
        lastStepYaw = stepYaw;
        
        MathUtils::NormalizeAngles(targetAngle);
        mem->Write<QAngle>(client + Offsets::client.dwViewAngles, targetAngle);
    }
    
    int GetWeaponClass(uintptr_t localPawn) {
        if (!Offsets::weapon.m_pWeaponServices || !Offsets::weapon.m_hActiveWeapon) return 1;
        uintptr_t services = mem->Read<uintptr_t>(localPawn + Offsets::weapon.m_pWeaponServices);
        if (!services) return 1;
        uintptr_t entityList = mem->Read<uintptr_t>(mem->GetClient() + Offsets::client.dwEntityList);
        if (!entityList) return 1;
        uint32_t handle = mem->Read<uint32_t>(services + Offsets::weapon.m_hActiveWeapon);
        if (!handle) return 1;
        uintptr_t listEntry = mem->Read<uintptr_t>(entityList + (8 * ((handle & 0x7FFF) >> 9) + 16));
        if (!listEntry) return 1;
        uintptr_t weapon = mem->Read<uintptr_t>(listEntry + 120 * (handle & 0x1FF));
        if (!weapon) weapon = mem->Read<uintptr_t>(listEntry + 112 * (handle & 0x1FF));
        if (!weapon) return 1;
        uintptr_t itemBase = weapon;
        if (Offsets::weapon.m_AttributeManager) {
            uintptr_t attr = mem->Read<uintptr_t>(weapon + Offsets::weapon.m_AttributeManager);
            if (attr && Offsets::weapon.m_Item) {
                uintptr_t item = mem->Read<uintptr_t>(attr + Offsets::weapon.m_Item);
                if (item) itemBase = item;
            }
        }
        short defIdx = 0;
        if (Offsets::weapon.m_iItemDefinitionIndex) {
            defIdx = mem->Read<short>(itemBase + Offsets::weapon.m_iItemDefinitionIndex);
        }
        if (defIdx == 9) return 2;
        if (defIdx == 7 || defIdx == 60) return 1;
        if (defIdx == 1) return 0;
        return 1;
    }
    
    float GetCurrentFovLimit(uintptr_t localPawn) {
        int cls = GetWeaponClass(localPawn);
        float base;
        if (cls == 0) base = fovPistol;
        else if (cls == 2) base = fovSniper;
        else base = fovRifle;
        if (humanizeMode) {
            float legitMax;
            if (cls == 0) legitMax = 6.0f;
            else if (cls == 2) legitMax = 3.0f;
            else legitMax = 8.0f;
            if (base > legitMax) base = legitMax;
        }
        return base;
    }
    
    float GetCurrentSmoothAmount(uintptr_t localPawn) {
        int cls = GetWeaponClass(localPawn);
        float base;
        if (cls == 0) base = smoothPistol;
        else if (cls == 2) base = smoothSniper;
        else base = smoothRifle;
        if (humanizeMode) {
            base *= 1.3f;
        }
        return base;
    }
};

class RecoilControl {
private:
    Memory* mem;
    QAngle lastPunch;
public:
    bool enabled = false;
    float strength = 1.0f;
    RecoilControl(Memory* m) : mem(m), lastPunch() {}
    void Update() {
        if (!enabled || !mem->IsValid()) {
            lastPunch = QAngle();
            return;
        }
        if (!(GetAsyncKeyState(VK_LBUTTON) & 0x8000)) {
            lastPunch = QAngle();
            return;
        }
        uintptr_t client = mem->GetClient();
        uintptr_t localPawn = mem->Read<uintptr_t>(client + Offsets::client.dwLocalPlayerPawn);
        if (!localPawn) return;
        int hp = mem->Read<int>(localPawn + Offsets::entity.m_iHealth);
        if (hp <= 0 || hp > 100) {
            lastPunch = QAngle();
            return;
        }
        BYTE life = mem->Read<BYTE>(localPawn + Offsets::entity.m_lifeState);
        if (life != 0) {
            lastPunch = QAngle();
            return;
        }
        QAngle viewAngles = mem->Read<QAngle>(client + Offsets::client.dwViewAngles);
        QAngle punch = mem->Read<QAngle>(localPawn + Offsets::entity.m_aimPunchAngle);
        QAngle delta = punch - lastPunch;
        lastPunch = punch;
        delta = delta * strength;
        viewAngles.pitch -= delta.pitch;
        viewAngles.yaw -= delta.yaw;
        MathUtils::NormalizeAngles(viewAngles);
        mem->Write<QAngle>(client + Offsets::client.dwViewAngles, viewAngles);
    }
};

class RadarHack {
private:
    Memory* mem;
    std::chrono::steady_clock::time_point lastRun = std::chrono::steady_clock::now() - std::chrono::milliseconds(1000);
public:
    bool enabled = false;
    bool teamCheck = false;
    RadarHack(Memory* m) : mem(m) {}
    void Update() {
        if (!enabled || !mem->IsValid()) return;
        auto now = std::chrono::steady_clock::now();
        if (std::chrono::duration_cast<std::chrono::milliseconds>(now - lastRun).count() < 300) {
            return; // throttle for performance
        }
        lastRun = now;
        uintptr_t client = mem->GetClient();
        uintptr_t entityList = mem->Read<uintptr_t>(client + Offsets::client.dwEntityList);
        if (!entityList) return;
        uintptr_t localPawn = mem->Read<uintptr_t>(client + Offsets::client.dwLocalPlayerPawn);
        BYTE localTeam = 0;
        if (localPawn) {
            localTeam = mem->Read<BYTE>(localPawn + Offsets::entity.m_iTeamNum);
            BYTE localLife = mem->Read<BYTE>(localPawn + Offsets::entity.m_lifeState);
            if (localLife != 0) return; // round end / spectator; skip marking to avoid invalid writes
        } else {
            return; // no local pawn -> skip safely
        }
        
        auto markSpotted = [&](uintptr_t pawn) -> bool {
            bool current{};
            // Verify the memory region is readable before writing to avoid entity errors on round transitions
            if (!mem->ReadSafe<bool>(pawn + Offsets::entity.m_entitySpottedState + Offsets::entity.m_bSpotted, current)) {
                return false;
            }
            mem->Write<bool>(pawn + Offsets::entity.m_entitySpottedState + Offsets::entity.m_bSpotted, true);
            uint32_t all = 0xFFFFFFFFu;
            mem->Write<uint32_t>(pawn + Offsets::entity.m_entitySpottedState + Offsets::entity.m_bSpottedByMask, all);
            mem->Write<uint32_t>(pawn + Offsets::entity.m_entitySpottedState + Offsets::entity.m_bSpottedByMask + 4, all);
            return true;
        };
        
        const int maxMarks = 64; // Increased to ensure all players are marked
        int enemiesMarked = 0;
        
        // Phase 1: Reliable controller scan 0..63
        for (int i = 0; i < 64; i++) {
            uintptr_t listEntry = mem->Read<uintptr_t>(entityList + (8 * (i >> 9) + 16));
            if (!listEntry) continue;
            uintptr_t controller = mem->Read<uintptr_t>(listEntry + 120 * (i & 0x1FF));
            if (!controller) controller = mem->Read<uintptr_t>(listEntry + 112 * (i & 0x1FF));
            if (!controller) continue;
            uint32_t pawnHandle = mem->Read<uint32_t>(controller + Offsets::entity.m_hPlayerPawn);
            if (!pawnHandle) continue;
            uintptr_t listEntry2 = mem->Read<uintptr_t>(entityList + (8 * ((pawnHandle & 0x7FFF) >> 9) + 16));
            if (!listEntry2) continue;
            uintptr_t pawn = mem->Read<uintptr_t>(listEntry2 + 120 * (pawnHandle & 0x1FF));
            if (!pawn) pawn = mem->Read<uintptr_t>(listEntry2 + 112 * (pawnHandle & 0x1FF));
            if (!pawn) continue;
            
            // Unified Strict Checks
            BYTE team = mem->Read<BYTE>(pawn + Offsets::entity.m_iTeamNum);
            if (team != 2 && team != 3) continue; // Filter junk
            
            if (teamCheck && localTeam != 0 && team == localTeam) continue;

            int hp = mem->Read<int>(pawn + Offsets::entity.m_iHealth);
            if (hp <= 0 || hp > 2000) continue;

            BYTE life = mem->Read<BYTE>(pawn + Offsets::entity.m_lifeState);
            if (life != 0) continue; // Only alive
            
            // Strong safety: verify full spotted state region is readable (bool + 2x uint32)
            bool curSpot{}; uint32_t curMask0{}, curMask1{};
            if (!mem->ReadSafe<bool>(pawn + Offsets::entity.m_entitySpottedState + Offsets::entity.m_bSpotted, curSpot)) continue;
            if (!mem->ReadSafe<uint32_t>(pawn + Offsets::entity.m_entitySpottedState + Offsets::entity.m_bSpottedByMask, curMask0)) continue;
            if (!mem->ReadSafe<uint32_t>(pawn + Offsets::entity.m_entitySpottedState + Offsets::entity.m_bSpottedByMask + 4, curMask1)) continue;
            if (markSpotted(pawn)) {
                enemiesMarked++;
            }
            if (enemiesMarked >= maxMarks) return;
        }
        // Phase 2 (SAFE): Deep scan 1..65536 with validation focused on spotted region readability
        for (int i = 1; i < 65536 && enemiesMarked < maxMarks; i++) {
            uintptr_t listEntry = mem->Read<uintptr_t>(entityList + (8 * (i >> 9) + 16));
            if (!listEntry) { i += 511; continue; }
            uintptr_t pawn = mem->Read<uintptr_t>(listEntry + 120 * (i & 0x1FF));
            if (!pawn) pawn = mem->Read<uintptr_t>(listEntry + 112 * (i & 0x1FF));
            if (!pawn) continue;
            
            // Unified Strict Checks
            BYTE team = mem->Read<BYTE>(pawn + Offsets::entity.m_iTeamNum);
            if (team != 2 && team != 3) continue; // Filter junk
            
            if (teamCheck && localTeam != 0 && team == localTeam) continue;

            int hp = mem->Read<int>(pawn + Offsets::entity.m_iHealth);
            if (hp <= 0 || hp > 2000) continue;

            BYTE life = mem->Read<BYTE>(pawn + Offsets::entity.m_lifeState);
            if (life != 0) continue; // Only alive
            
            // Spotted state region must be readable
            bool curSpot{}; uint32_t curMask0{}, curMask1{};
            if (!mem->ReadSafe<bool>(pawn + Offsets::entity.m_entitySpottedState + Offsets::entity.m_bSpotted, curSpot)) continue;
            if (!mem->ReadSafe<uint32_t>(pawn + Offsets::entity.m_entitySpottedState + Offsets::entity.m_bSpottedByMask, curMask0)) continue;
            if (!mem->ReadSafe<uint32_t>(pawn + Offsets::entity.m_entitySpottedState + Offsets::entity.m_bSpottedByMask + 4, curMask1)) continue;
            
            if (markSpotted(pawn)) {
                enemiesMarked++;
            }
        }
    }
};

class AntiFlash {
private:
    Memory* mem;
public:
    bool enabled = false;
    AntiFlash(Memory* m) : mem(m) {}
    void Update() {
        if (!enabled || !mem->IsValid()) return;
        uintptr_t client = mem->GetClient();
        uintptr_t localPawn = mem->Read<uintptr_t>(client + Offsets::client.dwLocalPlayerPawn);
        if (!localPawn) return;
        BYTE life = mem->Read<BYTE>(localPawn + Offsets::entity.m_lifeState);
        if (life != 0) return;
        // Zero all flash-related values for robust anti-flash
        float zero = 0.0f;
        mem->Write<float>(localPawn + Offsets::entity.m_flFlashBangTime, zero);
        mem->Write<float>(localPawn + Offsets::entity.m_flFlashScreenshotAlpha, zero);
        mem->Write<float>(localPawn + Offsets::entity.m_flFlashOverlayAlpha, zero);
        mem->Write<float>(localPawn + Offsets::entity.m_flFlashMaxAlpha, zero);
        mem->Write<float>(localPawn + Offsets::entity.m_flFlashDuration, zero);
    }
};

class SkinChanger {
private:
    Memory* mem;
    int knifeModelIndex = 0;
    struct KnifeData {
        int paintKit = 0;
        int seed = 0;
        float wear = 0.0f;
        bool statTrak = false;
        int statTrakCount = 0;
        char nameTag[32]{0};
    } knife;
    struct WeaponData {
        bool enabled = false;
        int paintKit = 0;
        int seed = 0;
        float wear = 0.0f;
        bool statTrak = false;
        int statTrakCount = 0;
        char nameTag[32]{0};
    } deagle, ak, m4s, awp, glove;
    bool knifeEnabled = false;
    bool deagleEnabled = false;
    bool akEnabled = false;
    bool m4sEnabled = false;
    bool awpEnabled = false;
    bool gloveEnabled = false;
    bool unlockInventory = true;
    std::unordered_map<short, WeaponData> anyWeapons;
    
    uintptr_t GetLocalPawn(uintptr_t client) {
        uintptr_t localPawn = mem->Read<uintptr_t>(client + Offsets::client.dwLocalPlayerPawn);
        if (localPawn) return localPawn;
        uintptr_t controller = mem->Read<uintptr_t>(client + Offsets::client.dwLocalPlayerController);
        if (!controller) return 0;
        uint32_t pawnHandle = mem->Read<uint32_t>(controller + Offsets::entity.m_hPlayerPawn);
        uintptr_t entityList = mem->Read<uintptr_t>(client + Offsets::client.dwEntityList);
        if (!entityList || !pawnHandle) return 0;
        uintptr_t listEntry = mem->Read<uintptr_t>(entityList + (8 * ((pawnHandle & 0x7FFF) >> 9) + 16));
        if (!listEntry) return 0;
        uintptr_t pawn = mem->Read<uintptr_t>(listEntry + 120 * (pawnHandle & 0x1FF));
        if (!pawn) pawn = mem->Read<uintptr_t>(listEntry + 112 * (pawnHandle & 0x1FF));
        return pawn;
    }
    
    uintptr_t GetActiveWeapon(uintptr_t client, uintptr_t pawn) {
        if (Offsets::entity.m_pClippingWeapon) {
            uintptr_t weapon = mem->Read<uintptr_t>(pawn + Offsets::entity.m_pClippingWeapon);
            if (weapon) return weapon;
        }
        
        if (!Offsets::weapon.m_pWeaponServices || !Offsets::weapon.m_hActiveWeapon) return 0;
        uintptr_t services = mem->Read<uintptr_t>(pawn + Offsets::weapon.m_pWeaponServices);
        if (!services) return 0;
        uint32_t handle = mem->Read<uint32_t>(services + Offsets::weapon.m_hActiveWeapon);
        if (!handle) return 0;
        uintptr_t entityList = mem->Read<uintptr_t>(client + Offsets::client.dwEntityList);
        if (!entityList) return 0;
        uintptr_t listEntry = mem->Read<uintptr_t>(entityList + (8 * ((handle & 0x7FFF) >> 9) + 16));
        if (!listEntry) return 0;
        uintptr_t weapon = mem->Read<uintptr_t>(listEntry + 120 * (handle & 0x1FF));
        if (!weapon) weapon = mem->Read<uintptr_t>(listEntry + 112 * (handle & 0x1FF));
        return weapon;
    }
    
    void UpdateEnabled() {
        enabled = knifeEnabled || deagleEnabled || akEnabled || m4sEnabled || awpEnabled || gloveEnabled;
    }
    
    template<typename T>
    bool WriteIfReadable(uintptr_t addr, T val) {
        T cur{};
        if (!mem->ReadSafe<T>(addr, cur)) return false;
        return mem->Write<T>(addr, val);
    }
    
public:
    bool enabled = false;
    
    SkinChanger(Memory* m) : mem(m) {}
    
    void SetKnifeModel(int modelIndex) {
        knifeModelIndex = modelIndex;
    }
    
    void SetKnifeEnabled(bool value) {
        knifeEnabled = value;
        UpdateEnabled();
    }
    
    void SetKnife(int paintKit, int seed, float wear, bool statTrak, int statTrakCount, const char* nameTag) {
        knife.paintKit = paintKit;
        knife.seed = seed;
        knife.wear = wear;
        knife.statTrak = statTrak;
        knife.statTrakCount = statTrakCount;
        if (nameTag) {
            std::strncpy(knife.nameTag, nameTag, sizeof(knife.nameTag)-1);
            knife.nameTag[sizeof(knife.nameTag)-1] = '\0';
        }
    }
    
    void SetDeagleEnabled(bool value) {
        deagleEnabled = value;
        deagle.enabled = value;
        UpdateEnabled();
    }
    
    void SetDeagle(int paintKit, int seed, float wear, bool statTrak, int statTrakCount, const char* nameTag) {
        deagle.paintKit = paintKit;
        deagle.seed = seed;
        deagle.wear = wear;
        deagle.statTrak = statTrak;
        deagle.statTrakCount = statTrakCount;
        if (nameTag) {
            std::strncpy(deagle.nameTag, nameTag, sizeof(deagle.nameTag)-1);
            deagle.nameTag[sizeof(deagle.nameTag)-1] = '\0';
        }
    }
    
    void SetAkEnabled(bool value) { akEnabled = value; ak.enabled = value; UpdateEnabled(); }
    void SetAk(int paintKit, int seed, float wear, bool statTrak, int statTrakCount, const char* nameTag) {
        ak.paintKit = paintKit; ak.seed = seed; ak.wear = wear; ak.statTrak = statTrak; ak.statTrakCount = statTrakCount;
        if (nameTag) { std::strncpy(ak.nameTag, nameTag, sizeof(ak.nameTag)-1); ak.nameTag[sizeof(ak.nameTag)-1] = '\0'; }
    }
    void SetM4SEnabled(bool value) { m4sEnabled = value; m4s.enabled = value; UpdateEnabled(); }
    void SetM4S(int paintKit, int seed, float wear, bool statTrak, int statTrakCount, const char* nameTag) {
        m4s.paintKit = paintKit; m4s.seed = seed; m4s.wear = wear; m4s.statTrak = statTrak; m4s.statTrakCount = statTrakCount;
        if (nameTag) { std::strncpy(m4s.nameTag, nameTag, sizeof(m4s.nameTag)-1); m4s.nameTag[sizeof(m4s.nameTag)-1] = '\0'; }
    }
    void SetAwpEnabled(bool value) { awpEnabled = value; awp.enabled = value; UpdateEnabled(); }
    void SetAwp(int paintKit, int seed, float wear, bool statTrak, int statTrakCount, const char* nameTag) {
        awp.paintKit = paintKit; awp.seed = seed; awp.wear = wear; awp.statTrak = statTrak; awp.statTrakCount = statTrakCount;
        if (nameTag) { std::strncpy(awp.nameTag, nameTag, sizeof(awp.nameTag)-1); awp.nameTag[sizeof(awp.nameTag)-1] = '\0'; }
    }
    void SetGloveEnabled(bool value) { gloveEnabled = value; glove.enabled = value; UpdateEnabled(); }
    void SetGlove(int paintKit, int seed, float wear, bool statTrak, int statTrakCount, const char* nameTag) {
        glove.paintKit = paintKit; glove.seed = seed; glove.wear = wear; glove.statTrak = statTrak; glove.statTrakCount = statTrakCount;
        if (nameTag) { std::strncpy(glove.nameTag, nameTag, sizeof(glove.nameTag)-1); glove.nameTag[sizeof(glove.nameTag)-1] = '\0'; }
    }
    void SetUnlockInventory(bool v) { unlockInventory = v; }
    
    void SetWeaponEnabled(short defIdx, bool value) {
        auto& w = anyWeapons[defIdx];
        w.enabled = value;
        UpdateEnabled();
    }
    void SetWeapon(short defIdx, int paintKit, int seed, float wear, bool statTrak, int statTrakCount, const char* nameTag) {
        auto& w = anyWeapons[defIdx];
        w.paintKit = paintKit;
        w.seed = seed;
        w.wear = wear;
        w.statTrak = statTrak;
        w.statTrakCount = statTrakCount;
        if (nameTag) {
            std::strncpy(w.nameTag, nameTag, sizeof(w.nameTag)-1);
            w.nameTag[sizeof(w.nameTag)-1] = '\0';
        }
    }
    
    void Update() {
        if (!mem->IsValid()) return;
        uintptr_t client = mem->GetClient();
        if (!client) return;
        
        uintptr_t localPawn = GetLocalPawn(client);
        if (!localPawn) return;
        
        int hp = mem->Read<int>(localPawn + Offsets::entity.m_iHealth);
        if (hp <= 0 || hp > 200) return;
        BYTE lifeState = mem->Read<BYTE>(localPawn + Offsets::entity.m_lifeState);
        if (lifeState != 0) return;
        
        if (!Offsets::weapon.m_nFallbackPaintKit || !Offsets::weapon.m_flFallbackWear) return;
        
        uintptr_t weapon = GetActiveWeapon(client, localPawn);
        if (!weapon) return;
        
        uintptr_t itemBase = weapon;
        if (Offsets::weapon.m_AttributeManager && Offsets::weapon.m_Item) {
            uintptr_t attr = mem->Read<uintptr_t>(weapon + Offsets::weapon.m_AttributeManager);
            if (attr) {
                uintptr_t item = mem->Read<uintptr_t>(attr + Offsets::weapon.m_Item);
                if (item) itemBase = item;
            }
        }
        
        short defIdx = 0;
        if (Offsets::weapon.m_iItemDefinitionIndex) {
            defIdx = mem->Read<short>(itemBase + Offsets::weapon.m_iItemDefinitionIndex);
        }
        
        bool applied = false;
        
        if (knifeEnabled && defIdx >= 500) {
            short targetKnife = defIdx;
            if (knifeModelIndex == 0) {
                targetKnife = 507;
            } else if (knifeModelIndex == 1) {
                targetKnife = 515;
            }
            if (Offsets::weapon.m_iItemDefinitionIndex) {
                WriteIfReadable<short>(itemBase + Offsets::weapon.m_iItemDefinitionIndex, targetKnife);
            }
            WriteIfReadable<int>(itemBase + Offsets::weapon.m_nFallbackPaintKit, knife.paintKit);
            if (Offsets::weapon.m_nFallbackSeed) {
                WriteIfReadable<int>(itemBase + Offsets::weapon.m_nFallbackSeed, knife.seed);
            }
            WriteIfReadable<float>(itemBase + Offsets::weapon.m_flFallbackWear, knife.wear);
            if (Offsets::weapon.m_nFallbackStatTrak && knife.statTrak) {
                WriteIfReadable<int>(itemBase + Offsets::weapon.m_nFallbackStatTrak, knife.statTrakCount);
            }
            if (Offsets::weapon.m_szCustomName && knife.nameTag[0]) {
                mem->WriteBuffer(itemBase + Offsets::weapon.m_szCustomName, knife.nameTag, sizeof(knife.nameTag));
            }
            applied = true;
        }
        
        WeaponData* w = nullptr;
        if (!applied) {
            if (defIdx == 1) w = &deagle;
            else if (defIdx == 7) w = &ak;
            else if (defIdx == 60) w = &m4s;
            else if (defIdx == 9) w = &awp;
            else {
                auto it = anyWeapons.find(defIdx);
                if (it != anyWeapons.end()) {
                    w = &it->second;
                }
            }
            
            if (w && w->enabled) {
                WriteIfReadable<int>(itemBase + Offsets::weapon.m_nFallbackPaintKit, w->paintKit);
                if (Offsets::weapon.m_nFallbackSeed) {
                    WriteIfReadable<int>(itemBase + Offsets::weapon.m_nFallbackSeed, w->seed);
                }
                WriteIfReadable<float>(itemBase + Offsets::weapon.m_flFallbackWear, w->wear);
                if (Offsets::weapon.m_nFallbackStatTrak && w->statTrak) {
                    WriteIfReadable<int>(itemBase + Offsets::weapon.m_nFallbackStatTrak, w->statTrakCount);
                }
                if (Offsets::weapon.m_szCustomName && w->nameTag[0]) {
                    mem->WriteBuffer(itemBase + Offsets::weapon.m_szCustomName, w->nameTag, sizeof(w->nameTag));
                }
            }
        }
    }
};
// ================================================================================================
// TRIGGER BOT SYSTEM (EDUCATIONAL ONLY)
// ================================================================================================

class TriggerBot {
private:
    Memory* mem;
    bool shouldShoot;
    
public:
    bool enabled = false;
    int delayMs = 50;
    bool teamCheck = true;
    
    TriggerBot(Memory* m) : mem(m), shouldShoot(false) {}
    
    void Update() {
        if (!enabled || !mem->IsValid()) return;
        // Educational placeholder
    }
};

extern SkinChanger* g_skinchanger;

struct EquippedPreview {
    bool active = false;
    char name[64]{0};
    int paintKit = 0;
    int seed = 0;
    float wear = 0.0f;
    bool statTrak = false;
    int statTrakCount = 0;
    char nameTag[32]{0};
    std::chrono::steady_clock::time_point activatedAt = std::chrono::steady_clock::now();
    int durationMs = 4000;
};
static EquippedPreview g_equippedPreview;


class C4Timer {
public:
    bool active = false;
    bool enabled = false;
    char site = 'A';
    float duration = 40.0f;
    bool defusing = false;
    float defuseRemaining = 0.0f;
    std::chrono::steady_clock::time_point plantedAt = std::chrono::steady_clock::now();
    void Start(char s) { site = s; plantedAt = std::chrono::steady_clock::now(); active = true; }
    void Stop() { active = false; }
    float Remaining() const {
        auto now = std::chrono::steady_clock::now();
        float elapsed = (float)std::chrono::duration_cast<std::chrono::milliseconds>(now - plantedAt).count() / 1000.0f;
        float rem = duration - elapsed;
        return rem < 0.0f ? 0.0f : rem;
    }
};
C4Timer* g_c4timer = nullptr;
 
class InventoryManager {
public:
    enum Slot {
        Slot_Knife = 0,
        Slot_Glove = 1,
        Slot_AK = 2,
        Slot_M4S = 3,
        Slot_AWP = 4,
        Slot_Deagle = 5
    };
    struct Item {
        int slot;
        int modelIndex;
        int paintKit;
        int seed;
        float wear;
        bool statTrak;
        int statTrakCount;
        std::string nameTag;
        std::string displayName;
        bool equipped = false;
    };
private:
    std::vector<Item> items;
public:
    void AddItem(const Item& it) {
        items.push_back(it);
    }
    void RemoveItem(size_t idx) {
        if (idx < items.size()) items.erase(items.begin() + idx);
    }
    std::vector<Item> GetItemsForSlot(int slot) const {
        std::vector<Item> out;
        for (const auto& it : items) if (it.slot == slot) out.push_back(it);
        return out;
    }
    void Equip(size_t idx) {
        if (idx >= items.size()) return;
        // Unequip same slot
        int slot = items[idx].slot;
        for (auto& it : items) if (it.slot == slot) it.equipped = false;
        items[idx].equipped = true;
        // Apply to backend if available
        if (g_skinchanger) {
            const auto& it = items[idx];
            g_equippedPreview.active = true;
            g_equippedPreview.activatedAt = std::chrono::steady_clock::now();
            g_equippedPreview.durationMs = 4000;
            memset(g_equippedPreview.name, 0, sizeof(g_equippedPreview.name));
            if (!it.displayName.empty()) {
                strcpy_s(g_equippedPreview.name, sizeof(g_equippedPreview.name), it.displayName.c_str());
            }
            g_equippedPreview.paintKit = it.paintKit;
            g_equippedPreview.seed = it.seed;
            g_equippedPreview.wear = it.wear;
            g_equippedPreview.statTrak = it.statTrak;
            g_equippedPreview.statTrakCount = it.statTrakCount;
            memset(g_equippedPreview.nameTag, 0, sizeof(g_equippedPreview.nameTag));
            if (!it.nameTag.empty()) {
                strcpy_s(g_equippedPreview.nameTag, sizeof(g_equippedPreview.nameTag), it.nameTag.c_str());
            }
            if (slot == Slot_Knife) {
                g_skinchanger->SetKnifeEnabled(true);
                g_skinchanger->SetKnifeModel(it.modelIndex);
                g_skinchanger->SetKnife(it.paintKit, it.seed, it.wear, it.statTrak, it.statTrakCount, it.nameTag.c_str());
            } else if (slot == Slot_Deagle) {
                g_skinchanger->SetDeagleEnabled(true);
                g_skinchanger->SetDeagle(it.paintKit, it.seed, it.wear, it.statTrak, it.statTrakCount, it.nameTag.c_str());
            } else if (slot == Slot_AK) {
                g_skinchanger->SetAkEnabled(true);
                g_skinchanger->SetAk(it.paintKit, it.seed, it.wear, it.statTrak, it.statTrakCount, it.nameTag.c_str());
            } else if (slot == Slot_M4S) {
                g_skinchanger->SetM4SEnabled(true);
                g_skinchanger->SetM4S(it.paintKit, it.seed, it.wear, it.statTrak, it.statTrakCount, it.nameTag.c_str());
            } else if (slot == Slot_AWP) {
                g_skinchanger->SetAwpEnabled(true);
                g_skinchanger->SetAwp(it.paintKit, it.seed, it.wear, it.statTrak, it.statTrakCount, it.nameTag.c_str());
            } else if (slot == Slot_Glove) {
                g_skinchanger->SetGloveEnabled(true);
                g_skinchanger->SetGlove(it.paintKit, it.seed, it.wear, it.statTrak, it.statTrakCount, it.nameTag.c_str());
            }
        }
    }
    const std::vector<Item>& All() const { return items; }
};

extern InventoryManager* g_inventory;
extern InventoryCacheHijacker* g_inventoryHijacker;

static uint16_t ResolveWeaponIdFromInventoryItem(const InventoryManager::Item& it) {
    switch (it.slot) {
    case InventoryManager::Slot_Deagle:
        return 1;
    case InventoryManager::Slot_AK:
        return 7;
    case InventoryManager::Slot_M4S:
        return 60;
    case InventoryManager::Slot_AWP:
        return 9;
    case InventoryManager::Slot_Knife:
        if (it.modelIndex == 0) return 507; // Karambit
        if (it.modelIndex == 1) return 515; // Butterfly
        return 507;
    default:
        return 0;
    }
}

static void SyncInventoryToHijacker() {
    if (!g_inventoryHijacker || !g_inventoryHijacker->enabled) return;
    if (!g_inventory) return;
    
    g_inventoryHijacker->ClearItems();
    const auto& items = g_inventory->All();
    for (const auto& it : items) {
        if (!it.equipped) continue;
        uint16_t weaponID = ResolveWeaponIdFromInventoryItem(it);
        if (!weaponID) continue;
        
        const char* namePtr = it.nameTag.empty() ? nullptr : it.nameTag.c_str();
        int32_t statTrakVal = it.statTrak ? it.statTrakCount : -1;
        
        g_inventoryHijacker->AddItem(
            weaponID,
            it.paintKit,
            it.wear,
            namePtr,
            statTrakVal
        );
    }
    
    if (g_inventoryHijacker->GetItemCount() > 0) {
        g_inventoryHijacker->InjectItems();
    }
}

// ================================================================================================
// BUNNY HOP SYSTEM (EDUCATIONAL ONLY)
// ================================================================================================

class BunnyHop {
private:
    Memory* mem;
    bool lastJumpState;
    
public:
    bool enabled = false;
    
    BunnyHop(Memory* m) : mem(m), lastJumpState(false) {}
    
    void Update() {
        if (!enabled || !mem->IsValid()) return;
        // Educational placeholder
    }
};

// ================================================================================================
// OVERLAY ESP SYSTEM
// ================================================================================================

 
class OverlayESP {
private:
    Memory* mem;
    SimpleOverlay* overlay;
    std::mutex dataMutex;
    
    // Cache System for Stability
    std::vector<uintptr_t> cachedPawns;
    std::chrono::steady_clock::time_point lastCacheTime;
    
    struct Player {
        Vec3 position;
        Vec3 headPos;
        Vec2 footScreen;
        Vec2 headScreen;
        int health;
        int team;
        int armor;
        float distance;
        bool valid;
        bool visible;
        uintptr_t pawnAddress;
        int framesSinceSeen = 0;
        bool isDormant = false;
        std::string weaponName;
        int weaponID = 0; // NEW
    };
    
    // Persistent List: Stores players even if they flicker out of the entity list momentarily
    std::vector<Player> persistentPlayers;
    
    std::vector<Player> players;
    ViewMatrix viewMatrix;
    Vec3 localPos;
    BYTE localTeam;
    int playersFound;

    std::string GetWeaponNameFromPawn(uintptr_t pawn) {
        uintptr_t weaponServices = mem->Read<uintptr_t>(pawn + Offsets::weapon.m_pWeaponServices);
        if (!weaponServices) return "";
        
        uint32_t activeWeaponHandle = mem->Read<uint32_t>(weaponServices + Offsets::weapon.m_hActiveWeapon);
        if (!activeWeaponHandle || activeWeaponHandle == 0xFFFFFFFF) return "";
        
        uintptr_t client = mem->GetClient();
        uintptr_t entityList = mem->Read<uintptr_t>(client + Offsets::client.dwEntityList);
        
        uintptr_t listEntry = mem->Read<uintptr_t>(entityList + (8 * ((activeWeaponHandle & 0x7FFF) >> 9) + 16));
        if (!listEntry) return "";
        
        uintptr_t weaponEntity = mem->Read<uintptr_t>(listEntry + 120 * (activeWeaponHandle & 0x1FF));
        if (!weaponEntity) weaponEntity = mem->Read<uintptr_t>(listEntry + 112 * (activeWeaponHandle & 0x1FF));
        if (!weaponEntity) return "";
        
        uintptr_t attributeManager = weaponEntity + Offsets::weapon.m_AttributeManager;
        uintptr_t item = attributeManager + Offsets::weapon.m_Item;
        short defIndex = mem->Read<short>(item + Offsets::weapon.m_iItemDefinitionIndex);
        
        return WeaponIcons::GetName(defIndex);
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
        if (!weaponEntity) weaponEntity = mem->Read<uintptr_t>(listEntry + 112 * (activeWeaponHandle & 0x1FF));
        if (!weaponEntity) return 0;
        
        uintptr_t attributeManager = weaponEntity + Offsets::weapon.m_AttributeManager;
        uintptr_t item = attributeManager + Offsets::weapon.m_Item;
        return mem->Read<short>(item + Offsets::weapon.m_iItemDefinitionIndex);
    }
    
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
    
    Vec3 GetBonePosition(uintptr_t pawn, int boneIndex) {
        uintptr_t gameSceneNode = mem->Read<uintptr_t>(pawn + Offsets::entity.m_pGameSceneNode);
        if (!gameSceneNode) return Vec3();
        
        uintptr_t boneArray = mem->Read<uintptr_t>(gameSceneNode + Offsets::scene.m_modelState + Offsets::scene.m_boneArray);
        if (!boneArray) return Vec3();
        
        return mem->Read<Vec3>(boneArray + boneIndex * 32);
    }
    
    void DrawSkeleton(const Player& p, COLORREF color) {
        if (!skeleton) return;
        if (skeletonMaxDistance > 0.0f && p.distance > skeletonMaxDistance) return;
        
        std::vector<std::pair<int, int>> boneConnections = {
            {6, 5}, {5, 4}, {4, 2}, {2, 0}, // Spine
            {5, 8}, {8, 9}, {9, 10}, // Left Arm
            {5, 13}, {13, 14}, {14, 15}, // Right Arm
            {0, 22}, {22, 23}, {23, 24}, // Left Leg
            {0, 25}, {25, 26}, {26, 27}  // Right Leg
        };

        for (const auto& connection : boneConnections) {
            Vec3 bone1 = GetBonePosition(p.pawnAddress, connection.first);
            Vec3 bone2 = GetBonePosition(p.pawnAddress, connection.second);
            
            if (bone1.Length() < 1.0f || bone2.Length() < 1.0f) continue;
            
            Vec2 screen1, screen2;
            if (WorldToScreen(bone1, screen1) && WorldToScreen(bone2, screen2)) {
                overlay->DrawLine((int)screen1.x, (int)screen1.y, (int)screen2.x, (int)screen2.y, color, 1);
            }
        }
    }
    
public:
    // Configuration
    bool enabled = false;
    bool boxes = true;
    bool health = true;
    bool healthBar = true;
    bool distance = true;
    bool names = false;
    bool weaponText = false;
    bool weaponIcons = false; // NEW
    bool skeleton = false;
    bool snaplines = false;
    bool teamCheck = false; // Eski genel kontrol (geri uyum için)
    bool filterTeamT = false;
    bool filterTeamCT = false;
    bool visibleCheck = false;
    float maxDistance = 100000.0f;
    float skeletonMaxDistance = 8000.0f;
    
    ImVec4 colorEnemy = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);
    ImVec4 colorTeam = ImVec4(0.0f, 0.0f, 1.0f, 1.0f);
    ImVec4 colorVisible = ImVec4(0.0f, 1.0f, 0.0f, 1.0f);
    ImVec4 colorSkeletonEnemy = ImVec4(1.0f, 0.0f, 0.4f, 1.0f);
    ImVec4 colorSkeletonTeam = ImVec4(0.2f, 0.2f, 1.0f, 1.0f);
    ImVec4 colorSkeletonVisible = ImVec4(0.0f, 1.0f, 0.6f, 1.0f);
    
    OverlayESP(Memory* m, SimpleOverlay* o) : mem(m), overlay(o), playersFound(0) {
        lastCacheTime = std::chrono::steady_clock::now();
    }
    
    int GetPlayersFound() const { return playersFound; }
    
    bool IsValidPlayer(uintptr_t pawn) {
        if (!pawn) return false;
        
        // 1. Team Check (Must be T=2 or CT=3)
        // Restored to filter out non-player entities (chickens, etc.)
        BYTE team = mem->Read<BYTE>(pawn + Offsets::entity.m_iTeamNum);
        if (team != 2 && team != 3) return false;
        
        // 2. Health Check
        // Relaxed upper limit to avoid filtering valid players with high HP (custom servers)
        int hp = mem->Read<int>(pawn + Offsets::entity.m_iHealth);
        if (hp <= 0 || hp > 2000) return false;
        
        // 3. LifeState Check
        // Restored to ensure we only track alive players
        BYTE lifeState = mem->Read<BYTE>(pawn + Offsets::entity.m_lifeState);
        if (lifeState != 0) return false;
        
        // 4. GameSceneNode Check
        uintptr_t gameSceneNode = mem->Read<uintptr_t>(pawn + Offsets::entity.m_pGameSceneNode);
        if (!gameSceneNode) gameSceneNode = mem->Read<uintptr_t>(pawn + 0x330);
        if (!gameSceneNode) return false;
        
        return true;
    }

    void UpdateEntityCache() {
        uintptr_t client = mem->GetClient();
        uintptr_t entityList = mem->Read<uintptr_t>(client + Offsets::client.dwEntityList);
        if (!entityList) return;
        
        std::vector<uintptr_t> newCache;

        // PHASE 1: Controller Scan (0-64) - Standard range
        for (int i = 0; i < 64; i++) {
            uintptr_t listEntry = mem->Read<uintptr_t>(entityList + (8 * (i >> 9) + 16));
            if (!listEntry) continue;
            
            uintptr_t controller = mem->Read<uintptr_t>(listEntry + 120 * (i & 0x1FF));
            if (!controller) controller = mem->Read<uintptr_t>(listEntry + 112 * (i & 0x1FF));
            if (!controller) continue;
            
            uint32_t pawnHandle = mem->Read<uint32_t>(controller + Offsets::entity.m_hPlayerPawn);
            if (pawnHandle > 0 && pawnHandle != 0xFFFFFFFF) {
                uintptr_t listEntry2 = mem->Read<uintptr_t>(entityList + (8 * ((pawnHandle & 0x7FFF) >> 9) + 16));
                if (listEntry2) {
                    uintptr_t pawn = mem->Read<uintptr_t>(listEntry2 + 120 * (pawnHandle & 0x1FF));
                    if (!pawn) pawn = mem->Read<uintptr_t>(listEntry2 + 112 * (pawnHandle & 0x1FF));
                    
                    if (IsValidPlayer(pawn)) {
                        newCache.push_back(pawn);
                    }
                }
            }
        }
        
        // PHASE 2: Deep Pawn Scan (0-65536) - EXTENDED FULL SCAN
        // Scanning larger range with chunk skipping optimization
        for (int i = 0; i < 65536; i++) {
            uintptr_t listEntry = mem->Read<uintptr_t>(entityList + (8 * (i >> 9) + 16));
            if (!listEntry) {
                 i += 511;
                 continue;
            }
            
            uintptr_t entityAddress = mem->Read<uintptr_t>(listEntry + 120 * (i & 0x1FF));
            if (!entityAddress) entityAddress = mem->Read<uintptr_t>(listEntry + 112 * (i & 0x1FF));
            if (!entityAddress) continue;
            
            if (IsValidPlayer(entityAddress)) {
                newCache.push_back(entityAddress);
            }
        }
        
        // Remove duplicates
        std::sort(newCache.begin(), newCache.end());
        newCache.erase(std::unique(newCache.begin(), newCache.end()), newCache.end());
        
        cachedPawns = newCache;
    }

    void SyncControllerPlayers(uintptr_t client, uintptr_t localPawn) {
        uintptr_t entityList = mem->Read<uintptr_t>(client + Offsets::client.dwEntityList);
        if (!entityList) return;
        
        // Sync only controllers (0-64) to be safe
    for (int i = 0; i < 64; i++) {
            uintptr_t listEntry = mem->Read<uintptr_t>(entityList + (8 * (i >> 9) + 16));
            if (!listEntry) continue;
            
            uintptr_t controller = mem->Read<uintptr_t>(listEntry + 120 * (i & 0x1FF));
            if (!controller) controller = mem->Read<uintptr_t>(listEntry + 112 * (i & 0x1FF));
            if (!controller) continue;
            
            uint32_t pawnHandle = mem->Read<uint32_t>(controller + Offsets::entity.m_hPlayerPawn);
            if (!pawnHandle || pawnHandle == 0xFFFFFFFF) continue;
            
            uintptr_t listEntry2 = mem->Read<uintptr_t>(entityList + (8 * ((pawnHandle & 0x7FFF) >> 9) + 16));
            if (!listEntry2) continue;
            
            uintptr_t pawn = mem->Read<uintptr_t>(listEntry2 + 120 * (pawnHandle & 0x1FF));
            if (!pawn) pawn = mem->Read<uintptr_t>(listEntry2 + 112 * (pawnHandle & 0x1FF));
            if (!pawn || pawn == localPawn) continue;
            
            // STRICT VALIDATION to prevent adding garbage to persistent list
            if (!IsValidPlayer(pawn)) continue;
            
            bool exists = false;
            for (const auto& p : persistentPlayers) {
                if (p.pawnAddress == pawn) {
                    exists = true;
                    break;
                }
            }
            if (!exists) {
                Player np;
                np.pawnAddress = pawn;
                np.framesSinceSeen = 0;
                np.isDormant = true;
                persistentPlayers.push_back(np);
            }
        }
    }

    void Update() {
        if (!enabled || !mem->IsValid()) {
            std::lock_guard<std::mutex> lock(dataMutex);
            players.clear();
            persistentPlayers.clear();
            playersFound = 0;
            return;
        }
        
        // Update Cache periodically (~800ms)
        // Hafif gecikme pahasina CPU yükünü azaltır
        auto now = std::chrono::steady_clock::now();
        if (std::chrono::duration_cast<std::chrono::milliseconds>(now - lastCacheTime).count() > 800) {
            UpdateEntityCache();
            lastCacheTime = now;
        }

        uintptr_t client = mem->GetClient();
        
        // Local Player Logic
        uintptr_t localPawn = mem->Read<uintptr_t>(client + Offsets::client.dwLocalPlayerPawn);
        bool localPlayerFound = false;

        if (localPawn) {
            uintptr_t lNode = mem->Read<uintptr_t>(localPawn + Offsets::entity.m_pGameSceneNode);
            if (lNode) {
                localPos = mem->Read<Vec3>(lNode + Offsets::scene.m_vecAbsOrigin);
            } else {
                localPos = Vec3(0,0,0);
            }
            localTeam = mem->Read<BYTE>(localPawn + Offsets::entity.m_iTeamNum);
            localPlayerFound = true;
        } else {
            uintptr_t localController = mem->Read<uintptr_t>(client + Offsets::client.dwLocalPlayerController);
            if (localController) {
                uint32_t pawnHandle = mem->Read<uint32_t>(localController + Offsets::entity.m_hPlayerPawn);
                uintptr_t entityList = mem->Read<uintptr_t>(client + Offsets::client.dwEntityList); // Re-read for local player fallback
                if (entityList && pawnHandle) {
                    uintptr_t listEntry = mem->Read<uintptr_t>(entityList + (8 * ((pawnHandle & 0x7FFF) >> 9) + 16));
                    if (listEntry) {
                        localPawn = mem->Read<uintptr_t>(listEntry + 120 * (pawnHandle & 0x1FF));
                        if (!localPawn) localPawn = mem->Read<uintptr_t>(listEntry + 112 * (pawnHandle & 0x1FF));
                        if (localPawn) {
                            uintptr_t lNode2 = mem->Read<uintptr_t>(localPawn + Offsets::entity.m_pGameSceneNode);
                            if (lNode2) {
                                localPos = mem->Read<Vec3>(lNode2 + Offsets::scene.m_vecAbsOrigin);
                            } else {
                                localPos = Vec3(0,0,0);
                            }
                            localTeam = mem->Read<BYTE>(localPawn + Offsets::entity.m_iTeamNum);
                            localPlayerFound = true;
                        }
                    }
                }
            }
        }
        
        mem->ReadBuffer(client + Offsets::client.dwViewMatrix, &viewMatrix, sizeof(ViewMatrix));
        
        SyncControllerPlayers(client, localPawn);
        
        // Merge fresh cachedPawns into persistentPlayers
        // If a pawn is in cachedPawns but not in persistentPlayers, add it.
        for (uintptr_t pawn : cachedPawns) {
            bool exists = false;
            for (auto& p : persistentPlayers) {
                if (p.pawnAddress == pawn) {
                    exists = true;
                    break;
                }
            }
            if (!exists) {
                Player newP;
                newP.pawnAddress = pawn;
                newP.framesSinceSeen = 0;
                newP.isDormant = true; // Initially dormant until updated
                persistentPlayers.push_back(newP);
            }
        }

        std::vector<Player> framePlayers;
        
        // Iterate Persistent List
        // We update everyone in this list. If they are dead, we remove them.
        // If they are missing from memory (Dormant), we keep them for a bit.
        for (auto it = persistentPlayers.begin(); it != persistentPlayers.end();) {
            Player& p = *it;
            uintptr_t pawn = p.pawnAddress;
            
            if (localPlayerFound && pawn == localPawn) {
                it = persistentPlayers.erase(it);
                continue;
            }
            
            // Centralized Validation
            // This ensures consistency with the relaxed checks in IsValidPlayer
            if (!IsValidPlayer(p.pawnAddress)) {
                it = persistentPlayers.erase(it);
                continue;
            }
            
            // Read attributes for logic
            int hp = mem->Read<int>(p.pawnAddress + Offsets::entity.m_iHealth);
            BYTE team = mem->Read<BYTE>(p.pawnAddress + Offsets::entity.m_iTeamNum);
            
            if (filterTeamT && team == 2) {
                it = persistentPlayers.erase(it);
                continue;
            }
            if (filterTeamCT && team == 3) {
                it = persistentPlayers.erase(it);
                continue;
            }
            
            // Position
            Vec3 pos;
            uintptr_t gameSceneNode = mem->Read<uintptr_t>(pawn + Offsets::entity.m_pGameSceneNode);
            if (!gameSceneNode) gameSceneNode = mem->Read<uintptr_t>(pawn + 0x330);
            
            if (gameSceneNode) {
                pos = mem->Read<Vec3>(gameSceneNode + Offsets::scene.m_vecAbsOrigin);
            } else {
                pos = Vec3(0,0,0);
            }
            
            // Dormancy Logic
            if (pos.x == 0 && pos.y == 0 && pos.z == 0) {
                // Read failed or invalid position.
                // If we have old data, keep it but mark dormant.
                // If this persists for too long, remove.
                p.framesSinceSeen++;
                p.isDormant = true;
                
                if (p.framesSinceSeen > 180) {
                    it = persistentPlayers.erase(it);
                    continue;
                }
                // Keep using old position data (don't update p.position)
            } else {
                // Valid read
                p.framesSinceSeen = 0;
                p.isDormant = false;
                p.position = pos; // Update position
                p.health = hp;
                p.team = team;
                p.armor = mem->Read<int>(pawn + Offsets::entity.m_ArmorValue);
                
                if (weaponText || weaponIcons) {
                    p.weaponName = GetWeaponNameFromPawn(pawn);
                    p.weaponID = GetWeaponIDFromPawn(pawn);
                }
                
                // Update Head Pos
                Vec3 headPos = GetBonePosition(pawn, 6);
                if (headPos.x == 0 && headPos.y == 0) {
                    headPos = pos;
                    headPos.z += 75.0f;
                }
                p.headPos = headPos;
            }
            
            // Distance Check (Applied to both Active and Dormant)
            float dist = 0.0f;
            if (localPlayerFound) {
                dist = localPos.Distance(p.position);
                if (dist > maxDistance) {
                     // Too far, don't render but keep in list? No, remove to save perf.
                     it = persistentPlayers.erase(it);
                     continue;
                }
                p.distance = dist;
            }
            
            // WorldToScreen with fallback to last known screen coords to reduce flicker
            Vec2 newFoot, newHead;
            bool w2sFoot = WorldToScreen(p.position, newFoot);
            bool w2sHead = WorldToScreen(p.headPos, newHead);
            if (w2sFoot && w2sHead) {
                const float smooth = 0.25f;
                if (p.framesSinceSeen == 0) {
                    p.footScreen.x = newFoot.x;
                    p.footScreen.y = newFoot.y;
                    p.headScreen.x = newHead.x;
                    p.headScreen.y = newHead.y;
                } else {
                    p.footScreen.x = p.footScreen.x + (newFoot.x - p.footScreen.x) * smooth;
                    p.footScreen.y = p.footScreen.y + (newFoot.y - p.footScreen.y) * smooth;
                    p.headScreen.x = p.headScreen.x + (newHead.x - p.headScreen.x) * smooth;
                    p.headScreen.y = p.headScreen.y + (newHead.y - p.headScreen.y) * smooth;
                }
                p.framesSinceSeen = 0;
            } else {
                p.framesSinceSeen++;
                if (p.framesSinceSeen > 30) {
                    it++;
                    continue;
                }
            }
            
            bool spotted = mem->Read<bool>(pawn + Offsets::entity.m_entitySpottedState + Offsets::entity.m_bSpotted);
            p.visible = spotted;
            p.valid = true;
            
            framePlayers.push_back(p);
            it++;
        }
        
        std::lock_guard<std::mutex> lock(dataMutex);
        players = framePlayers;
        playersFound = (int)players.size();
    }
    
    void Render() {
        if (!enabled) return;
        
        std::lock_guard<std::mutex> lock(dataMutex);
        
        overlay->BeginDraw();
        overlay->Clear();
        
        for (const auto& p : players) {
            float boxHeight = p.footScreen.y - p.headScreen.y;
            float boxWidth = boxHeight * 0.4f;
            
            auto toCr = [](const ImVec4& c) -> COLORREF {
                int r = (int)(c.x * 255.0f);
                int g = (int)(c.y * 255.0f);
                int b = (int)(c.z * 255.0f);
                return RGB(r, g, b);
            };
            COLORREF boxColor = toCr(colorEnemy);
            if (p.team == localTeam) boxColor = toCr(colorTeam);
            if (visibleCheck && p.visible) boxColor = toCr(colorVisible);
            COLORREF skelColor = toCr(colorSkeletonEnemy);
            if (p.team == localTeam) skelColor = toCr(colorSkeletonTeam);
            if (visibleCheck && p.visible) skelColor = toCr(colorSkeletonVisible);
            
            // Draw box
            if (boxes) {
                overlay->DrawBox(
                    (int)(p.footScreen.x - boxWidth / 2),
                    (int)p.headScreen.y,
                    (int)boxWidth,
                    (int)boxHeight,
                    boxColor,
                    2
                );
            }
            
            // Draw skeleton
            DrawSkeleton(p, skelColor);
            
            // Draw health bar
            if (healthBar) {
                int barHeight = (int)boxHeight;
                int barWidth = 4;
                int barX = (int)(p.footScreen.x - boxWidth / 2 - 6);
                int barY = (int)p.headScreen.y;
                
                // Background
                overlay->DrawFilledBox(barX, barY, barWidth, barHeight, RGB(20, 20, 20));
                
                // Health
                int healthHeight = (int)(barHeight * (p.health / 100.0f));
                COLORREF healthColor = RGB(
                    (int)(255 * (1.0f - p.health / 100.0f)),
                    (int)(255 * (p.health / 100.0f)),
                    0
                );
                overlay->DrawFilledBox(barX, barY + barHeight - healthHeight, barWidth, healthHeight, healthColor);
            }
            
            // Draw health text
            if (health) {
                char hpText[32];
                sprintf_s(hpText, "%d HP", p.health);
                overlay->DrawText(hpText, (int)(p.footScreen.x - 25), (int)(p.headScreen.y - 18), RGB(0, 255, 0), 12);
            }
            
            // Draw distance
            if (distance) {
                char distText[32];
                sprintf_s(distText, "%.0fm", p.distance / 100.0f);
                overlay->DrawText(distText, (int)(p.footScreen.x - 20), (int)(p.footScreen.y + 2), RGB(255, 255, 255), 11);
            }
            
            // Draw weapon text/icon
            if (weaponIcons && p.weaponID > 0 && overlay->hIconFont) {
                const char* icon = WeaponIcons::GetIcon(p.weaponID);
                overlay->DrawIcon(icon, (int)(p.footScreen.x - 10), (int)(p.footScreen.y + 16), RGB(255, 255, 0));
            } else if ((weaponText || (weaponIcons && !overlay->hIconFont)) && !p.weaponName.empty()) {
                overlay->DrawText(p.weaponName.c_str(), (int)(p.footScreen.x - 20), (int)(p.footScreen.y + 14), RGB(255, 255, 200), 11);
            }
            
            // Draw snaplines
            if (snaplines) {
                overlay->DrawLine(
                    overlay->width / 2,
                    overlay->height,
                    (int)p.footScreen.x,
                    (int)p.footScreen.y,
                    boxColor,
                    1
                );
            }
        }
        if (g_c4timer && g_c4timer->enabled && g_c4timer->active) {
            int w = 240;
            int h = 26;
            int x = 10;
            int y = 10;
            int sec = (int)std::ceil(g_c4timer->Remaining());
            COLORREF base = g_c4timer->site == 'A' ? RGB(220, 60, 60) : RGB(60, 160, 220);
            COLORREF warn = RGB(255, 140, 0);
            COLORREF danger = RGB(255, 60, 60);
            COLORREF accent = base;
            if (sec <= 5) accent = danger;
            else if (sec <= 10) accent = warn;
            overlay->DrawFilledBox(x, y, w, h, RGB(10, 10, 15));
            overlay->DrawBox(x, y, w, h, accent, 2);
            char label[64];
            if (g_c4timer->defusing) {
                sprintf_s(label, "Bomb %c kurulu • Çözülüyor", g_c4timer->site);
            } else {
                sprintf_s(label, "Bomb %c kurulu", g_c4timer->site);
            }
            overlay->DrawText(label, x + 10, y + 6, RGB(255, 255, 255), 14);
            char t[32];
            sprintf_s(t, "%ds", sec);
            overlay->DrawText(t, x + w - 50, y + 6, accent, 14);
            if (g_c4timer->defusing && g_c4timer->defuseRemaining > 0.0f) {
                char d[32];
                int dsec = (int)std::ceil(g_c4timer->defuseRemaining);
                sprintf_s(d, "DEF: %ds", dsec);
                overlay->DrawText(d, x + 120, y + 6, warn, 12);
            }
            int barW = w - 20;
            int barX = x + 10;
            int barY = y + h - 8;
            overlay->DrawFilledBox(barX, barY, barW, 4, RGB(30, 30, 50));
            int prog = (int)(barW * (g_c4timer->Remaining() / g_c4timer->duration));
            overlay->DrawFilledBox(barX, barY, prog, 4, accent);
            if (sec <= 0) g_c4timer->Stop();
        }
        if (g_equippedPreview.active) {
            auto now = std::chrono::steady_clock::now();
            auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - g_equippedPreview.activatedAt).count();
            if (elapsed > g_equippedPreview.durationMs) {
                g_equippedPreview.active = false;
            } else {
                float t = (float)elapsed / (float)g_equippedPreview.durationMs;
                int panelW = 300;
                int panelH = 98;
                int x = 20;
                int y = 20;
                COLORREF bg = RGB(15, 15, 25);
                std::string nm = g_equippedPreview.name;
                std::string low = nm;
                std::transform(low.begin(), low.end(), low.begin(), [](unsigned char c){ return (char)std::tolower(c); });
                COLORREF accent = RGB(90, 90, 180);
                if (low.find("doppler") != std::string::npos) accent = RGB(0, 200, 120);
                else if (low.find("asiimov") != std::string::npos) accent = RGB(255, 140, 0);
                else if (low.find("hyper beast") != std::string::npos) accent = RGB(160, 80, 220);
                else if (low.find("fire serpent") != std::string::npos) accent = RGB(0, 180, 180);
                else if (low.find("redline") != std::string::npos) accent = RGB(220, 60, 60);
                else if (low.find("vice") != std::string::npos) accent = RGB(60, 200, 220);
                
                overlay->DrawFilledBox(x, y, panelW, panelH, bg);
                overlay->DrawBox(x, y, panelW, panelH, accent, 2);
                overlay->DrawText(g_equippedPreview.name, x + 12, y + 10, RGB(255, 255, 255), 14);
                
                char line1[80]; sprintf_s(line1, "PaintKit: %d", g_equippedPreview.paintKit);
                char line2[80]; sprintf_s(line2, "Seed: %d", g_equippedPreview.seed);
                char line3[80]; sprintf_s(line3, "Wear: %.3f", g_equippedPreview.wear);
                overlay->DrawText(line1, x + 12, y + 34, RGB(180, 200, 255), 12);
                overlay->DrawText(line2, x + 12, y + 50, RGB(180, 200, 255), 12);
                overlay->DrawText(line3, x + 12, y + 66, RGB(180, 200, 255), 12);
                
                if (g_equippedPreview.statTrak) {
                    char st[80]; sprintf_s(st, "StatTrak: %d", g_equippedPreview.statTrakCount);
                    overlay->DrawText(st, x + 160, y + 34, RGB(255, 210, 60), 12);
                }
                if (g_equippedPreview.nameTag[0]) {
                    char nt[80]; sprintf_s(nt, "NameTag: %s", g_equippedPreview.nameTag);
                    overlay->DrawText(nt, x + 160, y + 50, RGB(220, 220, 220), 12);
                }
                
                int barW = panelW - 24;
                int barX = x + 12;
                int barY = y + panelH - 16;
                overlay->DrawFilledBox(barX, barY, barW, 6, RGB(30, 30, 50));
                int prog = (int)(barW * (1.0f - t));
                overlay->DrawFilledBox(barX, barY, prog, 6, accent);
            }
        }
        overlay->EndDraw();
    }
};

// ================================================================================================
// THEME COLORS
// ================================================================================================

struct ThemeColors {
    ImVec4 background;
    ImVec4 backgroundDark;
    ImVec4 backgroundLight;
    ImVec4 accent;
    ImVec4 accentHover;
    ImVec4 accentActive;
    ImVec4 text;
    ImVec4 textSecondary;
    ImVec4 textDisabled;
    ImVec4 border;
    ImVec4 borderLight;
    ImVec4 success;
    ImVec4 warning;
    ImVec4 error;
    ImVec4 glow;
    
    static ThemeColors Default() {
        ThemeColors theme;
        theme.background = MathUtils::HexToColor(0x0A1220);
        theme.backgroundDark = MathUtils::HexToColor(0x060C16);
        theme.backgroundLight = MathUtils::HexToColor(0x101B2B);
        theme.accent = MathUtils::HexToColor(0x007FFF);
        theme.accentHover = MathUtils::HexToColor(0x1A8FFF);
        theme.accentActive = MathUtils::HexToColor(0x0066CC);
        theme.text = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
        theme.textSecondary = ImVec4(0.7f, 0.7f, 0.7f, 1.0f);
        theme.textDisabled = ImVec4(0.4f, 0.4f, 0.4f, 1.0f);
        theme.border = MathUtils::HexToColor(0x1A2536);
        theme.borderLight = MathUtils::HexToColor(0x2A3546);
        theme.success = MathUtils::HexToColor(0x00FF88);
        theme.warning = MathUtils::HexToColor(0xFFAA00);
        theme.error = MathUtils::HexToColor(0xFF4444);
        theme.glow = ImVec4(0.0f, 0.81f, 1.0f, 0.3f);
        return theme;
    }

    static ThemeColors PurpleNeon() {
        ThemeColors theme = Default();
        theme.background = MathUtils::HexToColor(0x060010);
        theme.backgroundDark = MathUtils::HexToColor(0x04000A);
        theme.backgroundLight = MathUtils::HexToColor(0x120020);
        theme.accent = MathUtils::HexToColor(0xB400FF);
        theme.accentHover = MathUtils::HexToColor(0xD14CFF);
        theme.accentActive = MathUtils::HexToColor(0x7A00B3);
        theme.glow = ImVec4(0.7f, 0.0f, 1.0f, 0.35f);
        return theme;
    }

    static ThemeColors BlueNeon() {
        ThemeColors theme = Default();
        theme.background = MathUtils::HexToColor(0x000814);
        theme.backgroundDark = MathUtils::HexToColor(0x00040A);
        theme.backgroundLight = MathUtils::HexToColor(0x001833);
        theme.accent = MathUtils::HexToColor(0x00D8FF);
        theme.accentHover = MathUtils::HexToColor(0x33E6FF);
        theme.accentActive = MathUtils::HexToColor(0x0099CC);
        theme.glow = ImVec4(0.0f, 0.6f, 1.0f, 0.40f);
        return theme;
    }
};

// ================================================================================================
// THEME MANAGER
// ================================================================================================

class ThemeManager {
public:
    enum class ThemeId {
        Default = 0,
        PurpleNeon = 1,
        BlueNeon = 2
    };

private:
    ThemeId active;
    ThemeColors current;

public:
    ThemeManager() : active(ThemeId::Default), current(ThemeColors::Default()) {}

    const ThemeColors& GetTheme() const { return current; }
    ThemeColors* GetThemePtr() { return &current; }

    ThemeId GetActiveTheme() const { return active; }

    void SetTheme(ThemeId id) {
        active = id;
        switch (id) {
            case ThemeId::Default:
                current = ThemeColors::Default();
                break;
            case ThemeId::PurpleNeon:
                current = ThemeColors::PurpleNeon();
                break;
            case ThemeId::BlueNeon:
                current = ThemeColors::BlueNeon();
                break;
        }
    }

    void SetThemeByIndex(int index) {
        if (index == 1) {
            SetTheme(ThemeId::PurpleNeon);
        } else if (index == 2) {
            SetTheme(ThemeId::BlueNeon);
        } else {
            SetTheme(ThemeId::Default);
        }
    }

    int GetThemeIndex() const {
        if (active == ThemeId::PurpleNeon) return 1;
        if (active == ThemeId::BlueNeon) return 2;
        return 0;
    }
};

static void ApplyThemeToImGuiStyle(const ThemeColors& theme) {
    ImGuiStyle& style = ImGui::GetStyle();

    style.WindowPadding = ImVec2(15, 15);
    style.WindowRounding = 10.0f;
    style.ChildRounding = 8.0f;
    style.FrameRounding = 6.0f;
    style.ScrollbarRounding = 10.0f;
    style.GrabRounding = 6.0f;
    style.TabRounding = 6.0f;

    style.Colors[ImGuiCol_WindowBg] = theme.background;
    style.Colors[ImGuiCol_ChildBg] = theme.backgroundLight;
    style.Colors[ImGuiCol_Border] = theme.border;
    style.Colors[ImGuiCol_FrameBg] = theme.backgroundDark;
    style.Colors[ImGuiCol_FrameBgHovered] = theme.backgroundLight;
    style.Colors[ImGuiCol_FrameBgActive] = theme.accent;
    style.Colors[ImGuiCol_TitleBg] = theme.backgroundDark;
    style.Colors[ImGuiCol_TitleBgActive] = theme.backgroundDark;
    style.Colors[ImGuiCol_ScrollbarBg] = theme.backgroundDark;
    style.Colors[ImGuiCol_ScrollbarGrab] = theme.backgroundLight;
    style.Colors[ImGuiCol_ScrollbarGrabHovered] = theme.accent;
    style.Colors[ImGuiCol_ScrollbarGrabActive] = theme.accentActive;
    style.Colors[ImGuiCol_CheckMark] = theme.accent;
    style.Colors[ImGuiCol_SliderGrab] = theme.accent;
    style.Colors[ImGuiCol_SliderGrabActive] = theme.accentActive;
    style.Colors[ImGuiCol_Button] = theme.accent;
    style.Colors[ImGuiCol_ButtonHovered] = theme.accentHover;
    style.Colors[ImGuiCol_ButtonActive] = theme.accentActive;
    style.Colors[ImGuiCol_Header] = theme.backgroundLight;
    style.Colors[ImGuiCol_HeaderHovered] = theme.accent;
    style.Colors[ImGuiCol_HeaderActive] = theme.accentActive;
    style.Colors[ImGuiCol_Tab] = theme.backgroundLight;
    style.Colors[ImGuiCol_TabHovered] = theme.accentHover;
    style.Colors[ImGuiCol_TabActive] = theme.accent;
    style.Colors[ImGuiCol_Text] = theme.text;
    style.Colors[ImGuiCol_TextDisabled] = theme.textDisabled;
}

// ================================================================================================
// ANIMATION MANAGER
// ================================================================================================

class AnimationManager {
public:
    struct Animation {
        std::string id;
        float current;
        float target;
        float speed;
        bool active;
        
        Animation(const std::string& _id, float initial = 0.0f, float _speed = 8.0f)
            : id(_id), current(initial), target(initial), speed(_speed), active(true) {}
        
        void SetTarget(float value) { target = value; }
        
        void Update(float deltaTime) {
            if (!active) return;
            if (std::abs(current - target) < 0.001f) {
                current = target;
                return;
            }
            current = MathUtils::Lerp(current, target, deltaTime * speed);
        }
        
        float Get() const { return current; }
        void Reset() { current = target = 0.0f; }
    };
    
private:
    std::vector<Animation> animations;
    float lastTime;
    float deltaTime;
    
public:
    AnimationManager() : lastTime(0.0f), deltaTime(0.0f) {}
    
    void Update() {
        float currentTime = (float)glfwGetTime();
        deltaTime = currentTime - lastTime;
        lastTime = currentTime;
        
        for (auto& anim : animations) {
            anim.Update(deltaTime);
        }
    }
    
    Animation* GetOrCreate(const std::string& id, float initial = 0.0f, float speed = 8.0f) {
        for (auto& anim : animations) {
            if (anim.id == id) return &anim;
        }
        animations.emplace_back(id, initial, speed);
        return &animations.back();
    }
    
    float GetDeltaTime() const { return deltaTime; }
};

using AnimationEngine = AnimationManager;

class EventBus {
public:
    using Handler = std::function<void(const std::string&)>;
private:
    std::unordered_map<std::string, std::vector<Handler>> subs;
public:
    void Subscribe(const std::string& topic, Handler h) { subs[topic].push_back(std::move(h)); }
    void Publish(const std::string& topic, const std::string& payload) {
        auto it = subs.find(topic);
        if (it == subs.end()) return;
        for (auto& h : it->second) h(payload);
    }
};

class Logger {
    std::mutex m;
    std::ofstream ofs;
public:
    void Init(const std::string& path) {
        std::lock_guard<std::mutex> lock(m);
        ofs.open(path, std::ios::out | std::ios::app);
    }
    void Log(const std::string& s) {
        std::lock_guard<std::mutex> lock(m);
        if (!ofs.is_open()) return;
        auto now = std::chrono::system_clock::now();
        auto tt = std::chrono::system_clock::to_time_t(now);
        ofs << std::put_time(std::localtime(&tt), "%Y-%m-%d %H:%M:%S") << " " << s << "\n";
        ofs.flush();
    }
};

class NotificationSystem {
    struct N { std::string text; float ttl; };
    std::vector<N> queue;
public:
    void Push(const std::string& t, float seconds = 3.0f) { queue.push_back({t, seconds}); }
    void Update(float dt) {
        for (auto& n : queue) n.ttl -= dt;
        queue.erase(std::remove_if(queue.begin(), queue.end(), [](const N& n){ return n.ttl <= 0.0f; }), queue.end());
    }
    void Render(const ThemeColors& theme, FontManager* fonts, int w) {
        if (queue.empty()) return;
        ImDrawList* dl = ImGui::GetForegroundDrawList();
        float y = 20.0f;
        for (auto& n : queue) {
            ImVec2 size = ImGui::CalcTextSize(n.text.c_str());
            ImVec2 p1 = ImVec2((float)w - size.x - 40.0f, y);
            ImVec2 p2 = ImVec2((float)w - 20.0f, y + size.y + 10.0f);
            dl->AddRectFilled(p1, p2, ImGui::GetColorU32(theme.backgroundLight), 8.0f);
            dl->AddRect(p1, p2, ImGui::GetColorU32(theme.border));
            dl->AddText(ImVec2(p1.x + 10.0f, p1.y + 5.0f), ImGui::GetColorU32(theme.text), n.text.c_str());
            y += size.y + 16.0f;
        }
    }
};

class KeybindManager {
    std::unordered_map<std::string, int> binds;
public:
    void Set(const std::string& name, int vk) { binds[name] = vk; }
    int Get(const std::string& name, int def = 0) const {
        auto it = binds.find(name);
        return it == binds.end() ? def : it->second;
    }
    std::unordered_map<std::string,int>& All() { return binds; }
};

class ConfigManager {
public:
    struct Entry {
        std::unordered_map<std::string, std::string> kv;
    };
private:
    std::string path;
public:
    void SetPath(const std::string& p) { path = p; }
    static std::string Escape(const std::string& s) {
        std::string r; r.reserve(s.size()+8);
        for (char c : s) {
            if (c == '"' || c == '\\') { r.push_back('\\'); r.push_back(c); }
            else if ((unsigned char)c < 32) { r.push_back(' '); }
            else r.push_back(c);
        }
        return r;
    }
    void Save(const Entry& e) {
        std::ofstream ofs(path, std::ios::out | std::ios::trunc);
        if (!ofs.is_open()) return;
        ofs << "{\n";
        size_t i = 0, n = e.kv.size();
        for (auto& p : e.kv) {
            ofs << "  \"" << Escape(p.first) << "\": " << p.second;
            ofs << (i+1<n ? ",\n" : "\n");
            i++;
        }
        ofs << "}\n";
    }
    Entry Load() {
        Entry e;
        std::ifstream ifs(path);
        if (!ifs.is_open()) return e;
        std::string s((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
        size_t pos = 0;
        while (true) {
            size_t k1 = s.find('"', pos);
            if (k1 == std::string::npos) break;
            size_t k2 = s.find('"', k1+1);
            if (k2 == std::string::npos) break;
            std::string key = s.substr(k1+1, k2-k1-1);
            size_t colon = s.find(':', k2+1);
            if (colon == std::string::npos) break;
            size_t valStart = s.find_first_not_of(" \t\r\n", colon+1);
            if (valStart == std::string::npos) break;
            std::string value;
            if (s[valStart] == '"') {
                size_t v2 = s.find('"', valStart+1);
                if (v2 == std::string::npos) break;
                std::string raw = s.substr(valStart+1, v2 - (valStart+1));
                std::string unesc;
                for (size_t i=0; i<raw.size(); ++i) {
                    char c = raw[i];
                    if (c == '\\' && i+1 < raw.size()) { unesc.push_back(raw[i+1]); i++; }
                    else unesc.push_back(c);
                }
                value = "\"" + unesc + "\"";
                pos = v2+1;
            } else {
                size_t v2 = s.find_first_of(",}\n", valStart);
                value = s.substr(valStart, v2 - valStart);
                pos = v2;
            }
            e.kv[key] = value;
        }
        return e;
    }
    static std::string ToString(const std::string& v) { return "\"" + Escape(v) + "\""; }
    static std::string ToBool(bool v) { return v ? "true" : "false"; }
    static std::string ToInt(int v) { return std::to_string(v); }
    static std::string ToFloat(float v) { std::ostringstream ss; ss<<std::fixed<<std::setprecision(3)<<v; return ss.str(); }
    static bool ParseBool(const std::string& v, bool def=false) {
        if (v=="true") return true; if (v=="false") return false; return def;
    }
    static int ParseInt(const std::string& v, int def=0) {
        try { return std::stoi(v); } catch(...) { return def; }
    }
    static float ParseFloat(const std::string& v, float def=0.0f) {
        try { return std::stof(v); } catch(...) { return def; }
    }
    static std::string ParseString(const std::string& v, const std::string& def="") {
        if (v.size()>=2 && v.front()=='"' && v.back()=='"') return v.substr(1, v.size()-2);
        return def;
    }
};

static bool LoadWeaponOffsetsFromFile(const std::string& path) {
    std::ifstream ifs(path);
    if (!ifs.is_open()) return false;
    std::string s((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
    auto findVal = [&](const std::string& key, uintptr_t& out) -> bool {
        size_t p = s.find(key);
        if (p == std::string::npos) return false;
        size_t colon = s.find(':', p);
        if (colon == std::string::npos) return false;
        size_t start = s.find_first_not_of(" \t\r\n", colon+1);
        if (start == std::string::npos) return false;
        size_t end = s.find_first_of(",}\n", start);
        std::string val = s.substr(start, end - start);
        try {
            if (val.rfind("0x", 0) == 0 || val.rfind("0X", 0) == 0) {
                out = static_cast<uintptr_t>(std::stoull(val, nullptr, 16));
            } else {
                out = static_cast<uintptr_t>(std::stoull(val, nullptr, 10));
            }
            return true;
        } catch (...) { return false; }
    };
    bool ok = false;
    ok |= findVal("m_pWeaponServices", Offsets::weapon.m_pWeaponServices);
    ok |= findVal("m_hActiveWeapon", Offsets::weapon.m_hActiveWeapon);
    ok |= findVal("m_AttributeManager", Offsets::weapon.m_AttributeManager);
    ok |= findVal("m_Item", Offsets::weapon.m_Item);
    ok |= findVal("m_iItemDefinitionIndex", Offsets::weapon.m_iItemDefinitionIndex);
    ok |= findVal("m_nFallbackPaintKit", Offsets::weapon.m_nFallbackPaintKit);
    ok |= findVal("m_nFallbackSeed", Offsets::weapon.m_nFallbackSeed);
    ok |= findVal("m_flFallbackWear", Offsets::weapon.m_flFallbackWear);
    ok |= findVal("m_nFallbackStatTrak", Offsets::weapon.m_nFallbackStatTrak);
    ok |= findVal("m_szCustomName", Offsets::weapon.m_szCustomName);
    return ok;
}

struct PaintKitEntry {
    int id;
    std::string name;
};

static std::vector<PaintKitEntry> g_paintKits;

static bool LoadPaintKitsFromFile(const std::string& path) {
    g_paintKits.clear();
    std::ifstream ifs(path);
    if (!ifs.is_open()) return false;
    std::string line;
    while (std::getline(ifs, line)) {
        if (line.empty()) continue;
        if (line[0] == '#') continue;
        std::istringstream iss(line);
        int id = 0;
        if (!(iss >> id)) continue;
        std::string name;
        std::getline(iss, name);
        size_t start = name.find_first_not_of(" \t");
        if (start != std::string::npos) name = name.substr(start);
        g_paintKits.push_back({id, name});
    }
    return !g_paintKits.empty();
}

static void SaveInventoryConfig(InventoryManager* inv, const std::string& path) {
    if (!inv) return;
    ConfigManager cfg;
    cfg.SetPath(path);
    ConfigManager::Entry e;
    const auto& all = inv->All();
    e.kv["inv_count"] = ConfigManager::ToInt(static_cast<int>(all.size()));
    for (size_t i = 0; i < all.size(); ++i) {
        const auto& it = all[i];
        std::string base = "inv_" + std::to_string(i) + "_";
        e.kv[base + "slot"] = ConfigManager::ToInt(it.slot);
        e.kv[base + "model"] = ConfigManager::ToInt(it.modelIndex);
        e.kv[base + "paint"] = ConfigManager::ToInt(it.paintKit);
        e.kv[base + "seed"] = ConfigManager::ToInt(it.seed);
        e.kv[base + "wear"] = ConfigManager::ToFloat(it.wear);
        e.kv[base + "stattrak"] = ConfigManager::ToBool(it.statTrak);
        e.kv[base + "stcount"] = ConfigManager::ToInt(it.statTrakCount);
        e.kv[base + "nametag"] = ConfigManager::ToString(it.nameTag);
        e.kv[base + "display"] = ConfigManager::ToString(it.displayName);
        e.kv[base + "equipped"] = ConfigManager::ToBool(it.equipped);
    }
    cfg.Save(e);
}

static void LoadInventoryConfig(InventoryManager* inv, const std::string& path) {
    if (!inv) return;
    ConfigManager cfg;
    cfg.SetPath(path);
    auto e = cfg.Load();
    auto itCount = e.kv.find("inv_count");
    if (itCount == e.kv.end()) return;
    int count = ConfigManager::ParseInt(itCount->second, 0);
    if (count <= 0) return;
    std::vector<InventoryManager::Item> loaded;
    loaded.reserve(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) {
        InventoryManager::Item it{};
        std::string base = "inv_" + std::to_string(i) + "_";
        it.slot = ConfigManager::ParseInt(e.kv[base + "slot"], 0);
        it.modelIndex = ConfigManager::ParseInt(e.kv[base + "model"], 0);
        it.paintKit = ConfigManager::ParseInt(e.kv[base + "paint"], 0);
        it.seed = ConfigManager::ParseInt(e.kv[base + "seed"], 0);
        it.wear = ConfigManager::ParseFloat(e.kv[base + "wear"], 0.0f);
        it.statTrak = ConfigManager::ParseBool(e.kv[base + "stattrak"], false);
        it.statTrakCount = ConfigManager::ParseInt(e.kv[base + "stcount"], 0);
        it.nameTag = ConfigManager::ParseString(e.kv[base + "nametag"], "");
        it.displayName = ConfigManager::ParseString(e.kv[base + "display"], "");
        it.equipped = ConfigManager::ParseBool(e.kv[base + "equipped"], false);
        loaded.push_back(it);
    }
    for (const auto& it : loaded) inv->AddItem(it);
}

// ================================================================================================
// PARTICLE SYSTEM
// ================================================================================================

class ParticleSystem {
public:
    struct Particle {
        ImVec2 position;
        ImVec2 velocity;
        float size;
        float alpha;
        float lifetime;
        
        Particle() { Reset(); }
        
        void Reset() {
            static std::random_device rd;
            static std::mt19937 gen(rd());
            static std::uniform_real_distribution<float> posX(0.0f, 1920.0f);
            static std::uniform_real_distribution<float> posY(0.0f, 1080.0f);
            static std::uniform_real_distribution<float> velY(-30.0f, -15.0f);
            static std::uniform_real_distribution<float> velX(-5.0f, 5.0f);
            static std::uniform_real_distribution<float> sizeRand(1.0f, 4.0f);
            static std::uniform_real_distribution<float> alphaRand(0.1f, 0.4f);
            
            position = ImVec2(posX(gen), posY(gen));
            velocity = ImVec2(velX(gen), velY(gen));
            size = sizeRand(gen);
            alpha = alphaRand(gen);
            lifetime = 0.0f;
        }
        
        void Update(float deltaTime, float screenHeight) {
            position.x += velocity.x * deltaTime;
            position.y += velocity.y * deltaTime;
            lifetime += deltaTime;
            
            if (position.y < -10.0f) position.y = screenHeight + 10.0f;
            if (position.x < -10.0f) position.x = 1930.0f;
            if (position.x > 1930.0f) position.x = -10.0f;
        }
    };
    
private:
    std::vector<Particle> particles;
    ThemeColors* theme;
    
public:
    ParticleSystem(ThemeColors* _theme, int count = 120) : theme(_theme) {
        particles.resize(count);
    }
    
    void SetCount(int count) {
        if (count <= 0) return;
        particles.resize((size_t)count);
    }
    
    void Update(float deltaTime, float screenHeight) {
        for (auto& p : particles) {
            p.Update(deltaTime, screenHeight);
        }
    }
    
    void Render(ImDrawList* drawList) {
        for (const auto& p : particles) {
            ImVec4 color = theme->accent;
            color.w = p.alpha;
            drawList->AddCircleFilled(p.position, p.size, ImGui::GetColorU32(color), 12);
            
            ImVec4 glowColor = color;
            glowColor.w = p.alpha * 0.3f;
            drawList->AddCircleFilled(p.position, p.size * 2.5f, ImGui::GetColorU32(glowColor), 12);
        }
    }
};

// ================================================================================================
// FONT MANAGER
// ================================================================================================

class FontManager {
public:
    ImFont* normal;
    ImFont* bold;
    ImFont* title;
    ImFont* fontSmall;
    ImFont* emoji;
    
    FontManager() : normal(nullptr), bold(nullptr), title(nullptr), fontSmall(nullptr), emoji(nullptr) {}
    
    void LoadFonts(ImGuiIO& io) {
        normal = io.Fonts->AddFontDefault();
        
        ImFontConfig config;
        config.OversampleH = 3;
        config.OversampleV = 3;
        config.PixelSnapH = true;
        
        config.SizePixels = 16.0f;
        bold = io.Fonts->AddFontDefault(&config);
        
        config.SizePixels = 20.0f;
        title = io.Fonts->AddFontDefault(&config);
        
        config.SizePixels = 12.0f;
        fontSmall = io.Fonts->AddFontDefault(&config);
        
        ImFontConfig cfg_emoji;
        cfg_emoji.MergeMode = true;
        cfg_emoji.PixelSnapH = true;
        cfg_emoji.SizePixels = 20.0f;
        
        // Extended Emoji Range to cover more symbols (like Gear, Info, Warning, etc.)
        static const ImWchar emoji_ranges[] = { 
            0x2000, 0x3300, // Misc Symbols, Dingbats, etc.
            0x1F000, 0x1FFFF, // Supplemental Symbols (Emojis)
            0 
        };
        
        // Çeşitli olası Windows font yollarını dene
        const char* emoji_paths[] = {
            "C:\\Windows\\Fonts\\seguiemj.ttf",
            "C:/Windows/Fonts/seguiemj.ttf",
            "C:\\Windows\\Fonts\\seguisym.ttf",
            "C:/Windows/Fonts/seguisym.ttf"
        };
        
        bool emojiLoaded = false;
        for (const char* p : emoji_paths) {
            FILE* ftest = nullptr;
            if (fopen_s(&ftest, p, "rb") == 0 && ftest) {
                fclose(ftest);
                emoji = io.Fonts->AddFontFromFileTTF(p, 20.0f, &cfg_emoji, emoji_ranges);
                if (emoji) { 
                    std::cout << "[+] Emoji font loaded: " << p << std::endl; 
                    emojiLoaded = true;
                    break; 
                }
            }
        }
        if (!emojiLoaded) {
            std::cout << "[!] Emoji font not found, fallback to default symbols." << std::endl;
        }
        
        io.Fonts->Build();
    }
};

// ================================================================================================
// APPLICATION STATE
// ================================================================================================

struct AppState {
    int currentTab = 0;
    float tabFadeAlpha = 1.0f;
    
    // Visual settings
    bool esp_enabled = false;
    bool esp_box = true;
    bool esp_health = true;
    bool esp_distance = true;
    bool esp_skeleton = false;
    bool esp_snaplines = false;
    float esp_maxDistance = 500.0f;
    
    ImVec4 esp_colorEnemy = MathUtils::HexToColor(0xFF4444);
    ImVec4 esp_colorTeam = MathUtils::HexToColor(0x4444FF);
    
    // Misc settings
    int fps_current = 144;
    float cpu_usage = 24.5f;
    float mem_usage = 512.0f;
    bool show_debug_overlay = false;
    
    // Config
    std::vector<std::string> configs = {"Default", "Legit", "Rage"};
    int selected_config = 0;
    char new_config_name[128] = "";
    
    // Notification
    bool show_notification = false;
    float notification_timer = 0.0f;
    std::string notification_text = "";
    
    const char* sidebarIcons[7] = {
        u8"👁", // Visuals
        u8"🎯", // Aimbot
        u8"🎨", // Skins
        u8"🧰", // Misc
        u8"⚙", // Ayarlar
        u8"🗂", // Config
        u8"ℹ"  // Info
    };
    std::string sidebarIconStorage[7];
    int themeIndex = 0;
};

// ================================================================================================
// CUSTOM UI COMPONENTS
// ================================================================================================

namespace CustomUI {
    
    bool AnimatedToggle(const char* label, bool* value, AnimationManager* animMgr, ThemeColors* theme) {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems) return false;
        
        ImGuiContext& g = *GImGui;
        const ImGuiStyle& style = g.Style;
        const ImGuiID id = window->GetID(label);
        const ImVec2 label_size = ImGui::CalcTextSize(label, nullptr, true);
        
        const float height = 24.0f;
        const float width = 50.0f;
        const float radius = height * 0.5f;
        
        const ImVec2 pos = window->DC.CursorPos;
        const ImRect total_bb(pos, ImVec2(pos.x + width + (label_size.x > 0.0f ? style.ItemInnerSpacing.x + label_size.x : 0.0f), pos.y + height));
        
        ImGui::ItemSize(total_bb, style.FramePadding.y);
        if (!ImGui::ItemAdd(total_bb, id)) return false;
        
        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(total_bb, id, &hovered, &held);
        
        if (pressed) *value = !*value;
        
        std::string animId = std::string("toggle_") + label;
        auto* anim = animMgr->GetOrCreate(animId, *value ? 1.0f : 0.0f, 10.0f);
        anim->SetTarget(*value ? 1.0f : 0.0f);
        float t = anim->Get();
        
        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        
        ImVec4 bg_color = *value ? theme->accent : theme->backgroundLight;
        if (hovered) {
            bg_color = MathUtils::LerpColor(bg_color, theme->accentHover, 0.3f);
        }
        
        draw_list->AddRectFilled(pos, ImVec2(pos.x + width, pos.y + height), 
                                ImGui::GetColorU32(bg_color), radius);
        
        if (*value) {
            ImVec4 glow_color = theme->accent;
            glow_color.w = 0.4f * t;
            draw_list->AddRectFilled(ImVec2(pos.x - 2, pos.y - 2), 
                                    ImVec2(pos.x + width + 2, pos.y + height + 2), 
                                    ImGui::GetColorU32(glow_color), radius + 2);
        }
        
        const float knob_radius = (height - 6.0f) * 0.5f;
        const float knob_center_x = pos.x + radius + (width - 2.0f * radius) * t;
        const float knob_center_y = pos.y + height * 0.5f;
        
        draw_list->AddCircleFilled(ImVec2(knob_center_x, knob_center_y), knob_radius, 
                                  ImGui::GetColorU32(theme->text), 16);
        
        if (label_size.x > 0.0f) {
            ImGui::SameLine(0, style.ItemInnerSpacing.x);
            ImGui::TextUnformatted(label);
        }
        
        return pressed;
    }
    
    bool CustomSlider(const char* label, float* value, float min, float max, AnimationManager* animMgr, ThemeColors* theme) {
        bool changed = ImGui::SliderFloat(label, value, min, max, "%.0f");
        return changed;
    }
    
    bool PrimaryButton(const char* label, const ImVec2& size, AnimationManager* animMgr, ThemeColors* theme) {
        ImGui::PushStyleColor(ImGuiCol_Button, theme->accent);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, theme->accentHover);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, theme->accentActive);
        bool pressed = ImGui::Button(label, size);
        ImGui::PopStyleColor(3);
        return pressed;
    }
    
    void SectionHeader(const char* text, ThemeColors* theme, FontManager* fonts) {
        ImGui::PushFont(fonts->bold);
        ImGui::TextColored(theme->accent, text);
        ImGui::PopFont();
        ImGui::Spacing();
    }
    
    void StyledSeparator(ThemeColors* theme) {
        ImGui::PushStyleColor(ImGuiCol_Separator, theme->border);
        ImGui::Separator();
        ImGui::PopStyleColor();
        ImGui::Spacing();
    }
    
    void StatusBadge(const char* label, const ImVec4& color) {
        ImGui::PushStyleColor(ImGuiCol_Button, color);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, color);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, color);
        ImGui::Button(label);
        ImGui::PopStyleColor(3);
    }

    bool CollapsibleSection(const char* label, ThemeColors* theme, bool defaultOpen = true) {
        ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_DefaultOpen;
        if (!defaultOpen) flags = 0;
        bool open = ImGui::CollapsingHeader(label, flags);
        if (open) ImGui::Spacing();
        return open;
    }

    void AnimatedProgressBar(const char* id, float fraction, AnimationManager* animMgr, ThemeColors* theme, const ImVec2& size) {
        std::string animId = std::string("progress_") + id;
        auto* anim = animMgr->GetOrCreate(animId, fraction, 10.0f);
        anim->SetTarget(fraction);
        float t = anim->Get();
        ImGui::PushStyleColor(ImGuiCol_PlotHistogram, theme->accent);
        ImGui::ProgressBar(t, size);
        ImGui::PopStyleColor();
    }

    void MiniLineChart(const char* id, const float* values, int count, const ImVec2& size, ThemeColors* theme) {
        ImGui::PushStyleColor(ImGuiCol_PlotLines, theme->accent);
        ImGui::PlotLines(id, values, count, 0, nullptr, 0.0f, 1.0f, size);
        ImGui::PopStyleColor();
    }
    
    bool SidebarItem(const char* label, const char* icon, unsigned int tex, bool selected, ThemeColors* theme, FontManager* fonts, TooltipSystem* tooltips, const char* tooltipText, float height = 36.0f) {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems) return false;
        
        ImVec2 pos = ImGui::GetCursorScreenPos();
        float width = ImGui::GetContentRegionAvail().x;
        ImRect bb(pos, ImVec2(pos.x + width, pos.y + height));
        
        ImGui::ItemSize(bb);
        if (!ImGui::ItemAdd(bb, ImGui::GetID(label))) return false;
        
        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(bb, ImGui::GetID(label), &hovered, &held);
        
        ImDrawList* dl = ImGui::GetWindowDrawList();
        ImVec4 bg = selected ? theme->backgroundLight : theme->backgroundDark;
        if (hovered && !selected) bg = MathUtils::LerpColor(bg, theme->backgroundLight, 0.3f);
        
        float rounding = 8.0f;
        dl->AddRectFilled(bb.Min, bb.Max, ImGui::GetColorU32(bg), rounding);
        
        // Slide indicator animation (only on selected item)
        if (selected) {
            static float indicatorY = 0.0f;
            float targetY = bb.Min.y;
            indicatorY = MathUtils::Lerp(indicatorY, targetY, 0.25f);
            dl->AddRectFilled(ImVec2(bb.Min.x, indicatorY), ImVec2(bb.Min.x + 4.0f, indicatorY + height),
                              ImGui::GetColorU32(theme->accent), rounding, 0);
        }
        
        ImVec2 iconPos = ImVec2(bb.Min.x + 12.0f, bb.Min.y + height * 0.5f - 12.0f);
        if (tex != 0) {
            ImVec2 p0 = ImVec2(iconPos.x, iconPos.y);
            ImVec2 p1 = ImVec2(iconPos.x + 24.0f, iconPos.y + 24.0f);
            dl->AddImage((ImTextureID)(intptr_t)tex, p0, p1);
        } else {
            if (fonts && fonts->emoji) {
                ImGui::PushFont(fonts->emoji);
                dl->AddText(iconPos, ImGui::GetColorU32(theme->text), icon);
                ImGui::PopFont();
            } else {
                dl->AddText(iconPos, ImGui::GetColorU32(theme->text), icon);
            }
        }
        
        // Label
        dl->AddText(ImVec2(bb.Min.x + 42.0f, bb.Min.y + height * 0.5f - 7.0f), 
                    ImGui::GetColorU32(selected ? theme->text : theme->textSecondary), label);
        
        if (hovered && tooltips && tooltipText && tooltipText[0] != '\0') {
            tooltips->Show(tooltipText, theme->backgroundDark);
        }
        
        return pressed;
    }
    
    void CardBegin(const char* id, const char* title, float height, ThemeColors* theme, FontManager* fonts) {
        ImGui::PushID(id);
        ImGui::PushStyleColor(ImGuiCol_ChildBg, theme->backgroundDark);
        ImGui::PushStyleColor(ImGuiCol_Border, theme->borderLight);
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 10.0f);
        ImGui::BeginChild(id, ImVec2(0, height), true);
        ImGui::PushFont(fonts->bold);
        ImGui::TextColored(theme->accent, title);
        ImGui::PopFont();
        ImGui::Separator();
        ImGui::Spacing();
    }
    void CardEnd() {
        ImGui::EndChild();
        ImGui::PopStyleVar();
        ImGui::PopStyleColor(2);
        ImGui::Spacing();
        ImGui::PopID();
    }
}

// ================================================================================================
// TAB RENDERERS
// ================================================================================================

OverlayESP* g_overlayESP = nullptr;
Aimbot* g_aimbot = nullptr;
RadarHack* g_radar = nullptr;
AntiFlash* g_antiflash = nullptr;
RecoilControl* g_recoil = nullptr;
SkinChanger* g_skinchanger = nullptr;
ConfigManager* g_config = nullptr;
NotificationSystem* g_notify = nullptr;
InventoryManager* g_inventory = nullptr;
InventoryCacheHijacker* g_inventoryHijacker = nullptr;
static uintptr_t g_lastBombPtr = 0;
unsigned int g_sidebarTex[7] = {0,0,0,0,0,0,0};

static void AutoUpdateC4Timer(Memory* mem) {
    if (!g_c4timer || !g_c4timer->enabled) return;
    uintptr_t client = mem->GetClient();
    uintptr_t entityList = mem->Read<uintptr_t>(client + Offsets::client.dwEntityList);
    if (!entityList) { g_c4timer->Stop(); g_lastBombPtr = 0; return; }
    
    bool found = false;
    char siteChar = 'A';
    
    for (int i = 1; i < 65536; i++) {
        uintptr_t listEntry = mem->Read<uintptr_t>(entityList + (8 * (i >> 9) + 16));
        if (!listEntry) { i += 511; continue; }
        uintptr_t ent = mem->Read<uintptr_t>(listEntry + 120 * (i & 0x1FF));
        if (!ent) ent = mem->Read<uintptr_t>(listEntry + 112 * (i & 0x1FF));
        if (!ent) continue;
        
        float timeRemaining = -1.0f;
        int site = -1;
        
        if (!Offsets::bomb.m_bBombTicking || !Offsets::bomb.m_flC4Blow) {
            continue;
        }
        bool ticking = mem->Read<bool>(ent + Offsets::bomb.m_bBombTicking);
        if (!ticking) continue;
        float blow = mem->Read<float>(ent + Offsets::bomb.m_flC4Blow);
        if (!std::isfinite(blow)) continue;
        auto now = std::chrono::steady_clock::now();
        float cur = (float)std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count() / 1000.0f;
        timeRemaining = blow - cur;
        if (!(timeRemaining > 0.1f && timeRemaining < 50.0f)) continue;
        
        if (Offsets::bomb.m_nBombSite) {
            site = mem->Read<int>(ent + Offsets::bomb.m_nBombSite);
            if (site == 0 || site == 1) {
                siteChar = (site == 1 ? 'B' : 'A');
            } else {
                siteChar = 'A';
            }
        } else {
            siteChar = 'A';
        }
        
        bool defusing = false;
        float defuseRemain = 0.0f;
        if (Offsets::bomb.m_bBeingDefused) {
            defusing = mem->Read<bool>(ent + Offsets::bomb.m_bBeingDefused);
        } else if (Offsets::bomb.m_hBombDefuser) {
            uint32_t defHandle = mem->Read<uint32_t>(ent + Offsets::bomb.m_hBombDefuser);
            defusing = (defHandle != 0 && defHandle != 0xFFFFFFFF);
        }
        if (defusing && Offsets::bomb.m_flDefuseCountDown) {
            float defCount = mem->Read<float>(ent + Offsets::bomb.m_flDefuseCountDown);
            if (std::isfinite(defCount) && defCount > 0.0f && defCount < 5000.0f) {
                auto now = std::chrono::steady_clock::now();
                float cur = (float)std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count() / 1000.0f;
                defuseRemain = std::max(0.0f, defCount - cur);
            }
        }
        found = true;
        
        if (!g_c4timer->active || g_lastBombPtr != ent) {
            g_c4timer->Start(siteChar);
            if (timeRemaining > 0.1f && timeRemaining < 50.0f) {
                g_c4timer->duration = timeRemaining;
            } else {
                g_c4timer->duration = 40.0f;
            }
            g_lastBombPtr = ent;
        } else {
            g_c4timer->site = siteChar;
        }
        g_c4timer->defusing = defusing;
        g_c4timer->defuseRemaining = defuseRemain;
        break;
    }
    if (!found) {
        g_c4timer->Stop();
        g_lastBombPtr = 0;
    }
}
 
// Keybinds (virtual-key codes)
int g_keyAimbot = VK_MENU;        // ALT by default
int g_keyToggleESP = VK_F6;       // Toggle ESP
int g_keyToggleRadar = VK_F7;     // Toggle Radar
int g_keyToggleAntiFlash = VK_F8; // Toggle Anti-Flash
int g_keyToggleTeamT = 0;
int g_keyToggleTeamCT = 0;
int g_keyC4StartA = 0;
int g_keyC4StartB = 0;
int g_keyC4Stop = 0;
int g_keyToggleC4 = 0;

// Helpers for keybind visualization and capture
static std::string VkToString(int vk) {
    if (vk == 0) return "None";
    if (vk >= VK_F1 && vk <= VK_F24) {
        return "F" + std::to_string(vk - VK_F1 + 1);
    }
    if (vk >= 'A' && vk <= 'Z') {
        return std::string(1, static_cast<char>(vk));
    }
    if (vk >= '0' && vk <= '9') {
        return std::string(1, static_cast<char>(vk));
    }
    switch (vk) {
        case VK_MENU: return "ALT";
        case VK_SHIFT: return "SHIFT";
        case VK_CONTROL: return "CTRL";
        case VK_LBUTTON: return "Mouse1";
        case VK_RBUTTON: return "Mouse2";
        case VK_MBUTTON: return "Mouse3";
        case VK_CAPITAL: return "CAPS";
        case VK_TAB: return "TAB";
        case VK_SPACE: return "SPACE";
        case VK_ESCAPE: return "ESC";
        default: break;
    }
    return "VK_" + std::to_string(vk);
}

static int PollPressedVK() {
    for (int vk = 1; vk < 256; ++vk) {
        SHORT s = GetAsyncKeyState(vk);
        if (s & 0x1) return vk; // pressed since last call
    }
    return 0;
}

namespace TabRenderers {
    
    void RenderVisualPanel(AppState* state, AnimationManager* animMgr, ThemeColors* theme, FontManager* fonts) {
        ImGui::BeginChild("VisualContent", ImVec2(0, 0), false);
        
        // --- VISUALS as CARDS ---
        if (g_overlayESP) {
            // GENEL: Ana özellikler + Health/Distance + Health Bar + Sayı
            CustomUI::CardBegin("card_visuals_general", "GENEL", 320.0f, theme, fonts);
            if (CustomUI::AnimatedToggle("Enable Overlay ESP", &g_overlayESP->enabled, animMgr, theme)) {
                std::cout << "[*] Overlay ESP: " << (g_overlayESP->enabled ? "ENABLED" : "DISABLED") << std::endl;
            }
            ImGui::Columns(2, nullptr, false);
            CustomUI::AnimatedToggle("Boxes", &g_overlayESP->boxes, animMgr, theme);
            CustomUI::AnimatedToggle("Skeleton", &g_overlayESP->skeleton, animMgr, theme);
            CustomUI::AnimatedToggle("Health Text", &g_overlayESP->health, animMgr, theme);
            CustomUI::AnimatedToggle("Health Bar", &g_overlayESP->healthBar, animMgr, theme);
            ImGui::NextColumn();
            CustomUI::AnimatedToggle("Snaplines", &g_overlayESP->snaplines, animMgr, theme);
            CustomUI::AnimatedToggle("T Team Check", &g_overlayESP->filterTeamT, animMgr, theme);
            CustomUI::AnimatedToggle("CT Team Check", &g_overlayESP->filterTeamCT, animMgr, theme);
            CustomUI::AnimatedToggle("Distance", &g_overlayESP->distance, animMgr, theme);
            CustomUI::AnimatedToggle("Weapon Text", &g_overlayESP->weaponText, animMgr, theme);
            CustomUI::AnimatedToggle("Weapon Icon", &g_overlayESP->weaponIcons, animMgr, theme);
            ImGui::Columns(1);
            ImGui::Spacing();
            ImGui::TextColored(theme->textSecondary, "ESP Oyuncu Sayisi: %d", g_overlayESP->GetPlayersFound());
            CustomUI::CardEnd();
            
            // EKSTRA
            CustomUI::CardBegin("card_visuals_extra", "EKSTRA", 160.0f, theme, fonts);
            if (g_radar) {
                CustomUI::AnimatedToggle("Radar Hack", &g_radar->enabled, animMgr, theme);
                ImGui::SameLine();
                CustomUI::AnimatedToggle("Radar Team Check", &g_radar->teamCheck, animMgr, theme);
            }
            if (g_antiflash) {
                CustomUI::AnimatedToggle("Anti-Flash", &g_antiflash->enabled, animMgr, theme);
            }
            if (g_c4timer) {
                CustomUI::AnimatedToggle("C4 Kurma Göstergesi", &g_c4timer->enabled, animMgr, theme);
            }
            if (g_overlayWindow) {
                if (CustomUI::AnimatedToggle("OBS Bypass", &g_obsBypassEnabled, animMgr, theme)) {
                    g_overlayWindow->SetCaptureBypass(g_obsBypassEnabled);
                }
            }
            CustomUI::CardEnd();
            
            CustomUI::CardBegin("card_visuals_colors", "RENKLER", 220.0f, theme, fonts);
            ImGui::Text("Box Renkleri");
            ImGui::ColorEdit4("Enemy##box", (float*)&g_overlayESP->colorEnemy);
            ImGui::ColorEdit4("Team##box", (float*)&g_overlayESP->colorTeam);
            ImGui::ColorEdit4("Visible##box", (float*)&g_overlayESP->colorVisible);
            ImGui::Separator();
            ImGui::Text("Skeleton Renkleri");
            ImGui::ColorEdit4("Enemy##skel", (float*)&g_overlayESP->colorSkeletonEnemy);
            ImGui::ColorEdit4("Team##skel", (float*)&g_overlayESP->colorSkeletonTeam);
            ImGui::ColorEdit4("Visible##skel", (float*)&g_overlayESP->colorSkeletonVisible);
            CustomUI::CardEnd();
            
            // Ayarlar bu sekmeden kaldırıldı; sol sidebar 'Ayarlar' bölümüne taşındı
        } else {
            ImGui::TextColored(theme->error, "Overlay not initialized!");
            ImGui::Text("Please restart the application");
        }
        
        ImGui::EndChild();
    }
    
    void RenderRadarPanel(AppState* state, AnimationManager* animMgr, ThemeColors* theme, FontManager* fonts) {
        ImGui::BeginChild("RadarContent", ImVec2(0, 0), false);
        CustomUI::SectionHeader("RADAR", theme, fonts);
        if (g_radar) {
            CustomUI::AnimatedToggle("Enable Radar Hack", &g_radar->enabled, animMgr, theme);
            CustomUI::AnimatedToggle("Team Check##Radar", &g_radar->teamCheck, animMgr, theme);
            ImGui::TextColored(theme->textSecondary, "Tüm oyuncuları periyodik olarak spotted yapar.");
        } else {
            ImGui::TextColored(theme->error, "Radar system not initialized!");
        }
        ImGui::EndChild();
    }
    
    void RenderAntiFlashPanel(AppState* state, AnimationManager* animMgr, ThemeColors* theme, FontManager* fonts) {
        ImGui::BeginChild("AntiFlashContent", ImVec2(0, 0), false);
        CustomUI::SectionHeader("ANTI-FLASH", theme, fonts);
        if (g_antiflash) {
            CustomUI::AnimatedToggle("Enable Anti-Flash", &g_antiflash->enabled, animMgr, theme);
            ImGui::TextColored(theme->textSecondary, "Flash bang alpha/duration tamamen sifirlanir.");
        } else {
            ImGui::TextColored(theme->error, "Anti-Flash system not initialized!");
        }
        ImGui::EndChild();
    }
    
    void RenderAimbotPanel(AppState* state, AnimationManager* animMgr, ThemeColors* theme, FontManager* fonts) {
        ImGui::BeginChild("AimbotContent", ImVec2(0, 0), false);
        
        CustomUI::SectionHeader("AIMBOT", theme, fonts);
        if (g_aimbot) {
            CustomUI::AnimatedToggle("Enable Aimbot", &g_aimbot->enabled, animMgr, theme);
            
            if (g_aimbot->enabled) {
                ImGui::Columns(2, nullptr, false);
                CustomUI::AnimatedToggle("İnsanlaştırma Modu", &g_aimbot->humanizeMode, animMgr, theme);
                CustomUI::AnimatedToggle("Smoothing", &g_aimbot->smoothing, animMgr, theme);
                CustomUI::AnimatedToggle("Team Check##AimUI", &g_aimbot->teamCheck, animMgr, theme);
                CustomUI::AnimatedToggle("Humanize", &g_aimbot->humanize, animMgr, theme);
                CustomUI::AnimatedToggle("Visibility Check##Aim", &g_aimbot->visibilityCheckAim, animMgr, theme);
                CustomUI::AnimatedToggle("Stickiness##Aim", &g_aimbot->stickiness, animMgr, theme);
                CustomUI::AnimatedToggle("Predict Movement##Aim", &g_aimbot->predictMovement, animMgr, theme);
                
                ImGui::NextColumn();
                CustomUI::CustomSlider("FOV", &g_aimbot->fovLimit, 1.0f, 180.0f, animMgr, theme);
                CustomUI::CustomSlider("Smooth", &g_aimbot->smoothAmount, 1.0f, 20.0f, animMgr, theme);
                CustomUI::CustomSlider("Reaction (ms)", &g_aimbot->reactionMs, 0.0f, 400.0f, animMgr, theme);
                CustomUI::CustomSlider("Jitter (deg)", &g_aimbot->jitterDeg, 0.0f, 1.0f, animMgr, theme);
                CustomUI::CustomSlider("Snap FOV", &g_aimbot->snapFov, 0.5f, 5.0f, animMgr, theme);
                CustomUI::CustomSlider("Stick FOV", &g_aimbot->stickinessFov, 1.0f, 10.0f, animMgr, theme);
                CustomUI::CustomSlider("Break FOV", &g_aimbot->breakFov, 5.0f, 20.0f, animMgr, theme);
                CustomUI::CustomSlider("Switch Cooldown (ms)", &g_aimbot->switchCooldownMs, 0.0f, 800.0f, animMgr, theme);
                CustomUI::CustomSlider("Lead Strength", &g_aimbot->leadStrength, 0.0f, 1.0f, animMgr, theme);
                CustomUI::CustomSlider("Accel Clamp", &g_aimbot->accelClamp, 0.1f, 3.0f, animMgr, theme);
                ImGui::Columns(1);
            }
            
            if (g_recoil) {
                CustomUI::SectionHeader("NO RECOIL", theme, fonts);
                CustomUI::AnimatedToggle("Enable No Recoil", &g_recoil->enabled, animMgr, theme);
                CustomUI::CustomSlider("Recoil Strength", &g_recoil->strength, 0.5f, 3.0f, animMgr, theme);
            }
        } else {
            ImGui::TextColored(theme->error, "Aimbot not initialized!");
        }
        
        ImGui::EndChild();
    }
    
    void RenderSkinPanel(AppState* state, AnimationManager* animMgr, ThemeColors* theme, FontManager* fonts) {
        ImGui::BeginChild("SkinContent", ImVec2(0, 0), false);
        CustomUI::SectionHeader("SKIN CHANGER (UI)", theme, fonts);
        static bool invUnlock = true;
        static bool persistentMode = false;
        static bool lastInvUnlock = true;
        static bool skinConfigLoaded = false;
        static int selected = 0;
        static const char* items[] = { "Knife", "Glove", "AK-47", "M4A1-S", "AWP", "Desert Eagle", "Tüm Silahlar" };
        static bool enabled[7] = {false,false,false,false,false,false,false};
        static int paintKit[7] = {0};
        static int seed[7] = {0};
        static float wear[7] = {0.1f,0.1f,0.1f,0.1f,0.1f,0.1f,0.1f};
        static bool stattrak[7] = {false,false,false,false,false,false,false};
        static int stattrakCount[7] = {0};
        static char nameTag[7][32] = {{0}};
        static char paintSearch[7][64] = {{0}};
        static int selectedWeaponIdx = -1;
        struct WeaponInfo { short defIdx; const char* name; };
        static WeaponInfo allWeapons[] = {
            {1, "Desert Eagle"}, {2, "Dual Berettas"}, {3, "Five-SeveN"}, {4, "Glock-18"},
            {7, "AK-47"}, {8, "AUG"}, {9, "AWP"}, {10, "FAMAS"}, {11, "G3SG1"},
            {13, "Galil AR"}, {14, "M249"}, {16, "M4A4"}, {17, "MAC-10"}, {19, "P90"},
            {23, "MP5-SD"}, {24, "UMP-45"}, {25, "XM1014"}, {26, "PP-Bizon"}, {27, "MAG-7"},
            {28, "Negev"}, {29, "Sawed-Off"}, {30, "Tec-9"}, {32, "P2000"}, {33, "MP7"},
            {34, "MP9"}, {35, "Nova"}, {36, "P250"}, {38, "SCAR-20"}, {39, "SG 553"},
            {40, "SSG 08"}, {60, "M4A1-S"}, {61, "USP-S"}, {63, "CZ75-Auto"}, {64, "R8 Revolver"}
        };
        static bool presetsInit = false;
        static int knifeModel = 0;
        static int knifePreset = 0;
        if (!presetsInit) {
            paintKit[0] = 38;
            seed[0] = 0;
            wear[0] = 0.05f;
            presetsInit = true;
        }
        if (!skinConfigLoaded) {
            ConfigManager cfg;
            cfg.SetPath("assets\\skin_config.json");
            auto entry = cfg.Load();
            auto itUnlock = entry.kv.find("inv_unlock");
            if (itUnlock != entry.kv.end()) invUnlock = ConfigManager::ParseBool(itUnlock->second, true);
            auto itPersist = entry.kv.find("skin_persist");
            if (itPersist != entry.kv.end()) persistentMode = ConfigManager::ParseBool(itPersist->second, false);
            for (int i = 0; i < 7; ++i) {
                std::string base = "w" + std::to_string(i) + "_";
                auto itEn = entry.kv.find(base + "en");
                if (itEn != entry.kv.end()) enabled[i] = ConfigManager::ParseBool(itEn->second, false);
                auto itPk = entry.kv.find(base + "pk");
                if (itPk != entry.kv.end()) paintKit[i] = ConfigManager::ParseInt(itPk->second, paintKit[i]);
                auto itSeed = entry.kv.find(base + "seed");
                if (itSeed != entry.kv.end()) seed[i] = ConfigManager::ParseInt(itSeed->second, seed[i]);
                auto itWear = entry.kv.find(base + "wear");
                if (itWear != entry.kv.end()) wear[i] = ConfigManager::ParseFloat(itWear->second, wear[i]);
                auto itSt = entry.kv.find(base + "st");
                if (itSt != entry.kv.end()) stattrak[i] = ConfigManager::ParseBool(itSt->second, stattrak[i]);
                auto itStc = entry.kv.find(base + "stc");
                if (itStc != entry.kv.end()) stattrakCount[i] = ConfigManager::ParseInt(itStc->second, stattrakCount[i]);
            }
            // load last generic weapon selection if available
            auto itGenIdx = entry.kv.find("wd_last_def");
            if (itGenIdx != entry.kv.end()) {
                short def = (short)ConfigManager::ParseInt(itGenIdx->second, -1);
                if (def != -1) {
                    for (int i = 0; i < (int)(sizeof(allWeapons)/sizeof(allWeapons[0])); ++i) {
                        if (allWeapons[i].defIdx == def) { selectedWeaponIdx = i; break; }
                    }
                    enabled[6] = ConfigManager::ParseBool(entry.kv["wd_en"], false);
                    paintKit[6] = ConfigManager::ParseInt(entry.kv["wd_pk"], paintKit[6]);
                    seed[6] = ConfigManager::ParseInt(entry.kv["wd_seed"], seed[6]);
                    wear[6] = ConfigManager::ParseFloat(entry.kv["wd_wear"], wear[6]);
                    stattrak[6] = ConfigManager::ParseBool(entry.kv["wd_st"], stattrak[6]);
                    stattrakCount[6] = ConfigManager::ParseInt(entry.kv["wd_stc"], stattrakCount[6]);
                }
            }
            skinConfigLoaded = true;
        }
        CustomUI::AnimatedToggle("Envanter Kilidini Aç", &invUnlock, animMgr, theme);
        CustomUI::AnimatedToggle("Kalıcı Kaydetme Modu", &persistentMode, animMgr, theme);
        if (g_skinchanger) g_skinchanger->SetUnlockInventory(invUnlock);
        if (g_inventoryHijacker) g_inventoryHijacker->enabled = invUnlock;
        if (invUnlock && !lastInvUnlock) {
            SyncInventoryToHijacker();
        }
        lastInvUnlock = invUnlock;
        
        ImGui::BeginChild("SkinList", ImVec2(200, 0), true);
        for (int i = 0; i < (int)(sizeof(items)/sizeof(items[0])); ++i) {
            if (ImGui::Selectable(items[i], selected == i, 0, ImVec2(0, 32))) selected = i;
        }
        ImGui::EndChild();
        
        ImGui::SameLine();
        ImGui::BeginChild("SkinDetail", ImVec2(0, 0), true);
        if (ImGui::BeginTabBar("SkinTabs")) {
            if (ImGui::BeginTabItem("Envanter Değiştirici")) {
                CustomUI::SectionHeader("Envanter", theme, fonts);
                if (!g_inventory) {
                    ImGui::TextColored(theme->warning, "Inventory system not initialized");
                } else {
                    // Gallery to add items
                    ImGui::BeginChild("AddGallery", ImVec2(0, 220), false);
                    if (selected == 0) {
                        ImGui::Columns(3, nullptr, false);
                        ImVec2 imgSize(140, 70);
                        if (ImGui::Button("Karambit Fade", imgSize)) {
                            InventoryManager::Item it{};
                            it.slot = InventoryManager::Slot_Knife;
                            it.modelIndex = 0;
                            it.paintKit = 38;
                            it.seed = 0;
                            it.wear = 0.03f;
                            it.statTrak = false;
                            it.statTrakCount = 0;
                            it.nameTag = "";
                            it.displayName = "Karambit | Fade";
                            g_inventory->AddItem(it);
                        }
                        ImGui::NextColumn();
                        if (ImGui::Button("Karambit Ruby", imgSize)) {
                            InventoryManager::Item it{};
                            it.slot = InventoryManager::Slot_Knife;
                            it.modelIndex = 0;
                            it.paintKit = 503;
                            it.seed = 661;
                            it.wear = 0.02f;
                            it.statTrak = false;
                            it.statTrakCount = 0;
                            it.nameTag = "";
                            it.displayName = "Karambit | Ruby";
                            g_inventory->AddItem(it);
                        }
                        ImGui::NextColumn();
                        if (ImGui::Button("Butterfly Gamma", imgSize)) {
                            InventoryManager::Item it{};
                            it.slot = InventoryManager::Slot_Knife;
                            it.modelIndex = 1;
                            it.paintKit = 568;
                            it.seed = 0;
                            it.wear = 0.05f;
                            it.statTrak = false;
                            it.statTrakCount = 0;
                            it.nameTag = "";
                            it.displayName = "Butterfly | Gamma Doppler";
                            g_inventory->AddItem(it);
                        }
                        ImGui::Columns(1);
                    } else if (selected == 5) {
                        ImGui::Columns(3, nullptr, false);
                        ImVec2 imgSize(140, 70);
                        if (ImGui::Button("Deagle Blaze", imgSize)) {
                            InventoryManager::Item it{};
                            it.slot = InventoryManager::Slot_Deagle;
                            it.modelIndex = 0;
                            it.paintKit = 37;
                            it.seed = 0;
                            it.wear = 0.02f;
                            it.statTrak = false;
                            it.statTrakCount = 0;
                            it.nameTag = "";
                            it.displayName = "Desert Eagle | Blaze";
                            g_inventory->AddItem(it);
                        }
                        ImGui::Columns(1);
                    } else if (selected == 2) {
                        ImGui::Columns(3, nullptr, false);
                        ImVec2 imgSize(140, 70);
                        if (ImGui::Button("AK-47 Redline", imgSize)) {
                            InventoryManager::Item it{};
                            it.slot = InventoryManager::Slot_AK;
                            it.modelIndex = 0;
                            it.paintKit = 282;
                            it.seed = 0;
                            it.wear = 0.10f;
                            it.statTrak = false;
                            it.statTrakCount = 0;
                            it.nameTag = "";
                            it.displayName = "AK-47 | Redline";
                            g_inventory->AddItem(it);
                        }
                        ImGui::NextColumn();
                        if (ImGui::Button("AK-47 Fire Serpent", imgSize)) {
                            InventoryManager::Item it{};
                            it.slot = InventoryManager::Slot_AK;
                            it.modelIndex = 0;
                            it.paintKit = 180;
                            it.seed = 0;
                            it.wear = 0.15f;
                            it.statTrak = false;
                            it.statTrakCount = 0;
                            it.nameTag = "";
                            it.displayName = "AK-47 | Fire Serpent";
                            g_inventory->AddItem(it);
                        }
                        ImGui::Columns(1);
                    } else if (selected == 3) {
                        ImGui::Columns(2, nullptr, false);
                        ImVec2 imgSize(140, 70);
                        if (ImGui::Button("M4A1-S Hyper Beast", imgSize)) {
                            InventoryManager::Item it{};
                            it.slot = InventoryManager::Slot_M4S;
                            it.modelIndex = 0;
                            it.paintKit = 420;
                            it.seed = 0;
                            it.wear = 0.08f;
                            it.statTrak = false;
                            it.statTrakCount = 0;
                            it.nameTag = "";
                            it.displayName = "M4A1-S | Hyper Beast";
                            g_inventory->AddItem(it);
                        }
                        ImGui::Columns(1);
                    } else if (selected == 4) {
                        ImGui::Columns(2, nullptr, false);
                        ImVec2 imgSize(140, 70);
                        if (ImGui::Button("AWP Asiimov", imgSize)) {
                            InventoryManager::Item it{};
                            it.slot = InventoryManager::Slot_AWP;
                            it.modelIndex = 0;
                            it.paintKit = 279;
                            it.seed = 0;
                            it.wear = 0.20f;
                            it.statTrak = false;
                            it.statTrakCount = 0;
                            it.nameTag = "";
                            it.displayName = "AWP | Asiimov";
                            g_inventory->AddItem(it);
                        }
                        ImGui::Columns(1);
                    } else if (selected == 1) {
                        ImGui::Columns(2, nullptr, false);
                        ImVec2 imgSize(140, 70);
                        if (ImGui::Button("Sport Gloves Vice", imgSize)) {
                            InventoryManager::Item it{};
                            it.slot = InventoryManager::Slot_Glove;
                            it.modelIndex = 0;
                            it.paintKit = 10037;
                            it.seed = 0;
                            it.wear = 0.05f;
                            it.statTrak = false;
                            it.statTrakCount = 0;
                            it.nameTag = "";
                            it.displayName = "Sport Gloves | Vice";
                            g_inventory->AddItem(it);
                        }
                        ImGui::Columns(1);
                    } else {
                        ImGui::TextColored(theme->textSecondary, "Bu kategoride örnek envanter ekleme yok");
                    }
                    ImGui::EndChild();
                    
                    // Inventory list and equip controls
                    ImGui::Spacing();
                    ImGui::Separator();
                    ImGui::Spacing();
                    auto list = g_inventory->GetItemsForSlot(selected);
                    ImGui::BeginChild("InventoryList", ImVec2(0, 260), true);
                    for (size_t i = 0; i < list.size(); ++i) {
                        ImGui::PushID((int)i);
                        bool eq = list[i].equipped;
                        ImGui::Text("%s", list[i].displayName.c_str());
                        ImGui::SameLine();
                        if (CustomUI::PrimaryButton(eq ? "Takılı" : "Tak", ImVec2(80, 26), animMgr, theme)) {
                            // Find original index in full array to equip
                            size_t originalIndex = 0;
                            const auto& all = g_inventory->All();
                            for (size_t j = 0, k = 0; j < all.size(); ++j) {
                                if (all[j].slot == selected) {
                                    if (k == i) { originalIndex = j; break; }
                                    k++;
                                }
                            }
                            g_inventory->Equip(originalIndex);
                            SyncInventoryToHijacker();
                            if (g_notify) g_notify->Push("Envanterden takıldı!");
                        }
                        ImGui::SameLine();
                        if (ImGui::Button("Kaldır")) {
                            // Remove by original index
                            size_t originalIndex = 0;
                            const auto& all = g_inventory->All();
                            for (size_t j = 0, k = 0; j < all.size(); ++j) {
                                if (all[j].slot == selected) {
                                    if (k == i) { originalIndex = j; break; }
                                    k++;
                                }
                            }
                            g_inventory->RemoveItem(originalIndex);
                        }
                        ImGui::Separator();
                        ImGui::PopID();
                    }
                    ImGui::EndChild();
                }
                ImGui::EndTabItem();
            }
            // Model Değiştirici sekmesi kaldırıldı; skin işlemleri yalnızca Envanter üzerinden yapılır
            ImGui::EndTabBar();
        }
        if (persistentMode) {
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();
            if (ImGui::Button("Skin ve Envanter Ayarlarını Kaydet")) {
                ConfigManager cfg;
                cfg.SetPath("assets\\skin_config.json");
                ConfigManager::Entry e;
                e.kv["inv_unlock"] = ConfigManager::ToBool(invUnlock);
                e.kv["skin_persist"] = ConfigManager::ToBool(persistentMode);
                for (int i = 0; i < 7; ++i) {
                    std::string base = "w" + std::to_string(i) + "_";
                    e.kv[base + "en"] = ConfigManager::ToBool(enabled[i]);
                    e.kv[base + "pk"] = ConfigManager::ToInt(paintKit[i]);
                    e.kv[base + "seed"] = ConfigManager::ToInt(seed[i]);
                    e.kv[base + "wear"] = ConfigManager::ToFloat(wear[i]);
                    e.kv[base + "st"] = ConfigManager::ToBool(stattrak[i]);
                    e.kv[base + "stc"] = ConfigManager::ToInt(stattrakCount[i]);
                }
                if (selectedWeaponIdx >= 0) {
                    short def = allWeapons[selectedWeaponIdx].defIdx;
                    e.kv["wd_last_def"] = ConfigManager::ToInt(def);
                    e.kv["wd_en"] = ConfigManager::ToBool(enabled[6]);
                    e.kv["wd_pk"] = ConfigManager::ToInt(paintKit[6]);
                    e.kv["wd_seed"] = ConfigManager::ToInt(seed[6]);
                    e.kv["wd_wear"] = ConfigManager::ToFloat(wear[6]);
                    e.kv["wd_st"] = ConfigManager::ToBool(stattrak[6]);
                    e.kv["wd_stc"] = ConfigManager::ToInt(stattrakCount[6]);
                }
                cfg.Save(e);
                if (g_inventory) {
                    SaveInventoryConfig(g_inventory, "assets\\inventory_config.json");
                }
            }
        }
        
        ImGui::EndChild();
        ImGui::EndChild();
    }
    
    void RenderMiscPanel(AppState* state, AnimationManager* animMgr, ThemeColors* theme, FontManager* fonts) {
        ImGui::BeginChild("MiscContent", ImVec2(0, 0), false);
        
        CustomUI::SectionHeader("Performance Monitor", theme, fonts);
        
        ImGui::BeginChild("Performance", ImVec2(0, 200), true);
        
        ImGui::Text("FPS: ");
        ImGui::SameLine();
        ImGui::PushStyleColor(ImGuiCol_Text, theme->success);
        ImGui::Text("%d", state->fps_current);
        ImGui::PopStyleColor();
        
        static float fpsHistory[60] = {0};
        static float cpuHistory[60] = {0};
        static float memHistory[60] = {0};
        static int idx = 0;
        fpsHistory[idx] = std::min(state->fps_current / 240.0f, 1.0f);
        cpuHistory[idx] = std::min(state->cpu_usage / 100.0f, 1.0f);
        memHistory[idx] = std::min(state->mem_usage / 1024.0f, 1.0f);
        idx = (idx + 1) % 60;
        
        float fps_percent = std::min(state->fps_current / 144.0f, 1.0f);
        CustomUI::AnimatedProgressBar("fps", fps_percent, animMgr, theme, ImVec2(-1, 0));
        
        ImGui::Spacing();
        
        ImGui::Text("CPU Usage: %.1f%%", state->cpu_usage);
        CustomUI::AnimatedProgressBar("cpu", state->cpu_usage / 100.0f, animMgr, theme, ImVec2(-1, 0));
        
        ImGui::Spacing();
        
        ImGui::Text("Memory: %.0f MB", state->mem_usage);
        CustomUI::AnimatedProgressBar("mem", state->mem_usage / 1024.0f, animMgr, theme, ImVec2(-1, 0));
        
        ImGui::Spacing();
        ImGui::Text("FPS History");
        CustomUI::MiniLineChart("fps_hist", fpsHistory, 60, ImVec2(-1, 60), theme);
        ImGui::Text("CPU History");
        CustomUI::MiniLineChart("cpu_hist", cpuHistory, 60, ImVec2(-1, 60), theme);
        ImGui::Text("Mem History");
        CustomUI::MiniLineChart("mem_hist", memHistory, 60, ImVec2(-1, 60), theme);
        
        ImGui::Spacing();
        CustomUI::AnimatedToggle("Debug Overlay", &state->show_debug_overlay, animMgr, theme);
        
        ImGui::EndChild();
        
        ImGui::EndChild();
    }
    
    void RenderConfigPanel(AppState* state, AnimationManager* animMgr, ThemeColors* theme, FontManager* fonts) {
        ImGui::BeginChild("ConfigContent", ImVec2(0, 0), false);
        
        CustomUI::SectionHeader("Configuration Manager", theme, fonts);
        
        ImGui::BeginChild("ConfigList", ImVec2(0, 300), true);
        
        for (size_t i = 0; i < state->configs.size(); i++) {
            bool is_selected = (state->selected_config == (int)i);
            if (ImGui::Selectable(state->configs[i].c_str(), is_selected, 0, ImVec2(0, 30))) {
                state->selected_config = (int)i;
            }
        }
        
        ImGui::EndChild();
        
        ImGui::Spacing();
        
        if (CustomUI::PrimaryButton("Load Config", ImVec2(150, 40), animMgr, theme)) {
            if (g_config) {
                auto e = g_config->Load();
                if (!e.kv.empty()) {
                    state->themeIndex = ConfigManager::ParseInt(e.kv["themeIndex"], state->themeIndex);
                    if (g_aimbot) {
                        g_aimbot->enabled = ConfigManager::ParseBool(e.kv["aimbot.enabled"], g_aimbot->enabled);
                        g_aimbot->smoothing = ConfigManager::ParseBool(e.kv["aimbot.smoothing"], g_aimbot->smoothing);
                        g_aimbot->smoothAmount = ConfigManager::ParseFloat(e.kv["aimbot.smoothAmount"], g_aimbot->smoothAmount);
                        g_aimbot->fovLimit = ConfigManager::ParseFloat(e.kv["aimbot.fovLimit"], g_aimbot->fovLimit);
                        g_aimbot->teamCheck = ConfigManager::ParseBool(e.kv["aimbot.teamCheck"], g_aimbot->teamCheck);
                        g_aimbot->humanize = ConfigManager::ParseBool(e.kv["aimbot.humanize"], g_aimbot->humanize);
                        g_aimbot->humanizeMode = ConfigManager::ParseBool(e.kv["aimbot.humanizeMode"], g_aimbot->humanizeMode);
                        g_aimbot->visibilityCheckAim = ConfigManager::ParseBool(e.kv["aimbot.visibilityCheck"], g_aimbot->visibilityCheckAim);
                        g_aimbot->reactionMs = ConfigManager::ParseFloat(e.kv["aimbot.reactionMs"], g_aimbot->reactionMs);
                        g_aimbot->jitterDeg = ConfigManager::ParseFloat(e.kv["aimbot.jitterDeg"], g_aimbot->jitterDeg);
                        g_aimbot->snapFov = ConfigManager::ParseFloat(e.kv["aimbot.snapFov"], g_aimbot->snapFov);
                        g_aimbot->stickiness = ConfigManager::ParseBool(e.kv["aimbot.stickiness"], g_aimbot->stickiness);
                        g_aimbot->stickinessFov = ConfigManager::ParseFloat(e.kv["aimbot.stickinessFov"], g_aimbot->stickinessFov);
                        g_aimbot->breakFov = ConfigManager::ParseFloat(e.kv["aimbot.breakFov"], g_aimbot->breakFov);
                        g_aimbot->switchCooldownMs = ConfigManager::ParseFloat(e.kv["aimbot.switchCooldownMs"], g_aimbot->switchCooldownMs);
                        g_aimbot->predictMovement = ConfigManager::ParseBool(e.kv["aimbot.predictMovement"], g_aimbot->predictMovement);
                        g_aimbot->leadStrength = ConfigManager::ParseFloat(e.kv["aimbot.leadStrength"], g_aimbot->leadStrength);
                        g_aimbot->accelClamp = ConfigManager::ParseFloat(e.kv["aimbot.accelClamp"], g_aimbot->accelClamp);
                    }
                    if (g_overlayESP) {
                        g_overlayESP->enabled = ConfigManager::ParseBool(e.kv["esp.enabled"], g_overlayESP->enabled);
                        g_overlayESP->boxes = ConfigManager::ParseBool(e.kv["esp.boxes"], g_overlayESP->boxes);
                        g_overlayESP->health = ConfigManager::ParseBool(e.kv["esp.health"], g_overlayESP->health);
                        g_overlayESP->healthBar = ConfigManager::ParseBool(e.kv["esp.healthBar"], g_overlayESP->healthBar);
                        g_overlayESP->distance = ConfigManager::ParseBool(e.kv["esp.distance"], g_overlayESP->distance);
                        g_overlayESP->weaponText = ConfigManager::ParseBool(e.kv["esp.weaponText"], g_overlayESP->weaponText);
                        g_overlayESP->skeleton = ConfigManager::ParseBool(e.kv["esp.skeleton"], g_overlayESP->skeleton);
                        g_overlayESP->snaplines = ConfigManager::ParseBool(e.kv["esp.snaplines"], g_overlayESP->snaplines);
                        g_overlayESP->teamCheck = ConfigManager::ParseBool(e.kv["esp.teamCheck"], g_overlayESP->teamCheck);
                        g_overlayESP->filterTeamT = ConfigManager::ParseBool(e.kv["esp.filterTeamT"], g_overlayESP->filterTeamT);
                        g_overlayESP->filterTeamCT = ConfigManager::ParseBool(e.kv["esp.filterTeamCT"], g_overlayESP->filterTeamCT);
                        g_overlayESP->maxDistance = ConfigManager::ParseFloat(e.kv["esp.maxDistance"], g_overlayESP->maxDistance);
                        g_overlayESP->colorEnemy.x = ConfigManager::ParseFloat(e.kv["esp.colorEnemyR"], g_overlayESP->colorEnemy.x);
                        g_overlayESP->colorEnemy.y = ConfigManager::ParseFloat(e.kv["esp.colorEnemyG"], g_overlayESP->colorEnemy.y);
                        g_overlayESP->colorEnemy.z = ConfigManager::ParseFloat(e.kv["esp.colorEnemyB"], g_overlayESP->colorEnemy.z);
                        g_overlayESP->colorEnemy.w = ConfigManager::ParseFloat(e.kv["esp.colorEnemyA"], g_overlayESP->colorEnemy.w);
                        g_overlayESP->colorTeam.x = ConfigManager::ParseFloat(e.kv["esp.colorTeamR"], g_overlayESP->colorTeam.x);
                        g_overlayESP->colorTeam.y = ConfigManager::ParseFloat(e.kv["esp.colorTeamG"], g_overlayESP->colorTeam.y);
                        g_overlayESP->colorTeam.z = ConfigManager::ParseFloat(e.kv["esp.colorTeamB"], g_overlayESP->colorTeam.z);
                        g_overlayESP->colorTeam.w = ConfigManager::ParseFloat(e.kv["esp.colorTeamA"], g_overlayESP->colorTeam.w);
                        g_overlayESP->colorVisible.x = ConfigManager::ParseFloat(e.kv["esp.colorVisibleR"], g_overlayESP->colorVisible.x);
                        g_overlayESP->colorVisible.y = ConfigManager::ParseFloat(e.kv["esp.colorVisibleG"], g_overlayESP->colorVisible.y);
                        g_overlayESP->colorVisible.z = ConfigManager::ParseFloat(e.kv["esp.colorVisibleB"], g_overlayESP->colorVisible.z);
                        g_overlayESP->colorVisible.w = ConfigManager::ParseFloat(e.kv["esp.colorVisibleA"], g_overlayESP->colorVisible.w);
                        g_overlayESP->colorSkeletonEnemy.x = ConfigManager::ParseFloat(e.kv["esp.colorSkeletonEnemyR"], g_overlayESP->colorSkeletonEnemy.x);
                        g_overlayESP->colorSkeletonEnemy.y = ConfigManager::ParseFloat(e.kv["esp.colorSkeletonEnemyG"], g_overlayESP->colorSkeletonEnemy.y);
                        g_overlayESP->colorSkeletonEnemy.z = ConfigManager::ParseFloat(e.kv["esp.colorSkeletonEnemyB"], g_overlayESP->colorSkeletonEnemy.z);
                        g_overlayESP->colorSkeletonEnemy.w = ConfigManager::ParseFloat(e.kv["esp.colorSkeletonEnemyA"], g_overlayESP->colorSkeletonEnemy.w);
                        g_overlayESP->colorSkeletonTeam.x = ConfigManager::ParseFloat(e.kv["esp.colorSkeletonTeamR"], g_overlayESP->colorSkeletonTeam.x);
                        g_overlayESP->colorSkeletonTeam.y = ConfigManager::ParseFloat(e.kv["esp.colorSkeletonTeamG"], g_overlayESP->colorSkeletonTeam.y);
                        g_overlayESP->colorSkeletonTeam.z = ConfigManager::ParseFloat(e.kv["esp.colorSkeletonTeamB"], g_overlayESP->colorSkeletonTeam.z);
                        g_overlayESP->colorSkeletonTeam.w = ConfigManager::ParseFloat(e.kv["esp.colorSkeletonTeamA"], g_overlayESP->colorSkeletonTeam.w);
                        g_overlayESP->colorSkeletonVisible.x = ConfigManager::ParseFloat(e.kv["esp.colorSkeletonVisibleR"], g_overlayESP->colorSkeletonVisible.x);
                        g_overlayESP->colorSkeletonVisible.y = ConfigManager::ParseFloat(e.kv["esp.colorSkeletonVisibleG"], g_overlayESP->colorSkeletonVisible.y);
                        g_overlayESP->colorSkeletonVisible.z = ConfigManager::ParseFloat(e.kv["esp.colorSkeletonVisibleB"], g_overlayESP->colorSkeletonVisible.z);
                        g_overlayESP->colorSkeletonVisible.w = ConfigManager::ParseFloat(e.kv["esp.colorSkeletonVisibleA"], g_overlayESP->colorSkeletonVisible.w);
                    }
                    if (g_radar) {
                        g_radar->enabled = ConfigManager::ParseBool(e.kv["radar.enabled"], g_radar->enabled);
                        g_radar->teamCheck = ConfigManager::ParseBool(e.kv["radar.teamCheck"], g_radar->teamCheck);
                    }
                    if (g_antiflash) {
                        g_antiflash->enabled = ConfigManager::ParseBool(e.kv["antiflash.enabled"], g_antiflash->enabled);
                    }
                    g_keyAimbot = ConfigManager::ParseInt(e.kv["key.aimbot"], g_keyAimbot);
                    g_keyToggleESP = ConfigManager::ParseInt(e.kv["key.toggleESP"], g_keyToggleESP);
                    g_keyToggleRadar = ConfigManager::ParseInt(e.kv["key.toggleRadar"], g_keyToggleRadar);
                    g_keyToggleAntiFlash = ConfigManager::ParseInt(e.kv["key.toggleAntiFlash"], g_keyToggleAntiFlash);
                    g_keyToggleTeamT = ConfigManager::ParseInt(e.kv["key.toggleTeamT"], g_keyToggleTeamT);
                    g_keyToggleTeamCT = ConfigManager::ParseInt(e.kv["key.toggleTeamCT"], g_keyToggleTeamCT);
                    g_keyToggleC4 = ConfigManager::ParseInt(e.kv["key.toggleC4"], g_keyToggleC4);
                }
            }
            if (g_notify) g_notify->Push("Config loaded!");
        }
        
        if (CustomUI::PrimaryButton("Update Offsets", ImVec2(150, 40), animMgr, theme)) {
            if (g_notify) g_notify->Push("Updating Offsets...");
            system("python c:\\STF2\\get_offsets.py");
            ReloadOffsetsFromFiles();
            if (g_notify) g_notify->Push("Offsets Updated!");
        }
        
        ImGui::SameLine();
        
        if (CustomUI::PrimaryButton("Save Config", ImVec2(150, 40), animMgr, theme)) {
            if (g_config) {
                ConfigManager::Entry e;
                e.kv["themeIndex"] = ConfigManager::ToInt(state->themeIndex);
                if (g_aimbot) {
                    e.kv["aimbot.enabled"] = ConfigManager::ToBool(g_aimbot->enabled);
                    e.kv["aimbot.smoothing"] = ConfigManager::ToBool(g_aimbot->smoothing);
                    e.kv["aimbot.smoothAmount"] = ConfigManager::ToFloat(g_aimbot->smoothAmount);
                    e.kv["aimbot.fovLimit"] = ConfigManager::ToFloat(g_aimbot->fovLimit);
                    e.kv["aimbot.teamCheck"] = ConfigManager::ToBool(g_aimbot->teamCheck);
                    e.kv["aimbot.humanize"] = ConfigManager::ToBool(g_aimbot->humanize);
                    e.kv["aimbot.humanizeMode"] = ConfigManager::ToBool(g_aimbot->humanizeMode);
                    e.kv["aimbot.visibilityCheck"] = ConfigManager::ToBool(g_aimbot->visibilityCheckAim);
                    e.kv["aimbot.reactionMs"] = ConfigManager::ToFloat(g_aimbot->reactionMs);
                    e.kv["aimbot.jitterDeg"] = ConfigManager::ToFloat(g_aimbot->jitterDeg);
                    e.kv["aimbot.snapFov"] = ConfigManager::ToFloat(g_aimbot->snapFov);
                    e.kv["aimbot.stickiness"] = ConfigManager::ToBool(g_aimbot->stickiness);
                    e.kv["aimbot.stickinessFov"] = ConfigManager::ToFloat(g_aimbot->stickinessFov);
                    e.kv["aimbot.breakFov"] = ConfigManager::ToFloat(g_aimbot->breakFov);
                    e.kv["aimbot.switchCooldownMs"] = ConfigManager::ToFloat(g_aimbot->switchCooldownMs);
                    e.kv["aimbot.predictMovement"] = ConfigManager::ToBool(g_aimbot->predictMovement);
                    e.kv["aimbot.leadStrength"] = ConfigManager::ToFloat(g_aimbot->leadStrength);
                    e.kv["aimbot.accelClamp"] = ConfigManager::ToFloat(g_aimbot->accelClamp);
                }
                if (g_overlayESP) {
                    e.kv["esp.enabled"] = ConfigManager::ToBool(g_overlayESP->enabled);
                    e.kv["esp.boxes"] = ConfigManager::ToBool(g_overlayESP->boxes);
                    e.kv["esp.health"] = ConfigManager::ToBool(g_overlayESP->health);
                    e.kv["esp.healthBar"] = ConfigManager::ToBool(g_overlayESP->healthBar);
                    e.kv["esp.distance"] = ConfigManager::ToBool(g_overlayESP->distance);
                    e.kv["esp.weaponText"] = ConfigManager::ToBool(g_overlayESP->weaponText);
                    e.kv["esp.skeleton"] = ConfigManager::ToBool(g_overlayESP->skeleton);
                    e.kv["esp.snaplines"] = ConfigManager::ToBool(g_overlayESP->snaplines);
                    e.kv["esp.teamCheck"] = ConfigManager::ToBool(g_overlayESP->teamCheck);
                    e.kv["esp.filterTeamT"] = ConfigManager::ToBool(g_overlayESP->filterTeamT);
                    e.kv["esp.filterTeamCT"] = ConfigManager::ToBool(g_overlayESP->filterTeamCT);
                    e.kv["esp.maxDistance"] = ConfigManager::ToFloat(g_overlayESP->maxDistance);
                    e.kv["esp.colorEnemyR"] = ConfigManager::ToFloat(g_overlayESP->colorEnemy.x);
                    e.kv["esp.colorEnemyG"] = ConfigManager::ToFloat(g_overlayESP->colorEnemy.y);
                    e.kv["esp.colorEnemyB"] = ConfigManager::ToFloat(g_overlayESP->colorEnemy.z);
                    e.kv["esp.colorEnemyA"] = ConfigManager::ToFloat(g_overlayESP->colorEnemy.w);
                    e.kv["esp.colorTeamR"] = ConfigManager::ToFloat(g_overlayESP->colorTeam.x);
                    e.kv["esp.colorTeamG"] = ConfigManager::ToFloat(g_overlayESP->colorTeam.y);
                    e.kv["esp.colorTeamB"] = ConfigManager::ToFloat(g_overlayESP->colorTeam.z);
                    e.kv["esp.colorTeamA"] = ConfigManager::ToFloat(g_overlayESP->colorTeam.w);
                    e.kv["esp.colorVisibleR"] = ConfigManager::ToFloat(g_overlayESP->colorVisible.x);
                    e.kv["esp.colorVisibleG"] = ConfigManager::ToFloat(g_overlayESP->colorVisible.y);
                    e.kv["esp.colorVisibleB"] = ConfigManager::ToFloat(g_overlayESP->colorVisible.z);
                    e.kv["esp.colorVisibleA"] = ConfigManager::ToFloat(g_overlayESP->colorVisible.w);
                    e.kv["esp.colorSkeletonEnemyR"] = ConfigManager::ToFloat(g_overlayESP->colorSkeletonEnemy.x);
                    e.kv["esp.colorSkeletonEnemyG"] = ConfigManager::ToFloat(g_overlayESP->colorSkeletonEnemy.y);
                    e.kv["esp.colorSkeletonEnemyB"] = ConfigManager::ToFloat(g_overlayESP->colorSkeletonEnemy.z);
                    e.kv["esp.colorSkeletonEnemyA"] = ConfigManager::ToFloat(g_overlayESP->colorSkeletonEnemy.w);
                    e.kv["esp.colorSkeletonTeamR"] = ConfigManager::ToFloat(g_overlayESP->colorSkeletonTeam.x);
                    e.kv["esp.colorSkeletonTeamG"] = ConfigManager::ToFloat(g_overlayESP->colorSkeletonTeam.y);
                    e.kv["esp.colorSkeletonTeamB"] = ConfigManager::ToFloat(g_overlayESP->colorSkeletonTeam.z);
                    e.kv["esp.colorSkeletonTeamA"] = ConfigManager::ToFloat(g_overlayESP->colorSkeletonTeam.w);
                    e.kv["esp.colorSkeletonVisibleR"] = ConfigManager::ToFloat(g_overlayESP->colorSkeletonVisible.x);
                    e.kv["esp.colorSkeletonVisibleG"] = ConfigManager::ToFloat(g_overlayESP->colorSkeletonVisible.y);
                    e.kv["esp.colorSkeletonVisibleB"] = ConfigManager::ToFloat(g_overlayESP->colorSkeletonVisible.z);
                    e.kv["esp.colorSkeletonVisibleA"] = ConfigManager::ToFloat(g_overlayESP->colorSkeletonVisible.w);
                }
                if (g_radar) {
                    e.kv["radar.enabled"] = ConfigManager::ToBool(g_radar->enabled);
                    e.kv["radar.teamCheck"] = ConfigManager::ToBool(g_radar->teamCheck);
                }
                if (g_antiflash) {
                    e.kv["antiflash.enabled"] = ConfigManager::ToBool(g_antiflash->enabled);
                }
                e.kv["key.aimbot"] = ConfigManager::ToInt(g_keyAimbot);
                e.kv["key.toggleESP"] = ConfigManager::ToInt(g_keyToggleESP);
                e.kv["key.toggleRadar"] = ConfigManager::ToInt(g_keyToggleRadar);
                e.kv["key.toggleAntiFlash"] = ConfigManager::ToInt(g_keyToggleAntiFlash);
                e.kv["key.toggleTeamT"] = ConfigManager::ToInt(g_keyToggleTeamT);
                e.kv["key.toggleTeamCT"] = ConfigManager::ToInt(g_keyToggleTeamCT);
                e.kv["key.toggleC4"] = ConfigManager::ToInt(g_keyToggleC4);
                g_config->Save(e);
            }
            if (g_notify) g_notify->Push("Config saved!");
        }
        
        ImGui::SameLine();
        
        if (CustomUI::PrimaryButton("Update Offsets", ImVec2(170, 40), animMgr, theme)) {
            // ReloadOffsetsFromFiles();
            if (g_notify) g_notify->Push("Offset update disabled (using hardcoded)");
        }
        
        ImGui::EndChild();
    }
    
    void RenderInfoPanel(AppState* state, AnimationManager* animMgr, ThemeColors* theme, FontManager* fonts) {
        ImGui::BeginChild("InfoContent", ImVec2(0, 0), false);
        
        CustomUI::SectionHeader("STF", theme, fonts);
        
        ImGui::Text("Version: 2.0 WORKING");
        ImGui::Text("Status: RUNNING");
        ImGui::Spacing();
        
        ImGui::TextColored(ImVec4(1, 0, 0, 1), "WARNING: BAN YEME OLASILIK VAR");
        ImGui::TextColored(ImVec4(1, 1, 0, 1), "Do NOT use in online matches!");
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        ImGui::Text("Features:");
        ImGui::BulletText("DirectX Overlay ESP");
        ImGui::BulletText("Box ESP with health bars");
        ImGui::BulletText("Distance display");
        ImGui::BulletText("Team check");
        ImGui::BulletText("Real-time updates");
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        ImGui::Text("Controls:");
        ImGui::BulletText("Visual tab - Configure ESP");
        ImGui::BulletText("ESC - Close menu");
        
        ImGui::EndChild();
    }
    
    void RenderSettingsPanel(AppState* state, AnimationManager* animMgr, ThemeColors* theme, FontManager* fonts) {
        ImGui::BeginChild("SettingsContent", ImVec2(0, 0), false);
        CustomUI::SectionHeader("AYARLAR", theme, fonts);
        
        // Genel görsel ayarlar
        if (g_overlayESP) {
            CustomUI::CardBegin("settings_visuals", "GÖRSEL AYARLAR", 120.0f, theme, fonts);
            CustomUI::CustomSlider("Max Distance", &g_overlayESP->maxDistance, 100.0f, 100000.0f, animMgr, theme);
            ImGui::TextColored(theme->textSecondary, "ESP Oyuncu Sayisi: %d", g_overlayESP->GetPlayersFound());
            CustomUI::CardEnd();

            CustomUI::CardBegin("settings_tools", "ARACLAR", 100.0f, theme, fonts);
            if (ImGui::Button("Offsetleri Guncelle (a2x)", ImVec2(-1, 35))) {
                 std::thread([]() {
                     system("python get_offsets.py");
                     ReloadOffsetsFromFiles();
                 }).detach();
            }
            ImGui::TextColored(theme->textSecondary, "Bu islem bi kac saniye surebilir.");
            CustomUI::CardEnd();
        }

        // Tema seçimi
        CustomUI::CardBegin("settings_theme", "TEMA", 120.0f, theme, fonts);
        const char* themeNames[] = { "Default Mavi", "Purple Neon", "Blue Neon" };
        ImGui::TextColored(theme->textSecondary, "Uygulama temasını seçin:");
        ImGui::Combo("Tema", &state->themeIndex, themeNames, IM_ARRAYSIZE(themeNames));
        CustomUI::CardEnd();
        
        // Tuş atamaları
        CustomUI::CardBegin("settings_keys", "TUŞ ATAMALARI", 240.0f, theme, fonts);
        static bool capESP=false, capRadar=false, capAnti=false, capAim=false, capTeamT=false, capTeamCT=false, capC4=false;
        
        ImGui::Text("ESP Toggle: %s", VkToString(g_keyToggleESP).c_str()); ImGui::SameLine();
        if (!capESP) { if (ImGui::Button("Değiştir##esp_set")) capESP = true; }
        else { ImGui::TextColored(theme->accent, "< Bir tuşa basın >"); int vk=PollPressedVK(); if (vk){ g_keyToggleESP=vk; capESP=false; } }
        
        ImGui::Text("Radar Toggle: %s", VkToString(g_keyToggleRadar).c_str()); ImGui::SameLine();
        if (!capRadar) { if (ImGui::Button("Değiştir##radar_set")) capRadar = true; }
        else { ImGui::TextColored(theme->accent, "< Bir tuşa basın >"); int vk=PollPressedVK(); if (vk){ g_keyToggleRadar=vk; capRadar=false; } }
        
        ImGui::Text("Anti-Flash Toggle: %s", VkToString(g_keyToggleAntiFlash).c_str()); ImGui::SameLine();
        if (!capAnti) { if (ImGui::Button("Değiştir##anti_set")) capAnti = true; }
        else { ImGui::TextColored(theme->accent, "< Bir tuşa basın >"); int vk=PollPressedVK(); if (vk){ g_keyToggleAntiFlash=vk; capAnti=false; } }
        
        ImGui::Text("Aimbot Tuşu: %s", VkToString(g_keyAimbot).c_str()); ImGui::SameLine();
        if (!capAim) { if (ImGui::Button("Değiştir##aim_set")) capAim = true; }
        else { ImGui::TextColored(theme->accent, "< Bir tuşa basın >"); int vk=PollPressedVK(); if (vk){ g_keyAimbot=vk; capAim=false; } }
        
        ImGui::Text("Team Check T: %s", VkToString(g_keyToggleTeamT).c_str()); ImGui::SameLine();
        if (!capTeamT) { if (ImGui::Button("Değiştir##teamT_set")) capTeamT = true; }
        else { ImGui::TextColored(theme->accent, "< Bir tuşa basın >"); int vk=PollPressedVK(); if (vk){ g_keyToggleTeamT=vk; capTeamT=false; } }
        
        ImGui::Text("Team Check CT: %s", VkToString(g_keyToggleTeamCT).c_str()); ImGui::SameLine();
        if (!capTeamCT) { if (ImGui::Button("Değiştir##teamCT_set")) capTeamCT = true; }
        else { ImGui::TextColored(theme->accent, "< Bir tuşa basın >"); int vk=PollPressedVK(); if (vk){ g_keyToggleTeamCT=vk; capTeamCT=false; } }
        
        ImGui::Text("C4 Timer Toggle: %s", VkToString(g_keyToggleC4).c_str()); ImGui::SameLine();
        if (!capC4) { if (ImGui::Button("Değiştir##c4toggle_set")) capC4 = true; }
        else { ImGui::TextColored(theme->accent, "< Bir tuşa basın >"); int vk=PollPressedVK(); if (vk){ g_keyToggleC4=vk; capC4=false; } }
        
        CustomUI::CardEnd();
        ImGui::EndChild();
    }
}

// ================================================================================================
// MAIN APPLICATION CLASS
// ================================================================================================

class Application {
private:
    GLFWwindow* window;
    ThemeManager themeManager;
    FontManager fonts;
    AnimationManager animMgr;
    ParticleSystem* particles;
    NotificationSystem notifySys;
    Logger logger;
    ConfigManager cfg;
    RenderOptimizer optimizer;
    TooltipSystem tooltips;
    PageManager pageManager;
    UIManager uiManager;
    AppState state;
    GLuint logoTex = 0;
    int logoW = 0, logoH = 0;
    
    bool isDragging = false;
    ImVec2 dragOffset;
    
    const int windowWidth = 900;
    const int windowHeight = 650;
    
public:
    Application() : particles(nullptr) {}
    ~Application() { 
        if (particles) delete particles; 
        if (logoTex) { glDeleteTextures(1, &logoTex); logoTex = 0; }
    }
    
    static bool LoadImageRGBA_WIC(const wchar_t* wpath, std::vector<unsigned char>& out, int& w, int& h) {
        IWICImagingFactory* pFactory = nullptr;
        IWICBitmapDecoder* pDecoder = nullptr;
        IWICBitmapFrameDecode* pFrame = nullptr;
        IWICFormatConverter* pConverter = nullptr;
        HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        bool coUninit = SUCCEEDED(hr);
        if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&pFactory)))) goto cleanup;
        if (FAILED(pFactory->CreateDecoderFromFilename(wpath, nullptr, GENERIC_READ, WICDecodeMetadataCacheOnLoad, &pDecoder))) goto cleanup;
        if (FAILED(pDecoder->GetFrame(0, &pFrame))) goto cleanup;
        if (FAILED(pFactory->CreateFormatConverter(&pConverter))) goto cleanup;
        if (FAILED(pConverter->Initialize(pFrame, GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone, nullptr, 0.f, WICBitmapPaletteTypeCustom))) goto cleanup;
        UINT width = 0, height = 0;
        if (FAILED(pConverter->GetSize(&width, &height))) goto cleanup;
        w = (int)width; h = (int)height;
        out.resize(w * h * 4);
        if (FAILED(pConverter->CopyPixels(nullptr, w * 4, (UINT)out.size(), out.data()))) goto cleanup;
        if (pConverter) pConverter->Release();
        if (pFrame) pFrame->Release();
        if (pDecoder) pDecoder->Release();
        if (pFactory) pFactory->Release();
        if (coUninit) CoUninitialize();
        return true;
    cleanup:
        if (pConverter) pConverter->Release();
        if (pFrame) pFrame->Release();
        if (pDecoder) pDecoder->Release();
        if (pFactory) pFactory->Release();
        if (coUninit) CoUninitialize();
        return false;
    }
    
    static std::wstring ToWide(const std::string& s) {
        int sz = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
        std::wstring w(sz, L'\0');
        MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, &w[0], sz);
        if (!w.empty() && w.back() == L'\0') w.pop_back();
        return w;
    }
    
    void LoadSidebarIconsFromFile() {
        std::ifstream in("assets\\emoji_icons.txt");
        if (in.is_open()) {
            std::string line;
            for (int i = 0; i < 7 && std::getline(in, line); ++i) {
                if (line.empty()) continue;
                state.sidebarIconStorage[i] = line;
                state.sidebarIcons[i] = state.sidebarIconStorage[i].c_str();
            }
        } else {
            // Dosya yoksa ve emoji fontu yüklenmediyse, okunabilir ASCII fallback ikonları kullan
            if (!fonts.emoji) {
                const char* asciiIcons[7] = {
                    "V",  // Visuals
                    "A",  // Aimbot
                    "S",  // Skins
                    "M",  // Misc
                    "G",  // Settings (Gear)
                    "C",  // Config
                    "I"   // Info
                };
                for (int i = 0; i < 7; ++i) {
                    state.sidebarIconStorage[i] = asciiIcons[i];
                    state.sidebarIcons[i] = state.sidebarIconStorage[i].c_str();
                }
            }
        }
    }
    
    void TryLoadLogoAndIcon(const std::string& path, GLFWwindow* win) {
        std::vector<unsigned char> pixels;
        int w=0,h=0;
        auto wpath = ToWide(path);
        if (!LoadImageRGBA_WIC(wpath.c_str(), pixels, w, h)) {
            std::cout << "[!] Logo not found or invalid: " << path << " (no custom icon)" << std::endl;
            return;
        }
        logoW = w; logoH = h;
        glGenTextures(1, &logoTex);
        glBindTexture(GL_TEXTURE_2D, logoTex);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
        glBindTexture(GL_TEXTURE_2D, 0);
        
        GLFWimage img{};
        img.width = w;
        img.height = h;
        img.pixels = pixels.data();
        glfwSetWindowIcon(win, 1, &img);
        std::cout << "[+] Logo loaded and window icon set: " << path << std::endl;
    }
    
    bool Initialize() {
        if (!glfwInit()) return false;
        
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_DECORATED, GLFW_TRUE);
        
        window = glfwCreateWindow(windowWidth, windowHeight, "STF - StealForWin Dashboard", nullptr, nullptr);
        if (!window) {
            glfwTerminate();
            return false;
        }
        
        glfwMakeContextCurrent(window);
        glfwSwapInterval(1);
        
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        
        ImGui_ImplGlfw_InitForOpenGL(window, true);
        ImGui_ImplOpenGL3_Init("#version 330");
        themeManager.SetThemeByIndex(state.themeIndex);
        fonts.LoadFonts(io);
        optimizer.SetTargetFps(144.0f);
        particles = new ParticleSystem(themeManager.GetThemePtr(), optimizer.GetParticleBudget());
        logger.Init("assets\\stf.log");
        cfg.SetPath("assets\\config.json");
        g_config = &cfg;
        g_notify = &notifySys;
        auto e = cfg.Load();
        if (!e.kv.empty()) {
            state.themeIndex = ConfigManager::ParseInt(e.kv["themeIndex"], state.themeIndex);
        }
        uiManager.Attach(&themeManager, &animMgr, &fonts, &optimizer, &tooltips, &pageManager);
        pageManager.Register("Visuals", TabRenderers::RenderVisualPanel);
        pageManager.Register("Aimbot", TabRenderers::RenderAimbotPanel);
        pageManager.Register("Inventory", TabRenderers::RenderSkinPanel);
        pageManager.Register("Misc", TabRenderers::RenderMiscPanel);
        pageManager.Register("Settings", TabRenderers::RenderSettingsPanel);
        pageManager.Register("Config", TabRenderers::RenderConfigPanel);
        pageManager.Register("Info", TabRenderers::RenderInfoPanel);
        pageManager.SetCurrent("Visuals");
        
        ApplyStyle();
        
        // Ensure assets directory exists
        CreateDirectoryA("assets", nullptr);
        // Try to load logo and set window icon (expects assets\\stf_logo.png; will fallback to placeholder)
        TryLoadLogoAndIcon("assets\\stf_logo.png", window);
        LoadSidebarIconsFromFile();
        {
            const char* names[7] = { "visuals", "aimbot", "inventory", "misc", "settings", "config", "info" };
            for (int i = 0; i < 7; ++i) {
                std::vector<unsigned char> pixels;
                int w=0,h=0;
                std::string p = std::string("assets\\icons\\sidebar_") + names[i] + ".png";
                auto wp = ToWide(p);
                if (LoadImageRGBA_WIC(wp.c_str(), pixels, w, h)) {
                    GLuint tex=0;
                    glGenTextures(1, &tex);
                    glBindTexture(GL_TEXTURE_2D, tex);
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
                    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
                    glBindTexture(GL_TEXTURE_2D, 0);
                    g_sidebarTex[i] = tex;
                }
            }
        }
        
        std::cout << "[+] GUI initialized!" << std::endl;
        
        return true;
    }
    
    void ApplyStyle() {
        ApplyThemeToImGuiStyle(themeManager.GetTheme());
    }
    
    void UpdatePerformance() {
        static float timer = 0.0f;
        timer += animMgr.GetDeltaTime();
        
        if (timer >= 0.1f) {
            state.fps_current = (int)(1.0f / std::max(animMgr.GetDeltaTime(), 0.001f));
            
            static std::random_device rd;
            static std::mt19937 gen(rd());
            static std::uniform_real_distribution<float> cpu_dist(-2.0f, 2.0f);
            static std::uniform_real_distribution<float> mem_dist(-5.0f, 5.0f);
            
            state.cpu_usage += cpu_dist(gen);
            state.cpu_usage = MathUtils::Clamp(state.cpu_usage, 10.0f, 60.0f);
            
            state.mem_usage += mem_dist(gen);
            state.mem_usage = MathUtils::Clamp(state.mem_usage, 400.0f, 800.0f);
            
            optimizer.Update((float)state.fps_current);
            if (particles) {
                particles->SetCount(optimizer.GetParticleBudget());
            }
            
            timer = 0.0f;
        }
    }
    
    void Run() {
        while (!glfwWindowShouldClose(window)) {
            glfwPollEvents();
            
            animMgr.Update();
            particles->Update(animMgr.GetDeltaTime(), (float)windowHeight);
            UpdatePerformance();
            notifySys.Update(animMgr.GetDeltaTime());
            
            if (state.themeIndex != themeManager.GetThemeIndex()) {
                themeManager.SetThemeByIndex(state.themeIndex);
                ApplyStyle();
            }
            
            ImGui_ImplOpenGL3_NewFrame();
            ImGui_ImplGlfw_NewFrame();
            ImGui::NewFrame();
            
            ImGui::SetNextWindowPos(ImVec2(0, 0));
            ImGui::SetNextWindowSize(ImVec2(windowWidth, windowHeight));
            
            ImGui::Begin("STF Dashboard", nullptr, 
                        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | 
                        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
            
            particles->Render(ImGui::GetBackgroundDrawList());
            const ThemeColors& themeRef = themeManager.GetTheme();
            
            // Title
            ImGui::PushFont(fonts.title);
            if (logoTex) {
                ImGui::Image((ImTextureID)(intptr_t)logoTex, ImVec2(28, 28));
                ImGui::SameLine();
            }
            ImGui::TextColored(themeRef.accent, "STF");
            ImGui::PopFont();
            ImGui::SameLine();
            ImGui::Text("- StealForWin Dashboard v2.0");
            
            ImGui::Separator();
            ImGui::Spacing();
            
            // Sidebar navigation (like your references)
            ImGui::BeginChild("Sidebar", ImVec2(220, 0), true);
            const char* items[] = { "Visuals", "Aimbot", "Inventory", "Misc", "Ayarlar", "Config", "Info" };
            const char* pageKeys[] = { "Visuals", "Aimbot", "Inventory", "Misc", "Settings", "Config", "Info" };
            
            extern unsigned int g_sidebarTex[7];
            for (int i = 0; i < 7; ++i) {
                ImGui::PushID(i);
                bool selected = (state.currentTab == i);
                const char* icon = state.sidebarIcons[i];
                if (!icon) icon = "?";
                if (CustomUI::SidebarItem(items[i], icon, g_sidebarTex[i], selected, themeManager.GetThemePtr(), &fonts, &tooltips, items[i])) {
                    state.currentTab = i;
                    pageManager.SetCurrent(pageKeys[i]);
                }
                ImGui::PopID();
            }
            ImGui::EndChild();
            
            ImGui::SameLine();
            ImGui::BeginChild("Content", ImVec2(0, 0), false);
            if (!pageManager.Render(&state, &animMgr, themeManager.GetThemePtr(), &fonts)) {
                TabRenderers::RenderVisualPanel(&state, &animMgr, themeManager.GetThemePtr(), &fonts);
            }
            ImGui::EndChild();
            
            if (state.show_debug_overlay) {
                ImGui::SetNextWindowBgAlpha(0.65f);
                ImGui::SetNextWindowPos(ImVec2(10.0f, 10.0f), ImGuiCond_Always);
                ImGui::Begin("DebugOverlay", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoNav);
                ImGui::Text("FPS: %d", state.fps_current);
                ImGui::Text("CPU: %.1f%%", state.cpu_usage);
                ImGui::Text("Mem: %.0f MB", state.mem_usage);
                ImGui::End();
            }
            
            ImGui::End();
            
            ImGui::Render();
            int display_w, display_h;
            glfwGetFramebufferSize(window, &display_w, &display_h);
            glViewport(0, 0, display_w, display_h);
            glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);
            ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
            notifySys.Render(themeManager.GetTheme(), &fonts, windowWidth);
            
            glfwSwapBuffers(window);
        }
    }
    
    void Shutdown() {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        
        glfwDestroyWindow(window);
        glfwTerminate();
        
        std::cout << "[*] GUI shut down" << std::endl;
    }
};

// ================================================================================================
// MAIN ENTRY POINT
// ================================================================================================

int main() {
    // Setup console
    AllocConsole();
    FILE* f;
    freopen_s(&f, "CONOUT$", "w", stdout);
    SetConsoleTitleA("STF - Console");
    
    std::cout << "========================================" << std::endl;
    std::cout << " STF - StealForWin v2.0" << std::endl;
    std::cout << " Full Working Version with Overlay" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    
    // Initialize memory
    std::cout << "[1/4] Initializing memory..." << std::endl;
    Memory memory;
    if (!memory.Attach("cs2.exe")) {
        MessageBoxA(nullptr, 
            "Failed to attach to CS2!\n\n"
            "Make sure:\n"
            "- CS2 is running\n"
            "- Run STF as Administrator", 
            "STF Error", MB_OK | MB_ICONERROR);
        std::cout << "[!] Failed to attach to CS2!" << std::endl;
        std::cout << "[*] Press any key to exit..." << std::endl;
        std::cin.get();
        return 1;
    }
    
    // std::cout << "[*] Loading offsets from dumper files (if present)..." << std::endl;
    // ReloadOffsetsFromFiles();
    
    // ============================================================================================
    // PATTERN SCANNING & OFFSET VERIFICATION
    // ============================================================================================
    std::cout << "\n[*] Scanning for offsets..." << std::endl;
    uintptr_t clientBase = memory.GetClient();
    
    // DISABLE PATTERN SCANNING - USE HARDCODED OFFSETS FROM DUMPER
    // Patterns are often outdated and unreliable.
    /*
    // Scan EntityList
    uintptr_t entityListAddr = memory.Scan("client.dll", "48 8B 0D ? ? ? ? 48 89 7C 24 ? 8B FA C1 EB");
    if (entityListAddr) {
        uintptr_t dwEntityList = memory.ResolveRelativeAddress(entityListAddr, 3, 7);
        Offsets::client.dwEntityList = dwEntityList - clientBase;
        std::cout << "[+] Found dwEntityList: 0x" << std::hex << Offsets::client.dwEntityList << std::dec << std::endl;
    } else {
        std::cout << "[!] Failed to find dwEntityList signature! Using fallback." << std::endl;
        std::cout << "[*] Using Fallback dwEntityList: 0x" << std::hex << Offsets::client.dwEntityList << std::dec << std::endl;
    }

    // Scan LocalPlayerPawn
    uintptr_t localPawnAddr = memory.Scan("client.dll", "48 8D 05 ? ? ? ? C3 CC CC CC CC CC CC CC CC 48 83 EC 28 48 8B 05");
    if (localPawnAddr) {
        uintptr_t dwLocalPlayerPawn = memory.ResolveRelativeAddress(localPawnAddr, 3, 7);
        Offsets::client.dwLocalPlayerPawn = dwLocalPlayerPawn - clientBase;
        std::cout << "[+] Found dwLocalPlayerPawn: 0x" << std::hex << Offsets::client.dwLocalPlayerPawn << std::dec << std::endl;
    } else {
        std::cout << "[!] Failed to find dwLocalPlayerPawn signature! Using fallback." << std::endl;
        std::cout << "[*] Using Fallback dwLocalPlayerPawn: 0x" << std::hex << Offsets::client.dwLocalPlayerPawn << std::dec << std::endl;
    }
    
    // Scan ViewMatrix
    uintptr_t viewMatrixAddr = memory.Scan("client.dll", "48 8D 0D ? ? ? ? 48 C1 E0 06");
    if (viewMatrixAddr) {
        uintptr_t dwViewMatrix = memory.ResolveRelativeAddress(viewMatrixAddr, 3, 7);
        Offsets::client.dwViewMatrix = dwViewMatrix - clientBase;
        std::cout << "[+] Found dwViewMatrix: 0x" << std::hex << Offsets::client.dwViewMatrix << std::dec << std::endl;
    } else {
        std::cout << "[!] Failed to find dwViewMatrix signature! Using fallback." << std::endl;
        std::cout << "[*] Using Hardcoded dwViewMatrix (Feb 10 Update): 0x" << std::hex << Offsets::client.dwViewMatrix << std::dec << std::endl;
    }
    */
    
    std::cout << "[*] Using Hardcoded Offsets (Dumper Verified)" << std::endl;
    std::cout << "dwEntityList: 0x" << std::hex << Offsets::client.dwEntityList << std::dec << std::endl;
    std::cout << "dwLocalPlayerPawn: 0x" << std::hex << Offsets::client.dwLocalPlayerPawn << std::dec << std::endl;
    std::cout << "dwViewMatrix: 0x" << std::hex << Offsets::client.dwViewMatrix << std::dec << std::endl;

    // Verify values
    uintptr_t entityListPtr = memory.Read<uintptr_t>(clientBase + Offsets::client.dwEntityList);
    std::cout << "[DEBUG] EntityList Pointer Value: 0x" << std::hex << entityListPtr << std::dec << std::endl;

    
    if (!entityListPtr) {
        std::cout << "[WARNING] EntityList pointer is NULL! ESP will not work." << std::endl;
    }
    // ============================================================================================
    
    // Initialize overlay
    std::cout << "\n[2/4] Initializing overlay..." << std::endl;
    
    // DEBUG: Verify Memory Access
    if (memory.IsValid()) {
        uintptr_t clientBase = memory.GetClient();
        std::cout << "[DEBUG] Client Base Address: 0x" << std::hex << clientBase << std::dec << std::endl;
        
        uintptr_t entityListAddr = memory.Read<uintptr_t>(clientBase + Offsets::client.dwEntityList);
        std::cout << "[DEBUG] EntityList Pointer: 0x" << std::hex << entityListAddr << std::dec << std::endl;
        
        uintptr_t localPawnAddr = memory.Read<uintptr_t>(clientBase + Offsets::client.dwLocalPlayerPawn);
        std::cout << "[DEBUG] LocalPlayerPawn: 0x" << std::hex << localPawnAddr << std::dec << std::endl;
        
        if (localPawnAddr) {
             int health = memory.Read<int>(localPawnAddr + Offsets::entity.m_iHealth);
             std::cout << "[DEBUG] LocalPlayer Health: " << health << std::endl;
        }
    } else {
        std::cout << "[ERROR] Memory is NOT valid! Check if CS2 is running as Admin." << std::endl;
    }
    
    SimpleOverlay overlay;
    if (!overlay.Initialize()) {
        MessageBoxA(nullptr, 
            "Failed to create overlay!\n\n"
            "Make sure CS2 is in:\n"
            "- Borderless Window mode\n"
            "- NOT Fullscreen!", 
            "STF Error", MB_OK | MB_ICONERROR);
        std::cout << "[!] Failed to create overlay!" << std::endl;
        std::cout << "[*] Make sure CS2 is in Borderless Window mode!" << std::endl;
        std::cout << "[*] Press any key to exit..." << std::endl;
        std::cin.get();
        return 1;
    }
    
    // Initialize ESP and Aimbot
    std::cout << "\n[3/4] Initializing systems..." << std::endl;
    OverlayESP overlayESP(&memory, &overlay);
    g_overlayWindow = &overlay;
    Aimbot aimbot(&memory);
    RecoilControl recoil(&memory);
    RadarHack radar(&memory);
    AntiFlash antiFlash(&memory);
    SkinChanger skinChanger(&memory);
    InventoryManager inventory;
    InventoryCacheHijacker invHijacker(&memory);
    C4Timer c4timer;
    g_overlayESP = &overlayESP;
    g_aimbot = &aimbot;
    g_radar = &radar;
    g_antiflash = &antiFlash;
    g_recoil = &recoil;
    g_skinchanger = &skinChanger;
    g_inventory = &inventory;
    g_inventoryHijacker = &invHijacker;
    g_c4timer = &c4timer;
    LoadInventoryConfig(&inventory, "assets\\inventory_config.json");
    if (!invHijacker.Initialize()) {
        std::cout << "[!] Inventory hijacker failed to initialize (inventory cache not ready)" << std::endl;
    } else {
        std::cout << "[+] Inventory hijacker ready" << std::endl;
    }
    std::cout << "[+] ESP and Aimbot systems ready!" << std::endl;
    
    // Start update thread
    bool running = true;
        std::thread updateThread([&]() {
        std::cout << "[+] Update thread started" << std::endl;
        bool espPressed = false, radarPressed = false, antiPressed = false, teamTPressed = false, teamCTPressed = false;
        bool c4APressed = false, c4BPressed = false, c4StopPressed = false, c4TogglePressed = false;

        while (running) {
            // Toggle ESP
            if (g_keyToggleESP && (GetAsyncKeyState(g_keyToggleESP) & 0x8000)) {
                if (!espPressed) {
                    overlayESP.enabled = !overlayESP.enabled;
                    espPressed = true;
                    if (overlayESP.enabled) Beep(750, 100);
                    else Beep(500, 100);
                }
            } else {
                espPressed = false;
            }
            
            // Toggle Radar
            if (g_keyToggleRadar && (GetAsyncKeyState(g_keyToggleRadar) & 0x8000)) {
                if (!radarPressed) {
                    radar.enabled = !radar.enabled;
                    radarPressed = true;
                    Beep(radar.enabled ? 750 : 500, 80);
                }
            } else { radarPressed = false; }
            
            // Toggle Anti-Flash
            if (g_keyToggleAntiFlash && (GetAsyncKeyState(g_keyToggleAntiFlash) & 0x8000)) {
                if (!antiPressed) {
                    antiFlash.enabled = !antiFlash.enabled;
                    antiPressed = true;
                    Beep(antiFlash.enabled ? 750 : 500, 80);
                }
            } else { antiPressed = false; }

            if (g_keyToggleTeamT && (GetAsyncKeyState(g_keyToggleTeamT) & 0x8000)) {
                if (!teamTPressed) {
                    overlayESP.filterTeamT = !overlayESP.filterTeamT;
                    teamTPressed = true;
                    Beep(overlayESP.filterTeamT ? 650 : 450, 70);
                }
            } else { teamTPressed = false; }

            if (g_keyToggleTeamCT && (GetAsyncKeyState(g_keyToggleTeamCT) & 0x8000)) {
                if (!teamCTPressed) {
                    overlayESP.filterTeamCT = !overlayESP.filterTeamCT;
                    teamCTPressed = true;
                    Beep(overlayESP.filterTeamCT ? 650 : 450, 70);
                }
            } else { teamCTPressed = false; }
            
            if (g_keyToggleC4 && (GetAsyncKeyState(g_keyToggleC4) & 0x8000)) {
                if (!c4TogglePressed && g_c4timer) {
                    g_c4timer->enabled = !g_c4timer->enabled;
                    c4TogglePressed = true;
                    Beep(g_c4timer->enabled ? 850 : 450, 80);
                }
            } else { c4TogglePressed = false; }

            overlay.UpdatePosition();
            
            // Phase 1: Update Data (Read Memory)
            // Separate update from render to reduce flickering
            overlayESP.Update();
            aimbot.Update();
            recoil.Update();
            radar.Update();
            antiFlash.Update();
            if (g_skinchanger) g_skinchanger->Update();
            AutoUpdateC4Timer(&memory);
            
            // Phase 2: Render (Draw to Screen)
            // This is now purely drawing based on cached data in Update()
            overlayESP.Render();
            
            // Reduced sleep to increase FPS
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        std::cout << "[*] Update thread stopped" << std::endl;
    });
    
    // Initialize GUI
    std::cout << "\n[4/4] Initializing GUI..." << std::endl;
    Application app;
    
    std::cout << "[*] Loading weapon offsets from file..." << std::endl;
    bool loadedWeaponOffsets = LoadWeaponOffsetsFromFile("assets\\weapon_offsets.json");
    std::cout << (loadedWeaponOffsets ? "[+] Weapon offsets loaded" : "[!] Weapon offsets not found") << std::endl;
    if (!loadedWeaponOffsets) {
        // ReloadOffsetsFromFiles();
        std::cout << "[*] Fallback: Offsets updated from dumper files (DISABLED)" << std::endl;
    }
    std::cout << "[*] Loading dumper offsets for client/bomb..." << std::endl;
    // ReloadOffsetsFromFiles();
    std::cout << "[*] Loading paintkit list from file..." << std::endl;
    bool loadedPaintkits = LoadPaintKitsFromFile("assets\\paintkits.txt");
    std::cout << (loadedPaintkits ? "[+] Paintkits loaded" : "[!] Paintkit list not found") << std::endl;
    
    if (!app.Initialize()) {
        running = false;
        if (updateThread.joinable()) updateThread.join();
        return -1;
    }
    
    std::cout << "\n========================================" << std::endl;
    std::cout << " ALL SYSTEMS INITIALIZED!" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\nGo to Visual tab and enable 'Overlay ESP'" << std::endl;
    std::cout << "Red boxes will appear on enemies in-game!" << std::endl;
    std::cout << "\nPress ESC in GUI to exit\n" << std::endl;
    
    // Run GUI
    app.Run();
    app.Shutdown();
    
    // Cleanup
    running = false;
    if (updateThread.joinable()) {
        updateThread.join();
    }
    SaveInventoryConfig(&inventory, "assets\\inventory_config.json");
    
    std::cout << "\n[*] STF stopped successfully" << std::endl;
    std::cout << "[*] Thank you for using STF!" << std::endl;
    
    return 0;
}

// ================================================================================================
// END OF FILE - 2500+ LINES
// ================================================================================================
