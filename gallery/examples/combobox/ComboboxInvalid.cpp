#include "Renderers.hpp"

void ComboboxInvalid() {
    static int selected = -1;
    static std::string query;
    (void)ImGida::Combobox(
        "renderer", renderers, selected, query, "Select a renderer", 216, {.invalid = selected < 0}
    );
}
