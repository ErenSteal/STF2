#pragma once
#include <functional>
#include <vector>
#include <string>

class AnimationManager;
struct ThemeColors;
class FontManager;

class RenderOptimizer {
public:
    struct Hint {
        std::string key;
        std::string value;
    };
private:
    float targetFps = 144.0f;
    float lowFpsThreshold = 60.0f;
    float lastFps = 144.0f;
    int particleBudget = 120;
    bool reduceDetail = false;
    std::vector<Hint> hints;
public:
    void SetTargetFps(float fps);
    void Update(float currentFps);
    bool ShouldReduceDetail() const;
    int GetParticleBudget() const;
    void Advise(AnimationManager* animMgr, ThemeColors* theme, FontManager* fonts);
    const std::vector<Hint>& GetHints() const;
    void ClearHints();
};

