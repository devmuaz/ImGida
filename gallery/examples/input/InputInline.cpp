#include <ImGida/Button.hpp>
#include "SearchField.hpp"

bool InputInline(const ImGida::Theme&, float scale) {
    static std::string query;
    const bool enter = SearchField(query, "Search...", 77, scale);
    ImGui::SameLine(0, 8 * scale);
    return ImGida::Button("search", "Search", {.width = 69}) || enter;
}
