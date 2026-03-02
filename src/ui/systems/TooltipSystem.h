#pragma once
#include <string>

struct ImVec4;

class TooltipSystem {
    float padding = 8.0f;
    float rounding = 6.0f;
public:
    void Show(const std::string& text, const ImVec4& bgColor);
};
