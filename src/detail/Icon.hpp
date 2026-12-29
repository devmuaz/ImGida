#pragma once

#include <ImGida/Icon.hpp>

namespace ImGida::Detail {
    void Spin(Icon icon, ImDrawList& draw, ImVec2 center, float diameter, ImU32 color);
    void SubmitIcon(Icon icon, float diameter, std::optional<ImVec4> foreground, bool rotate);
} // namespace ImGida::Detail
