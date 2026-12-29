#include <ImGida/Combobox.hpp>

void ComboboxCustomItems() {
    static constexpr ImGida::Option countries[] = {
        {.id = "ar", .label = "Argentina", .description = "South America (ar)"},
        {.id = "au", .label = "Australia", .description = "Oceania (au)"},
        {.id = "br", .label = "Brazil", .description = "South America (br)"},
        {.id = "ca", .label = "Canada", .description = "North America (ca)"},
        {.id = "cn", .label = "China", .description = "Asia (cn)"},
        {.id = "co", .label = "Colombia", .description = "South America (co)"},
        {.id = "eg", .label = "Egypt", .description = "Africa (eg)"},
        {.id = "fr", .label = "France", .description = "Europe (fr)"},
        {.id = "de", .label = "Germany", .description = "Europe (de)"},
        {.id = "in", .label = "India", .description = "Asia (in)"},
        {.id = "jp", .label = "Japan", .description = "Asia (jp)"},
        {.id = "mx", .label = "Mexico", .description = "North America (mx)"},
        {.id = "us", .label = "United States", .description = "North America (us)"},
    };
    static int selected = -1;
    static std::string query;
    (void)ImGida::Combobox("country", countries, selected, query, "Search countries...", 216);
}
