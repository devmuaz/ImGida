#include <ImGida/Combobox.hpp>

void ComboboxPopup() {
    static constexpr ImGida::Option countries[] = {
        {"none", "Select country"}, {"ar", "Argentina"},     {"au", "Australia"}, {"br", "Brazil"},
        {"ca", "Canada"},           {"cn", "China"},         {"co", "Colombia"},  {"eg", "Egypt"},
        {"fr", "France"},           {"de", "Germany"},       {"in", "India"},     {"jp", "Japan"},
        {"mx", "Mexico"},           {"us", "United States"},
    };
    static int selected = 0;
    static std::string query;
    (void)ImGida::Combobox(
        "country", countries, selected, query, "Select country", 256, {.popup = true, .popupWidth = 284}
    );
}
