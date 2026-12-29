#include <iterator>
#include "Renderers.hpp"

void ComboboxMultiple() {
    static std::uint8_t selected[std::size(renderers)] = {1};
    static std::string query;
    (void)ImGida::Combobox("renderers", renderers, selected, query, "Select renderers", 320);
}
