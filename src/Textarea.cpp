#include <ImGida/Textarea.hpp>
#include <ImGida/Theme.hpp>
#include "detail/TextEditor.hpp"
#include <algorithm>
#include <limits>

namespace ImGida {
    void TextOutput(std::string_view id, std::string& value, const TextOutputOptions& options) {
        const ComponentScope scope(Component::Textarea, options.style);
        const float height =
            options.height > 0 ? options.height : ImGui::GetContentRegionAvail().y / scope.Scale();
        Detail::Editor(
            id, value, {.width = options.width, .readOnly = true}, std::max({1.f, height, options.minHeight}),
            false, nullptr, false, 0, &options
        );
    }

    bool Textarea(std::string_view id, std::string& value, const InputOptions& opt, float height) {
        ComponentScope componentScope(Component::Textarea, opt.style);
        return Detail::Editor(id, value, opt, std::max(1.0f, height), false);
    }

    bool Textarea(std::string_view id, std::string& value, const InputOptions& opt, TextareaResize resize) {
        ComponentScope componentScope(Component::Textarea, opt.style);
        const float line = ImGui::GetFontSize() / Detail::ThemeSelection::Current().scale;
        resize.minHeight =
            std::max(resize.minHeight, line + 2 * Detail::textareaPaddingY + Detail::gripHeight);
        resize.maxHeight = resize.maxHeight > 0 ? std::max(resize.minHeight, resize.maxHeight)
                                                : std::numeric_limits<float>::max();
        const float height = std::clamp(resize.height, resize.minHeight, resize.maxHeight);
        return Detail::Editor(id, value, opt, height, false, &resize);
    }
} // namespace ImGida
