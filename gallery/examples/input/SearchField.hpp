#include <ImGida/Input.hpp>
#include <ImGida/Theme.hpp>
#include <algorithm>

// Reserve room for the adjacent action and handle Enter in the editor.
static bool SearchField(std::string& query, const char* hint, float reserved, float scale) {
    const float width = std::max(1.f, ImGui::GetContentRegionAvail().x / scale - reserved);
    (void)ImGida::Input("query", query, {.placeholder = hint, .width = width});
    return ImGui::IsItemDeactivated() &&
           (ImGui::IsKeyPressed(ImGuiKey_Enter, false) || ImGui::IsKeyPressed(ImGuiKey_KeypadEnter, false));
}
