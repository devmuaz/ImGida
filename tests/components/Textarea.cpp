#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/Forms.hpp>
#include <ImGida/Textarea.hpp>

#include <cmath>
#include <string>

namespace ImGida::Tests {
    namespace {
        void TextOutputInteractions(const Theme& theme, float scale) {
            Host host;
            host.io.ConfigMacOSXBehaviors = false;
            host.io.DisplaySize = {430 * scale, 320 * scale};
            ImGui::GetStyle().FontSizeBase = 14;
            ImGui::GetStyle().FontScaleDpi = scale;
            static std::string clipboard;
            clipboard.clear();
            ImGui::GetPlatformIO().Platform_SetClipboardTextFn = [](ImGuiContext*, const char* text) {
                clipboard = text;
            };
            std::string query, text = "A";
            TextOutputOptions options{.style = {.foreground = Color{1, 0, 1, 1}}};
            bool focused = false, border = false;
            const Content body = [&] {
                ThemeScope scope(theme, scale);
                (void)SearchField("query", query);
                const auto available = ImGui::GetContentRegionAvail();
                border = FocusBorder([&] { TextOutput("output", text, options); }, theme.inputFocusBorder);
                focused = ImGui::IsItemActive();
                const auto size = ImGui::GetItemRectSize();
                Check(
                    std::abs(size.y - available.y) < 1 && std::abs(size.x - available.x) < 1,
                    "output fills the remaining area"
                );
            };
            const auto visibleText = [] {
                int vertices = 0;
                for (const auto* list : ImGui::GetDrawData()->CmdLists)
                    for (const auto& v : list->VtxBuffer)
                        if (v.col == IM_COL32(255, 0, 255, 255))
                            ++vertices;
                return vertices;
            };
            const auto settle = [&] {
                host.Frame(body);
                options.scroll = TextScroll::Preserve;
                options.reveal.reset();
                options.select = false;
                host.Frame(body);
                host.Frame(body);
            };
            const auto selectedText = [&] {
                clipboard.clear();
                host.io.AddKeyEvent(ImGuiMod_Ctrl, true);
                host.Key(ImGuiKey_C, body);
                host.io.AddKeyEvent(ImGuiMod_Ctrl, false);
                host.Frame(body);
                return clipboard;
            };
            settle();
            const int first = visibleText();
            Check(first > 0, "output inherits the text style");
            text += std::string(36, '\n') + "café";
            options.scroll = TextScroll::Bottom;
            settle();
            Check(visibleText() > first, "follow reaches newly appended text");
            options.scroll = TextScroll::Top;
            settle();
            Check(visibleText() == first, "top returns to first line");
            host.Click({60 * scale, 22 * scale}, body);
            const TextRange match{text.find("café"), text.size()};
            options.reveal = match;
            settle();
            host.io.AddInputCharactersUTF8("c");
            host.Frame(body);
            Check(query == "c" && visibleText() > first, "revealing a match preserves search focus");
            options.reveal = match;
            options.select = true;
            settle();
            host.io.AddInputCharactersUTF8("ignored");
            host.Frame(body);
            Check(
                selectedText() == "café" && text.ends_with("café"),
                "selected output is copyable and read-only"
            );
            Check(focused && border, "a framed output highlights its border on selection");
            options.style.borderWidth = 0;
            settle();
            Check(
                focused && !border && selectedText() == "café",
                "a borderless output remains selectable without drawing a focus ring"
            );
            host.Click({60 * scale, 90 * scale}, body);
            Check(focused && !border, "pointer focus also respects borderless output");

            // Replacing and appending to the buffer while focused must use the current byte ranges.
            text = "    x";
            options.reveal = TextRange{0, text.size()};
            options.select = true;
            settle();
            Check(selectedText() == "    x", "shorter filtered output retains indentation");
            std::string appended(65536, 'a');
            appended += "\n\tnew result";
            text += appended;
            options.reveal = TextRange{text.find('\t'), text.size()};
            options.select = true;
            settle();
            Check(selectedText() == "\tnew result", "can navigate beyond the previous buffer capacity");
        }
    } // namespace

    void TextareaStates(const Theme& theme, float scale) {
        TextOutputInteractions(theme, scale);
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
