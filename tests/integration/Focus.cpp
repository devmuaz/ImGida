#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/Forms.hpp>
#include <ImGida/Splitter.hpp>
#include <ImGida/Input.hpp>
#include <ImGida/InputGroup.hpp>
#include <ImGida/InputOTP.hpp>
#include <ImGida/Textarea.hpp>
#include <ImGida/Window.hpp>

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

namespace ImGida::Tests {
    static void FocusAcrossPanes() {
        Host host;
        float size = 90;
        bool focus = false;
        int escapes = 0;
        std::string query;
        std::string output = "Selectable text";
        const Content body = [&] {
            escapes += WorkspaceShortcut(ImGuiKey_Escape);
            (void)Splitter(
                "panes", size, [&] { (void)SearchField("search", query, {.focusEditor = focus}); },
                [&] { TextOutput("text", output); }, {.orientation = Orientation::Vertical}
            );
        };
        host.Frame(body);
        host.Frame(body);
        host.Click({36, 128}, body);
        host.Key(ImGuiKey_Escape, body);
        Check(escapes == 1, "read-only output yields to workspace navigation");
        focus = true;
        host.Frame(body);
        focus = false;
        host.Frame(body);
        host.io.AddInputCharactersUTF8("test");
        host.Frame(body);
        Check(query == "test", "a search field can take focus from a later pane's output");
        host.Key(ImGuiKey_Escape, body);
        Check(escapes == 1, "active editors keep their cancel shortcut");
    }

    void FocusAppearance(const Theme& theme) {
        FocusAcrossPanes();
        Host host;
        std::string value;
        bool editor = false, buttonFocused = false;
        int activations = 0;
        std::vector<ImDrawVert> button;
        const Content body = [&] {
            ThemeScope scope(theme);
            editor =
                FocusBorder([&] { (void)Input("input", value, {.width = 220}); }, theme.inputFocusBorder);
            const auto size = ImGui::GetItemRectSize();
            Check(size.x == 220 && size.y == 32, "focus preserves field size");
            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const int start = vertices.Size;
            if (Button("save", "Save"))
                ++activations;
            button.assign(vertices.Data + start, vertices.Data + vertices.Size);
            buttonFocused = ImGui::IsItemFocused() && host.io.NavVisible;
        };
        host.Frame(body);
        host.Frame(body);
        Check(!editor && !buttonFocused, "idle controls have no focus indicator");
        host.Click({42, 20}, body);
        Check(editor && !buttonFocused, "pointer focus highlights only the editor border");
        const auto resting = button;
        host.Key(ImGuiKey_Tab, body);
        host.Frame(body);
        Check(!editor && buttonFocused, "Tab reaches the button and clears the editor border");
        Check(
            std::equal(
                resting.begin(), resting.end(), button.begin(), button.end(),
                [](const ImDrawVert& a, const ImDrawVert& b) {
                    return a.pos.x == b.pos.x && a.pos.y == b.pos.y && a.col == b.col;
                }
            ),
            "keyboard focus leaves button geometry and colors unchanged"
        );
        host.Key(ImGuiKey_Space, body);
        Check(activations == 1, "a focused button still activates once with Space");
        host.Click({310, 300}, body);
        Check(!editor && !buttonFocused, "blur clears the focus indicator");

        host.io.AddMousePosEvent(30, 60);
        host.Frame(body);
        const auto hovered = button;
        host.io.AddMouseButtonEvent(0, true);
        host.Frame(body);
        Check(hovered.size() == button.size(), "press preserves button geometry");
        bool highlighted = false;
        for (std::size_t i = 0; i < button.size(); ++i) {
            const auto& a = hovered[i];
            const auto& b = button[i];
            Check(a.pos.x == b.pos.x && a.pos.y == b.pos.y, "press keeps the button and label stationary");
            highlighted |= a.col == ImGui::GetColorU32(theme.accent.hovered) &&
                           b.col == ImGui::GetColorU32(theme.accent.pressed);
        }
        Check(highlighted, "press changes the hover fill to the pressed color");
        host.io.AddMouseButtonEvent(0, false);
        host.Frame(body);
        Check(activations == 2, "release activates the button once");

        auto checkEditor = [&](const Content& submit) {
            const Content render = [&] {
                ThemeScope scope(theme);
                editor = FocusBorder(submit, theme.inputFocusBorder);
            };
            host.Frame(render);
            host.Frame(render);
            host.Click({42, 20}, render);
            Check(editor, "editor focus uses the shared border");
            host.Click({310, 300}, render);
            Check(!editor, "editor blur restores idle border");
        };
        checkEditor([&] { (void)Textarea("notes", value); });
        float height = 64;
        checkEditor([&] { (void)Textarea("resizable", value, {}, {.height = height}); });
        checkEditor([&] { (void)InputGroup("group", value); });
        char draft[64]{};
        checkEditor([&] {
            (void)InputGroup(
                "custom",
                [&](ImVec2 size) { return ImGui::InputTextMultiline("##draft", draft, sizeof(draft), size); },
                {}, {.multilineHeight = 56}
            );
        });
        checkEditor([&] { (void)InputOTP("code", value); });
        const Content invalidOTP = [&] {
            ThemeScope scope(theme);
            Check(
                FocusBorder(
                    [&] { (void)InputOTP("invalid-code", value, {.groupSize = 2, .invalid = true}); },
                    theme.destructive
                ),
                "invalid OTP keeps the error border with and without focus"
            );
        };
        host.Frame(invalidOTP);
        host.Click({42, 20}, invalidOTP);
    }
} // namespace ImGida::Tests
