#include <Lucide/ImGui/Globe.hpp>
#include "Timezones.hpp"

void ComboboxInputGroup() {
    static int selected = -1;
    static std::string query;
    (void)ImGida::Combobox(
        "zone", timezones, selected, query, "Select a timezone", 236, {.leadingIcon = Lucide::ImGui::Globe}
    );
}
