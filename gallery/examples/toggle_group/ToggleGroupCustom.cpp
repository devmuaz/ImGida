#include <ImGida/Label.hpp>
#include <ImGida/Theme.hpp>
#include <ImGida/ToggleGroup.hpp>

// Supply four host fonts in Light, Regular, Medium and Bold order.
void ToggleGroupCustom(const ImGida::Theme& theme, float scale, std::span<ImFont* const> weights) {
    using namespace ImGida;
    static constexpr Option styles[] = {
        {"light", "Light"},
        {"normal", "Normal"},
        {"medium", "Medium"},
        {"bold", "Bold"},
    };
    if (weights.size() != std::size(styles))
        return;
    static int weight = 1;

    auto card = [&](int index, bool) {
        const auto min = ImGui::GetItemRectMin(), max = ImGui::GetItemRectMax();
        auto line = [&](const char* text, ImFont* font, float size, float y, ImVec4 color) {
            ImGui::PushFont(font, size);
            const float x = (min.x + max.x - ImGui::CalcTextSize(text).x) / 2;
            ImGui::GetWindowDrawList()->AddText({x, min.y + y * scale}, ImGui::GetColorU32(color), text);
            ImGui::PopFont();
        };
        line("Aa", weights[index], 24, 9, theme.text);
        line(styles[index].label, theme.mediumFont, 12, 39, theme.mutedText);
    };

    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 10 * scale);
    Label("Font Weight");
    (void)ToggleGroup(
        "weight", styles, weight, Orientation::Horizontal,
        {
            .variant = ToggleVariant::Outline,
            .itemSize = {64, 64},
            .radius = 14,
            .drawItem = card,
        }
    );
    ImGui::PopStyleVar();

    if (weight < 0) {
        ImGui::TextColored(theme.mutedText, "Choose a font weight.");
        return;
    }
    ImGui::TextColored(theme.mutedText, "Use");
    ImGui::SameLine(0, 8 * scale);
    const auto pos = ImGui::GetCursorScreenPos();
    const auto size = ImGui::CalcTextSize("weights[0]");
    ImGui::GetWindowDrawList()->AddRectFilled(
        {pos.x - 4 * scale, pos.y - 3 * scale}, {pos.x + size.x + 4 * scale, pos.y + size.y + 3 * scale},
        ImGui::GetColorU32(theme.neutral.resting.background), 6 * scale
    );
    ImGui::TextColored(theme.mutedText, "weights[%d]", weight);
    ImGui::SameLine(0, 8 * scale);
    ImGui::TextColored(theme.mutedText, "to set the font weight.");
}
