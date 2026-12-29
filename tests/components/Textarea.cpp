#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/Textarea.hpp>

#include <cmath>
#include <string>

namespace ImGida::Tests {
    void TextareaStates(const Theme& theme, float scale) {
        Host host;
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        std::string message;
        float height = 64;
        int edits = 0;
        bool disabled = false, readOnly = false, nextFocused = false;
        ImVec2 label{}, end{};
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            const auto spacing = ImGui::GetStyle().ItemSpacing;
            label = ImGui::GetCursorScreenPos();
            Field(
                "feedback", "Message",
                [&] {
                    const auto pos = ImGui::GetCursorScreenPos();
                    Check(
                        std::abs(pos.y - label.y - 51 * scale) < 2, "description between label and textarea"
                    );
                    const float before = height;
                    edits += Textarea(
                        "message", message,
                        {.placeholder = "Enter text",
                         .width = 180,
                         .disabled = disabled,
                         .readOnly = readOnly,
                         .invalid = message.empty()},
                        {.height = height, .maxHeight = 120}
                    );
                    end = ImGui::GetItemRectMax();
                    Check(
                        std::abs(end.y - pos.y - before * scale) < 1 && end.x - pos.x == 180 * scale,
                        "textarea bounds include the grip and scale once"
                    );
                },
                {.description = "Write a message.", .disabled = disabled, .descriptionAbove = true}
            );
            (void)Button("next", "Next");
            nextFocused = ImGui::IsItemFocused();
            Check(ImGui::GetStyle().ItemSpacing.y == spacing.y, "textarea field restores spacing");
        };
        const auto drag = [&](float amount) {
            const float x = end.x - 5 * scale, y = end.y - 5 * scale;
            host.io.AddMousePosEvent(x, y);
            host.Frame(body);
            host.io.AddMouseButtonEvent(0, true);
            host.Frame(body);
            host.io.AddMousePosEvent(x, y + amount * scale);
            host.Frame(body);
            host.io.AddMouseButtonEvent(0, false);
            host.Frame(body);
        };
        host.Frame(body);
        host.Click({label.x + 12 * scale, label.y + 9 * scale}, body);
        host.io.AddInputCharactersUTF8("First");
        host.Frame(body);
        host.Key(ImGuiKey_Enter, body);
        host.io.AddInputCharactersUTF8("A long line that wraps without changing the stored UTF-8 café");
        host.Frame(body);
        Check(
            edits == 3 && message == "First\nA long line that wraps without changing the stored UTF-8 café",
            "label focuses the textarea and Enter inserts a newline"
        );
        host.Key(ImGuiKey_Tab, body);
        host.Frame(body);
        Check(nextFocused, "Tab leaves the editor and skips the grip");
        drag(20);
        Check(height == 84 && edits == 3, "vertical drag resizes without editing");
        drag(60);
        Check(height == 120, "textarea maximum height");
        drag(-90);
        Check(height == 64, "textarea minimum height");
        readOnly = true;
        host.Click({end.x - 50 * scale, end.y - 40 * scale}, body);
        host.io.AddInputCharactersUTF8("ignored");
        host.Frame(body);
        drag(20);
        Check(height == 84 && edits == 3, "read-only textarea allows resizing only");
        readOnly = false;
        disabled = true;
        host.Frame(body);
        drag(20);
        host.Click({end.x - 50 * scale, end.y - 40 * scale}, body);
        host.io.AddInputCharactersUTF8("ignored");
        host.Frame(body);
        Check(height == 84 && edits == 3, "disabled textarea blocks editing and resizing");
    }
} // namespace ImGida::Tests
