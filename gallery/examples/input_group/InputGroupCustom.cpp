#include <ImGida/InputGroup.hpp>
#include "FooterAction.hpp"
#include <algorithm>
#include <cstring>

bool InputGroupCustom(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    static char draft[4096]{};
    bool submit = false;
    auto editor = [](ImVec2 size) {
        const float line = ImGui::GetTextLineHeight();
        const float wrap = std::max(1.f, size.x - ImGui::GetStyle().ScrollbarSize);
        const auto end = draft + std::strlen(draft);
        float text = ImGui::CalcTextSize(draft, end, false, wrap).y;
        if (end != draft && end[-1] == '\n')
            text += line;
        const float padding = 2 * ImGui::GetStyle().FramePadding.y;
        size.y = std::max(size.y, std::min(text, 6 * line) + padding);
        if (!draft[0]) {
            auto pos = ImGui::GetCursorScreenPos();
            pos.y += ImGui::GetStyle().FramePadding.y;
            ImGui::GetWindowDrawList()->AddText(
                pos, ImGui::GetColorU32(ImGuiCol_TextDisabled), "Autoresize textarea..."
            );
        }
        return ImGui::InputTextMultiline("##draft", draft, sizeof(draft), size, ImGuiInputTextFlags_WordWrap);
    };
    (void)InputGroup(
        "message", editor, {},
        {
            .below = [&] { submit = FooterAction(theme, scale, "submit", "Submit", 66); },
            .multilineHeight = 56,
        }
    );
    return submit;
}
