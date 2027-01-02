#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/Icon.hpp>
#include <ImGida/InputGroup.hpp>

#include <cmath>
#include <cstring>
#include <string>

namespace ImGida::Tests {
    void InputGroupStates(const Theme& theme, float scale) {
        Host host;
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        std::string value;
        char draft[128]{};
        bool disabled = false, focus = false;
        int edits = 0, customEdits = 0, actions = 0;
        ImVec2 label{}, prefix{}, button{}, custom{};
        ImVec2 search{}, key{}, keyEnd{}, group{}, groupEnd{};
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            const auto spacing = ImGui::GetStyle().ItemSpacing;
            const float itemWidth = ImGui::CalcItemWidth();
            label = ImGui::GetCursorScreenPos();
            Field(
                "field", "Search",
                [&] {
                    edits += InputGroup(
                        "query", value, {.width = 260, .disabled = disabled},
                        {
                            .leading =
                                [&] {
                                    DrawIcon(TestIcon, 16);
                                    prefix = ImGui::GetItemRectMin();
                                },
                            .trailing =
                                [&] {
                                    actions += Button("go", "Go", {.size = Size::ExtraSmall});
                                    button = ImGui::GetItemRectMin();
                                },
                            .trailingWidth = 40,
                        }
                    );
                    const auto size = ImGui::GetItemRectSize();
                    Check(size.x == 260 * scale && size.y == 32 * scale, "input group uses one scaled row");
                },
                {.disabled = disabled}
            );
            int calls = 0;
            auto editor = [&](ImVec2 size) {
                ++calls;
                Check(
                    std::abs(size.x - 240 * scale) < 2 && size.y == 56 * scale,
                    "custom editor receives available width and scaled height"
                );
                custom = ImGui::GetCursorScreenPos();
                return ImGui::InputTextMultiline("##editor", draft, sizeof(draft), size);
            };
            customEdits += InputGroup(
                "block", editor, {.width = 260, .disabled = disabled},
                {
                    .above = [] { ImGui::TextUnformatted("Header"); },
                    .below = [] { ImGui::TextUnformatted("Footer"); },
                    .multilineHeight = 56,
                    .focusEditor = focus,
                }
            );
            Check(calls == 1, "custom editor is submitted once");
            (void)InputGroup(
                "shortcut", value, {.width = 260},
                {
                    .leading =
                        [&] {
                            DrawIcon(TestIcon, 16);
                            search = ImGui::GetItemRectMin();
                        },
                    .trailing =
                        [&] {
                            ImGui::Dummy({27 * scale, 20 * scale});
                            key = ImGui::GetItemRectMin();
                            keyEnd = ImGui::GetItemRectMax();
                        },
                    .trailingWidth = 27,
                    .trailingInset = 6,
                }
            );
            group = ImGui::GetItemRectMin();
            groupEnd = ImGui::GetItemRectMax();
            Check(
                spacing.y == ImGui::GetStyle().ItemSpacing.y && itemWidth == ImGui::CalcItemWidth(),
                "input groups restore host spacing and item width"
            );
        };
        const auto type = [&](const char* text) {
            host.io.AddInputCharactersUTF8(text);
            host.Frame(body);
        };
        host.Frame(body);
        host.Frame(body);
        Check(
            std::abs(search.x - group.x - 10 * scale) <= 1 && std::abs(key.y - group.y - 6 * scale) <= 1 &&
                std::abs(groupEnd.y - keyEnd.y - 6 * scale) <= 1 &&
                std::abs(groupEnd.x - keyEnd.x - 6 * scale) <= 1,
            "keycap gets even insets without shifting the leading icon"
        );
        host.Click({label.x + 10 * scale, label.y + 8 * scale}, body);
        type("A");
        Check(value == "A" && edits == 1, "field label focuses grouped editor");
        host.Click({button.x + 8 * scale, button.y + 8 * scale}, body);
        Check(actions == 1 && edits == 1, "addon activation does not report a text edit");
        host.Click({prefix.x + 6 * scale, prefix.y + 6 * scale}, body);
        host.Frame(body);
        type("B");
        Check(edits == 2 && value.find('B') != value.npos, "clicking a passive prefix focuses the editor");
        focus = true;
        host.Frame(body);
        focus = false;
        host.Frame(body);
        type("line");
        host.Key(ImGuiKey_Enter, body);
        type("two");
        Check(
            customEdits == 3 && std::strcmp(draft, "line\ntwo") == 0,
            "custom control receives focus and forwards edits"
        );
        disabled = true;
        host.Frame(body);
        host.Click({button.x + 8 * scale, button.y + 8 * scale}, body);
        host.Click({custom.x + 12 * scale, custom.y + 8 * scale}, body);
        type("ignored");
        Check(actions == 1 && customEdits == 3 && edits == 2, "disabled group blocks controls and add-ons");
    }

    void InputGroupCustomSlots(const Theme& theme, float scale) {
        Host host;
        host.io.DisplaySize = {400 * scale, 200 * scale};
        ImGui::GetStyle().FontScaleDpi = scale;
        char value[32]{};
        int edits = 0;
        ImVec2 prefix{}, start{}, end{}, suffix{};
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            const auto origin = ImGui::GetCursorScreenPos();
            Check(!InputGroup("absent", InputGroupControl{}), "missing editor reports no edit");
            Check(ImGui::GetCursorScreenPos().y == origin.y, "missing editor takes no layout space");
            edits += InputGroup(
                "amount",
                [&](ImVec2 size) {
                    const bool changed = ImGui::InputText("##amount", value, sizeof(value));
                    start = ImGui::GetItemRectMin();
                    end = ImGui::GetItemRectMax();
                    Check(
                        std::abs(end.x - start.x - size.x) < 1, "native editor inherits the allocated width"
                    );
                    return changed;
                },
                {.width = 240},
                {
                    .leading =
                        [&] {
                            ImGui::TextUnformatted("$");
                            prefix = ImGui::GetItemRectMax();
                        },
                    .trailing =
                        [&] {
                            ImGui::TextUnformatted("USD");
                            suffix = ImGui::GetItemRectMin();
                        },
                    .trailingWidth = 500,
                }
            );
        };
        host.Frame(body);
        host.Frame(body);
        Check(prefix.x < start.x && end.x <= suffix.x, "inline add-ons stay outside the editor");
        Check(end.x - start.x >= 100 * scale, "oversized suffix leaves at least half the remaining row");
        host.Click({start.x + 8 * scale, start.y + 8 * scale}, body);
        host.io.AddInputCharactersUTF8("42");
        host.Frame(body);
        Check(edits == 1 && std::strcmp(value, "42") == 0, "inline editor forwards one edit between add-ons");
    }

    void CopyFieldInteractions(const Theme& theme, float scale) {
        Host host;
        host.io.ConfigMacOSXBehaviors = false;
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        static std::string clipboard;
        static bool feedback;
        ImGui::GetPlatformIO().Platform_SetClipboardTextFn = [](ImGuiContext*, const char* text) {
            clipboard = text;
        };
        auto compact = theme;
        compact.controlSize = Size::Compact;
        const std::string longText = std::string(128, 'A') + "é-tail";
        std::string_view value = std::string_view(longText).substr(0, longText.size() - 5);
        bool disabled = false;
        int copies = 0;
        ImVec2 action{}, editor{};
        const Content body = [&] {
            ThemeScope scope(compact, scale);
            feedback = false;
            copies += CopyField(
                "path", value,
                {.width = 180, .disabled = disabled, .copiedIcon = [](ImDrawList&, ImVec2, float, ImU32) {
                     feedback = true;
                 }}
            );
            const auto size = ImGui::GetItemRectSize();
            Check(
                size.x == 180 * scale && size.y == compact.ControlDimensions().height * scale,
                "copy field follows compact input dimensions"
            );
            const auto start = ImGui::GetItemRectMin();
            action = {start.x + size.x - size.y / 2, start.y + size.y / 2};
            editor = {start.x + 30 * scale, action.y};
        };
        host.Frame(body);
        host.Frame(body);
        host.Click(action, body);
        host.Frame(body);
        Check(copies == 1 && clipboard == value && feedback, "button copies the full borrowed UTF-8 value");
        value = "another path";
        host.Frame(body);
        Check(!feedback, "changing the displayed value clears copy feedback");
        host.Click(editor, body);
        host.io.AddInputCharactersUTF8("ignored");
        host.Frame(body);
        host.io.AddKeyEvent(ImGuiMod_Ctrl, true);
        host.Key(ImGuiKey_A, body);
        host.Key(ImGuiKey_C, body);
        host.io.AddKeyEvent(ImGuiMod_Ctrl, false);
        host.Frame(body);
        Check(clipboard == value && copies == 1, "read-only text remains selectable for ordinary copying");
        disabled = true;
        clipboard = "untouched";
        host.Click(action, body);
        disabled = false;
        value = {};
        host.Click(action, body);
        Check(clipboard == "untouched" && copies == 1, "disabled and empty fields preserve the clipboard");
        value = "available";
        host.Click(action, body);
        host.io.DeltaTime = 2;
        host.Frame(body);
        Check(copies == 2 && !feedback, "copy feedback expires without a value change");
        ImGui::GetPlatformIO().Platform_SetClipboardTextFn = nullptr;
        host.Click(action, body);
        Check(copies == 2 && !feedback, "missing clipboard handler never reports a copy");
    }
} // namespace ImGida::Tests
