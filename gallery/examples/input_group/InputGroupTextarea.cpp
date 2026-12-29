#include <ImGida/InputGroup.hpp>
#include <ImGida/Tooltip.hpp>
#include "FooterAction.hpp"
#include <Lucide/ImGui/Copy.hpp>
#include <Lucide/ImGui/CornerDownLeft.hpp>
#include <Lucide/ImGui/RefreshCw.hpp>
#include <cstring>
#include "AddonAction.hpp"
#include "CharacterCount.hpp"
#include "CodeHeader.hpp"

bool InputGroupTextarea(const ImGida::Theme& theme, float scale, ImFont* codeFont) {
    using namespace ImGida;
    static char code[4096] = "ImGui::Text(\"Hello, world!\");";
    static const std::string initial = code;
    static int line = 1, column = 1;
    bool run = false;
    auto trackCursor = [](ImGuiInputTextCallbackData* data) {
        std::string_view prefix(data->Buf, data->CursorPos);
        line = 1 + std::count(prefix.begin(), prefix.end(), '\n');
        column = 1 + CharacterCount(prefix.substr(prefix.rfind('\n') + 1));
        return 0;
    };
    auto editor = [&](ImVec2 size) {
        ImGui::PushStyleVarY(ImGuiStyleVar_FramePadding, 11 * scale);
        ImGui::PushStyleColor(ImGuiCol_Text, initial == code ? theme.mutedText : theme.text);
        const bool changed = ImGui::InputTextMultiline(
            "##code", code, sizeof(code), size, ImGuiInputTextFlags_CallbackAlways, trackCursor
        );
        ImGui::PopStyleColor();
        ImGui::PopStyleVar();
        return changed;
    };
    auto rule = [&](float offset) {
        const auto p = ImGui::GetCursorScreenPos();
        const float y = p.y + offset * scale;
        const float right = p.x + ImGui::GetContentRegionAvail().x + 10 * scale;
        ImGui::GetWindowDrawList()->AddRectFilled(
            {p.x - 10 * scale, y}, {right, y + scale}, ImGui::GetColorU32(theme.border)
        );
    };
    (void)InputGroup(
        "file", editor, {},
        {
            .above =
                [&] {
                    rule(32);
                    CodeHeader(theme, scale, codeFont, 2);
                    if (AddonAction(theme, scale, "reset", Lucide::ImGui::RefreshCw, 24)) {
                        std::memcpy(code, initial.c_str(), initial.size() + 1);
                        line = column = 1;
                    }
                    Tooltip("Reset code");
                    ImGui::SameLine();
                    if (AddonAction(theme, scale, "copy", Lucide::ImGui::Copy, 24))
                        ImGui::SetClipboardText(code);
                    Tooltip("Copy code");
                },
            .below =
                [&] {
                    rule(-8);
                    ImGui::AlignTextToFramePadding();
                    ImGui::TextColored(theme.mutedText, "Line %d, Column %d", line, column);
                    ImGui::SameLine();
                    run = FooterAction(theme, scale, "run", "Run", 70, Lucide::ImGui::CornerDownLeft);
                },
            .multilineHeight = 204,
        }
    );
    return run;
}
