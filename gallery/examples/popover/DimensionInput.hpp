#include <ImGida/Input.hpp>
#include <ImGida/Label.hpp>
#include <ImGida/Theme.hpp>

inline void DimensionInput(const char* label, std::string& value, float column, float scale) {
    const auto start = ImGui::GetCursorPos();
    const float offset = column * scale;
    const bool inlineLabel = ImGui::GetContentRegionAvail().x >= offset + 72 * scale;
    if (inlineLabel)
        ImGui::SetCursorPosY(start.y + (32 * scale - ImGui::GetFontSize()) / 2);
    const bool focus = ImGida::Label(label);
    if (inlineLabel) {
        ImGui::SameLine(start.x + offset);
        ImGui::SetCursorPosY(start.y);
    }
    if (focus)
        ImGui::SetKeyboardFocusHere();
    (void)ImGida::Input(label, value);
}
