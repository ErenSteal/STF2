#include "RenderOptimizer.h"
#include <algorithm>

void RenderOptimizer::SetTargetFps(float fps) {
    targetFps = std::max(30.0f, fps);
}

void RenderOptimizer::Update(float currentFps) {
    lastFps = currentFps;
    hints.clear();
    reduceDetail = currentFps < lowFpsThreshold;
    if (reduceDetail) {
        particleBudget = 80;
        hints.push_back({"detail", "Reduced visuals due to low FPS"});
    } else {
        particleBudget = 120;
    }
}

bool RenderOptimizer::ShouldReduceDetail() const {
    return reduceDetail;
}

int RenderOptimizer::GetParticleBudget() const {
    return particleBudget;
}

void RenderOptimizer::Advise(AnimationManager* animMgr, ThemeColors* theme, FontManager* fonts) {
    (void)animMgr; (void)theme; (void)fonts;
}

const std::vector<RenderOptimizer::Hint>& RenderOptimizer::GetHints() const {
    return hints;
}

void RenderOptimizer::ClearHints() {
    hints.clear();
}
