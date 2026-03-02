#pragma once
#include <functional>
#include <unordered_map>
#include <string>

class AnimationManager;
struct ThemeColors;
class FontManager;
struct AppState;

class PageManager {
public:
    using RenderFn = std::function<void(AppState*, AnimationManager*, ThemeColors*, FontManager*)>;
private:
    std::unordered_map<std::string, RenderFn> pages;
    std::string current;
public:
    void Register(const std::string& name, RenderFn fn);
    void SetCurrent(const std::string& name);
    const std::string& GetCurrent() const;
    bool Render(AppState* state, AnimationManager* anim, ThemeColors* theme, FontManager* fonts);
};

