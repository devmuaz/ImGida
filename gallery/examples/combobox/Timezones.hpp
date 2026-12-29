#include <ImGida/Combobox.hpp>

constexpr ImGida::Option timezones[] = {
    {"ny", "(GMT-5) New York", false, "Americas"},   {"la", "(GMT-8) Los Angeles", false, "Americas"},
    {"chi", "(GMT-6) Chicago", false, "Americas"},   {"tor", "(GMT-5) Toronto", false, "Americas"},
    {"van", "(GMT-8) Vancouver", false, "Americas"}, {"sao", "(GMT-3) São Paulo", false, "Americas"},
    {"lon", "(GMT+0) London", false, "Europe"},      {"par", "(GMT+1) Paris", false, "Europe"},
    {"ber", "(GMT+1) Berlin", false, "Europe"},      {"rom", "(GMT+1) Rome", false, "Europe"},
    {"mad", "(GMT+1) Madrid", false, "Europe"},      {"tok", "(GMT+9) Tokyo", false, "Asia"},
    {"sha", "(GMT+8) Shanghai", false, "Asia"},      {"sin", "(GMT+8) Singapore", false, "Asia"},
    {"dub", "(GMT+4) Dubai", false, "Asia"},         {"syd", "(GMT+10) Sydney", false, "Oceania"},
    {"auk", "(GMT+12) Auckland", false, "Oceania"},
};
