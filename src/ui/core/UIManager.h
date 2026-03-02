#pragma once
#include <string>

class ThemeManager;
class AnimationManager;
class FontManager;
class RenderOptimizer;
class TooltipSystem;
class PageManager;
struct ThemeColors;

class UIManager {
    ThemeManager* themeMgr = nullptr;
    AnimationManager* animMgr = nullptr;
    FontManager* fonts = nullptr;
    RenderOptimizer* optimizer = nullptr;
    TooltipSystem* tooltips = nullptr;
    PageManager* pages = nullptr;
public:
    void Attach(ThemeManager* t, AnimationManager* a, FontManager* f,
                RenderOptimizer* r, TooltipSystem* tp, PageManager* p);
    ThemeManager* Theme();
    AnimationManager* Anim();
    FontManager* Fonts();
    RenderOptimizer* Optimizer();
    TooltipSystem* Tooltips();
    PageManager* Pages();
};

