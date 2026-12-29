#include "Renderers.hpp"

void ComboboxClear() {
    static int selected = 0;
    static std::string query;
    (void)ImGida::Combobox(
        "renderer", renderers, selected, query, "Select a renderer", 216, {.showClear = true}
    );
}
