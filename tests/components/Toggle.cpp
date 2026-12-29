#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Icon.hpp>
#include <ImGida/Toggle.hpp>

namespace ImGida::Tests {
    void ToggleInteractions(const Theme& theme, float scale) {
        Host host;
        bool italic = false, bold = false, locked = true;
        int changes = 0;
        ImVec2 italicPos{}, boldPos{}, lockedPos{};
        bool selectedHover = false;
        static float diameter;
        static constexpr Icon probe = [](ImDrawList&, ImVec2, float size, ImU32) {
            diameter = size;
        };
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const int first = vertices.Size;
            changes +=
                Toggle("italic", "Italic", italic, ToggleVariant::Outline, {.size = Size::Compact}, probe);
            Check(
                diameter == 14 * scale && ImGui::GetItemRectSize().y == 28 * scale,
                "compact toggle scales its icon and height once"
            );
            italicPos = ImGui::GetItemRectMin();
            italicPos.x += 16 * scale;
            italicPos.y += 14 * scale;
            // Inspect the fill before the outline, which shares the hover color in the dark theme.
            selectedHover =
                first < vertices.Size && vertices[first].col == ImGui::GetColorU32(theme.neutral.hovered);

            Check(
                !Toggle("locked", "Disabled", locked, ToggleVariant::Outline, {.disabled = true}),
                "disabled toggle never reports changes"
            );
            Check(
                !ImGui::IsItemFocused() && ImGui::GetStyle().Alpha == 1,
                "disabled toggle skips focus and restores alpha"
            );
            lockedPos = ImGui::GetItemRectMin();
            lockedPos.x += 10;
            lockedPos.y += 10;

            changes += Toggle("bold", "Bold", bold);
            boldPos = ImGui::GetItemRectMin();
            boldPos.x += 10;
            boldPos.y += 10;
            Check(ImGui::GetItemRectSize().y == 32 * scale, "standard toggle height");
        };
        host.Frame(body);
        host.Click(lockedPos, body);
        Check(locked && changes == 0, "disabled toggle keeps its selection");
        host.Click(italicPos, body);
        Check(italic && selectedHover && changes == 1, "selection shows on release while still hovered");
        host.Click(boldPos, body);
        Check(italic && bold && changes == 2, "outline and default toggle independently");
        host.Click(italicPos, body);
        Check(!italic && !selectedHover && changes == 3, "second click clears the hovered selection");
        host.Key(ImGuiKey_Tab, body);
        host.Key(ImGuiKey_Space, body);
        Check(italic && changes == 4, "Space toggles once");
        host.Key(ImGuiKey_Tab, body);
        host.Key(ImGuiKey_Enter, body);
        Check(
            !bold && locked && changes == 5, "Tab skips the disabled toggle and Enter toggles the next one"
        );

        host.Frame([&] {
            ThemeScope scope(theme, scale);
            (void)Toggle("icon", "", bold, ToggleVariant::Outline, {.size = Size::Large}, probe);
            auto size = ImGui::GetItemRectSize();
            Check(
                size.x == 36 * scale && size.x == size.y && diameter == 16 * scale,
                "large icon toggle is square"
            );
        });
    }
} // namespace ImGida::Tests
