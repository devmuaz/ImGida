#include <ImGida/Select.hpp>

void SelectScrollable() {
    constexpr ImGida::Option zones[] = {
        {"est", "Eastern Standard Time", false, "North America"},
        {"cst", "Central Standard Time", false, "North America"},
        {"mst", "Mountain Standard Time", false, "North America"},
        {"pst", "Pacific Standard Time", false, "North America"},
        {"akst", "Alaska Standard Time", false, "North America"},
        {"hst", "Hawaii Standard Time", false, "North America"},

        {"gmt", "Greenwich Mean Time", false, "Europe & Africa"},
        {"cet", "Central European Time", false, "Europe & Africa"},
        {"eet", "Eastern European Time", false, "Europe & Africa"},
        {"west", "Western European Summer Time", false, "Europe & Africa"},
        {"cat", "Central Africa Time", false, "Europe & Africa"},
        {"eat", "East Africa Time", false, "Europe & Africa"},

        {"msk", "Moscow Time", false, "Asia"},
        {"ist", "India Standard Time", false, "Asia"},
        {"china", "China Standard Time", false, "Asia"},
        {"jst", "Japan Standard Time", false, "Asia"},
        {"kst", "Korea Standard Time", false, "Asia"},
        {"ict", "Indochina Time", false, "Asia"},

        {"awst", "Australian Western Standard Time", false, "Australia & Pacific"},
        {"acst", "Australian Central Standard Time", false, "Australia & Pacific"},
        {"aest", "Australian Eastern Standard Time", false, "Australia & Pacific"},
        {"nzst", "New Zealand Standard Time", false, "Australia & Pacific"},
        {"fjt", "Fiji Time", false, "Australia & Pacific"},

        {"art", "Argentina Time", false, "South America"},
        {"bot", "Bolivia Time", false, "South America"},
        {"brt", "Brasília Time", false, "South America"},
        {"clt", "Chile Standard Time", false, "South America"},
    };
    static int zone = -1;
    (void)ImGida::Select("zone", zones, zone, "Select a timezone", 256, {.maxPopupHeight = 474});
}
