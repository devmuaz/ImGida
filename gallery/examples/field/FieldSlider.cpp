#include <ImGida/Field.hpp>
#include <cstdio>
#include "../Slider.hpp"

void FieldSlider(const ImGida::Theme& theme, float scale) {
    static int low = 20, high = 81;
    char description[64];
    std::snprintf(description, sizeof description, "Set your budget range ($%d - %d).", low * 10, high * 10);
    ImGida::Field(
        "price", "Price Range", [&] { ExampleSlider("budget", low, theme, scale, &high); },
        {.description = description, .descriptionAbove = true}
    );
}
