#include <ImGida/InputGroup.hpp>
#include <Lucide/ImGui/Search.hpp>
#include "AddonText.hpp"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <iterator>

void InputGroupBasic(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    static std::string query;
    constexpr std::string_view names[] = {
        "Badge",  "Button",    "Checkbox", "Field",  "Input",    "Label",
        "Select", "Separator", "Spinner",  "Switch", "Textarea", "Toggle",
    };
    auto matches = [&](std::string_view name) {
        auto equal = [](unsigned char a, unsigned char b) {
            return std::tolower(a) == std::tolower(b);
        };
        return std::search(name.begin(), name.end(), query.begin(), query.end(), equal) != name.end();
    };
    (void)InputGroup(
        "search", query, {.placeholder = "Search..."},
        {
            .leading = [&] { DrawIcon(Lucide::ImGui::Search, 16, theme.mutedText); },
            .trailing =
                [&] {
                    const int n = std::count_if(std::begin(names), std::end(names), matches);
                    char count[16];
                    std::snprintf(count, sizeof(count), "%d result%s", n, n == 1 ? "" : "s");
                    const float space =
                        ImGui::GetContentRegionAvail().x - AddonTextWidth(theme, scale, count) * scale;
                    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + std::max(0.f, space));
                    AddonText(theme, count);
                },
            .trailingWidth = AddonTextWidth(theme, scale, "12 results"),
        }
    );
}
