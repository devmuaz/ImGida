#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>
#include <ImGida/InputGroup.hpp>

#include <cmath>
#include <string>

namespace ImGida::Tests {
    void InputStates(const Theme& theme, float scale) {
        Host host;
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        std::string value, locked = "fixed";
        bool disabled = true;
        int edits = 0, picks = 0;
        ImVec2 label{}, file{}, editor{};
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            const auto spacing = ImGui::GetStyle().ItemSpacing;
            const float alpha = ImGui::GetStyle().Alpha;
            label = ImGui::GetCursorScreenPos();
            const bool invalid = value.empty();
            Field(
                "account", "Account",
                [&] {
                    edits += Input(
                        "value", value,
                        {.placeholder = "Required", .width = 160, .invalid = invalid, .password = true}
                    );
                    editor = ImGui::GetItemRectMin();
                    Check(std::abs(editor.y - label.y - 27 * scale) < 1, "stacked field label and gap");
                },
                {.description = "Enter a test value.", .required = true, .invalid = invalid}
            );
            Field(
                "readonly", "Locked",
                [&] {
                    Check(!Input("value", locked, {.disabled = true}), "disabled input never edits");
                    Check(!ImGui::IsItemActive(), "disabled editor never captures focus");
                },
                {.disabled = true}
            );
            file = ImGui::GetCursorScreenPos();
            picks += FileInput("picture", picks ? "photo #1.png" : "", {.width = 200, .disabled = disabled});
            const auto bounds = ImGui::GetItemRectSize();
            Check(bounds.x == 200 * scale && bounds.y == 32 * scale, "file input retains its size");
            Check(
                ImGui::GetStyle().Alpha == alpha && ImGui::GetStyle().ItemSpacing.y == spacing.y,
                "input fields restore alpha and spacing"
            );
        };
        host.Frame(body);
        host.Click({file.x + 18 * scale, file.y + 16 * scale}, body);
        Check(picks == 0, "disabled file trigger ignores clicks");
        disabled = false;
        host.Click({label.x + 8 * scale, label.y + 8 * scale}, body);
        host.io.AddInputCharactersUTF8("test");
        host.Frame(body);
        Check(value == "test" && edits == 1, "marked label focuses the masked editor");
        host.Key(ImGuiKey_Tab, body);
        host.Frame(body);
        host.Key(ImGuiKey_Enter, body);
        Check(picks == 1 && locked == "fixed", "Tab skips disabled field and Enter activates chooser");
        host.Click({file.x + 170 * scale, file.y + 16 * scale}, body);
        Check(picks == 2, "filename and action share the same target");
        disabled = true;
        host.Key(ImGuiKey_Space, body);
        Check(picks == 2, "disabled file trigger ignores keyboard activation");
    }

    void InputFocus() {
        Host host;
        std::string query;
        ImVec2 input{}, outside{};
        bool focused = false;
        int edits = 0;
        const Content body = [&] {
            edits += Input("filter", query, {.placeholder = "Filter..."});
            focused = ImGui::IsItemActive();
            input = ImGui::GetItemRectMin();
            if (!query.empty())
                ImGui::TextUnformatted("Filtered results");
            ImGui::Button("Done");
            outside = ImGui::GetItemRectMin();
        };
        const auto type = [&](const char* text) {
            host.io.AddInputCharactersUTF8(text);
            host.Frame(body);
        };
        host.Frame(body);
        host.Click({input.x + 8, input.y + 8}, body);
        type("A");
        type("é");
        Check(focused && query == "Aé" && edits == 2, "typing across frames keeps the input active");
        host.Key(ImGuiKey_Backspace, body);
        Check(focused && query == "A", "Backspace deletes one whole UTF-8 character");
        host.Key(ImGuiKey_Backspace, body);
        Check(focused && query.empty() && edits == 4, "clearing the last character preserves focus");
        type("next");
        Check(query == "next" && edits == 5, "typing can resume without clicking the empty input");
        host.Click({outside.x + 4, outside.y + 4}, body);
        type("ignored");
        Check(!focused && query == "next" && edits == 5, "clicking elsewhere ends input capture");

        std::string digits, unicode;
        ImVec2 number{}, word{};
        const Content filtered = [&] {
            (void)InputGroup("number", digits, {.filter = [](char32_t c) { return c >= '0' && c <= '9'; }});
            number = ImGui::GetItemRectMin();
            (void)Input("word", unicode, {.filter = [](char32_t c) { return c == U'é'; }});
            word = ImGui::GetItemRectMin();
        };
        host.Frame(filtered);
        host.Click({number.x + 20, number.y + 14}, filtered);
        host.io.AddInputCharactersUTF8("x12345678901.2345678901234567890-é");
        host.Frame(filtered);
        Check(digits == "123456789012345678901234567890", "the filter survives string buffer growth");
        host.Click({word.x + 20, word.y + 14}, filtered);
        host.io.AddInputCharactersUTF8("café");
        host.Frame(filtered);
        Check(unicode == "é", "the filter receives Unicode code points");
    }
} // namespace ImGida::Tests
