#include "Renderers.hpp"

void ComboboxDisabled() {
    static int selected = -1;
    static std::string query;
    (void)ImGida::Combobox(
        "renderer", renderers, selected, query, "Select a renderer", 216, {.disabled = true}
    );
}
