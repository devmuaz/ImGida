#pragma once

#include "Primitives.hpp"
#include <ImGida/Input.hpp>

namespace ImGida {
    struct TextareaResize;
    struct TextOutputOptions;
} // namespace ImGida

namespace ImGida::Detail {
    inline constexpr float textareaPaddingY = 11;
    inline constexpr float gripHeight = 10;

    void EditorFocus(const ThemeSelection& style, bool invalid, bool active, ImDrawFlags corners = 0);
    bool Editor(
        std::string_view id,
        std::string& value,
        const InputOptions& opt,
        float multilineHeight,
        bool grouped,
        const TextareaResize* resize = nullptr,
        bool selectAll = false,
        float paddingX = 0,
        const TextOutputOptions* output = nullptr
    );
    bool InlineEditor(std::string& value, const InputOptions& options, bool selectAll, float paddingX = 0);
} // namespace ImGida::Detail
