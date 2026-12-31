#include <ImGida/Style.hpp>

struct SplitterStyle {
    bool dark;
    ImGida::Color sidebar = ImGida::Color::Hex(dark ? "#171920" : "#F6F8FC");
    ImGida::Color rule = ImGida::Color::Hex(dark ? "#303441" : "#DFE4EE");
    ImGida::Color accent = ImGida::Color::Hex(dark ? "#91AFFF" : "#2E55CC");

    ImGida::Style Divider(ImGida::Padding padding = {}) const {
        return {.padding = padding,
                .border = rule,
                .hovered = {.border = accent},
                .pressed = {.border = accent},
                .focused = {.border = accent}};
    }
};
