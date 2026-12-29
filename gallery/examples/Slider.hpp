#include <ImGida/Theme.hpp>
#include <algorithm>
#include <cmath>

// A gallery slider with 100 steps. Supply an upper value for a range.
static void ExampleSlider(
    const char* id,
    int& value,
    const ImGida::Theme& theme,
    float scale,
    int* upper = nullptr
) {
    ImGui::PushID(id);
    const auto start = ImGui::GetCursorScreenPos();
    const float width = std::max(1.f, ImGui::GetContentRegionAvail().x);
    const float r = std::min(6 * scale, width / 4);
    const float y = start.y + 10 * scale;
    const auto mouse = ImGui::GetMousePos();
    const float length = width - 2 * r;
    auto x = [&](int value) {
        return start.x + r + length * value / 100;
    };
    const float split = upper ? (x(value) + x(*upper)) / 2 - start.x : width;
    auto thumb = [&](const char* id, float space, int& value, int min, int max) {
        ImGui::InvisibleButton(id, {space, 20 * scale}, ImGuiButtonFlags_EnableNav);
        const bool dragging = ImGui::IsItemActive() && ImGui::IsMouseDown(ImGuiMouseButton_Left);
        if (dragging && ImGui::IsMousePosValid()) {
            const float fraction = (mouse.x - start.x - r) / length;
            value = std::clamp(int(std::round(std::clamp(fraction, 0.f, 1.f) * 100)), min, max);
        }
        if (ImGui::IsItemFocused()) {
            ImGui::SetItemKeyOwner(ImGuiKey_LeftArrow);
            ImGui::SetItemKeyOwner(ImGuiKey_RightArrow);
            if (ImGui::IsKeyPressed(ImGuiKey_LeftArrow))
                value = std::max(min, value - 1);
            if (ImGui::IsKeyPressed(ImGuiKey_RightArrow))
                value = std::min(max, value + 1);
        }
        // Only the circular handle gets a hover ring. Keep it visible during a drag.
        if (dragging || !ImGui::IsItemHovered(ImGuiHoveredFlags_NoNavOverride))
            return dragging;
        const float dx = mouse.x - x(value), dy = mouse.y - y;
        return dx * dx + dy * dy <= r * r;
    };
    ImGui::PushStyleColor(ImGuiCol_NavCursor, ImVec4{});
    const bool first = thumb("value", split, value, 0, upper ? *upper - 1 : 100);
    bool second = false;
    if (upper) {
        ImGui::SameLine(0, 0);
        second = thumb("upper", width - split, *upper, value + 1, 100);
    }
    ImGui::PopStyleColor();
    ImGui::PopID();

    auto& draw = *ImGui::GetWindowDrawList();
    const float h = 2 * scale;
    draw.AddRectFilled(
        {start.x, y - h}, {start.x + width, y + h}, ImGui::GetColorU32(theme.neutral.resting.background), h
    );
    if (upper)
        draw.AddRectFilled({x(value), y - h}, {x(*upper), y + h}, ImGui::GetColorU32(theme.text));
    else
        draw.AddRectFilled(
            {start.x, y - h}, {x(value), y + h}, ImGui::GetColorU32(theme.text), h,
            ImDrawFlags_RoundCornersLeft
        );
    auto knob = [&](float center, bool showRing) {
        if (showRing) {
            auto ring = theme.focus;
            ring.w *= .5f;
            draw.AddCircleFilled({center, y}, r + 3 * scale, ImGui::GetColorU32(ring), 32);
        }
        draw.AddCircleFilled({center, y}, r, ImGui::GetColorU32(IM_COL32_WHITE), 32);
        draw.AddCircle({center, y}, r, ImGui::GetColorU32(theme.focus), 32, scale);
    };
    knob(x(value), first);
    if (upper)
        knob(x(*upper), second);
}
