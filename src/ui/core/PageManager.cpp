#include "PageManager.h"

void PageManager::Register(const std::string& name, RenderFn fn) {
    pages[name] = std::move(fn);
}

void PageManager::SetCurrent(const std::string& name) {
    current = name;
}

const std::string& PageManager::GetCurrent() const {
    return current;
}

bool PageManager::Render(AppState* state, AnimationManager* anim, ThemeColors* theme, FontManager* fonts) {
    auto it = pages.find(current);
    if (it == pages.end()) return false;
    it->second(state, anim, theme, fonts);
    return true;
}

