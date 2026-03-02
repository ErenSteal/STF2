#include "TooltipSystem.h"
#include <imgui.h>

void TooltipSystem::Show(const std::string& text, const ImVec4& bgColor) {
    if (text.empty()) return;
    ImGui::PushStyleColor(ImGuiCol_PopupBg, bgColor);
    ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding, rounding);
    ImGui::SetTooltip("%s", text.c_str());
    ImGui::PopStyleVar();
    ImGui::PopStyleColor();
}
