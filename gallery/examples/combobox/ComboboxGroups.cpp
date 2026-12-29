#include "Timezones.hpp"

void ComboboxGroups() {
    static int selected = -1;
    static std::string query;
    (void)ImGida::Combobox(
        "zone", timezones, selected, query, "Select a timezone", 216, {.groupSeparators = true}
    );
}
