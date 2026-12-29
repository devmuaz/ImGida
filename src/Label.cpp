#include <ImGida/Label.hpp>
#include "detail/Primitives.hpp"

namespace ImGida {
    bool Label(std::string_view text, bool disabled) {
        const auto& theme = Detail::ThemeSelection::Current().theme;
        return Detail::InteractiveLabel(text, disabled ? theme.mutedText : theme.text, disabled);
    }

    bool Detail::InteractiveLabel(std::string_view text, ImVec4 color, bool disabled, float paddingY) {
        if (text.empty())
            return false;
        const Detail::Skin skin(text);
        const auto size =
            DrawTextAtCursor(text, color, {.medium = true, .tight = true, .paddingY = paddingY});
        if (disabled || size.x <= 0) {
            ImGui::Dummy(size);
            return false;
        }
        // A passive text item lets the window take the press and cancel the editor's focus request.
        ImGui::InvisibleButton("##label", size);
        return ImGui::IsItemClicked();
    }
} // namespace ImGida
