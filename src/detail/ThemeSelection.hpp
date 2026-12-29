#pragma once

#include <ImGida/Theme.hpp>

namespace ImGida::Detail {

    struct ThemeSelection {
        const Theme& theme;
        float scale;

        static ThemeSelection Current() noexcept;
    };

} // namespace ImGida::Detail
