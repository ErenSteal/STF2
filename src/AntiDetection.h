#pragma once
#include <Windows.h>
#include <string>
#include <vector>

class AntiDetection {
public:
    AntiDetection() {}
    bool Initialize() { return true; }
    bool IsSafeToRun() { return true; }
    struct ProtectionStatus {
        bool safe = true;
        std::string lastThreat;
    } status;
};

class ProcessScanner {
public:
    static std::vector<std::string> GetRunningAntiCheats() {
        return {};
    }
};
