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

    // A string may move during a resize callback. Fixed storage stays in place for the entire edit.
    struct EditorBuffer {
        std::string* dynamic = nullptr;
        std::span<char> fixed;

        EditorBuffer(std::string& text) : dynamic(&text) {
        }

        EditorBuffer(std::span<char> buffer) : fixed(buffer) {
        }
    };

    void EditorFocus(const ThemeSelection& style, bool invalid, bool active, ImDrawFlags corners = 0);
    bool Editor(
        std::string_view id,
        EditorBuffer buffer,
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
