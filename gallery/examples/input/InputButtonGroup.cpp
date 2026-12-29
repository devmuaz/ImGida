#include <ImGida/ButtonGroup.hpp>
#include <ImGida/Field.hpp>
#include "SearchField.hpp"

bool InputButtonGroup(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    static std::string query;
    bool search = false;
    Field("search", "Search", [&] {
        ButtonGroup(
            "bar",
            {
                [&] { search = SearchField(query, "Type to search...", 69, scale); },
                [&] { search |= Button("go", "Search", {.variant = ButtonVariant::Outline, .width = 69}); },
            }
        );
    });
    return search;
}
