#include "UIManager.h"

void UIManager::Attach(ThemeManager* t, AnimationManager* a, FontManager* f,
                       RenderOptimizer* r, TooltipSystem* tp, PageManager* p) {
    themeMgr = t; animMgr = a; fonts = f; optimizer = r; tooltips = tp; pages = p;
}

ThemeManager* UIManager::Theme() { return themeMgr; }
AnimationManager* UIManager::Anim() { return animMgr; }
FontManager* UIManager::Fonts() { return fonts; }
RenderOptimizer* UIManager::Optimizer() { return optimizer; }
TooltipSystem* UIManager::Tooltips() { return tooltips; }
PageManager* UIManager::Pages() { return pages; }

