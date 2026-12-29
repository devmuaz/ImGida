#include <ImGida/Field.hpp>
#include <ImGida/InputGroup.hpp>
#include <Lucide/ImGui/Search.hpp>
#include <ImGida/Theme.hpp>

void InputGroupInlineStart(const ImGida::Theme& theme, float) {
    using namespace ImGida;
    static std::string query;
    Field(
        "search", "Input",
        [&] {
            (void)InputGroup(
                "query", query, {.placeholder = "Search..."},
                {
                    .leading = [&] { DrawIcon(Lucide::ImGui::Search, 16, theme.mutedText); },
                }
            );
        },
        {.description = "Icon positioned at the start."}
    );
}
