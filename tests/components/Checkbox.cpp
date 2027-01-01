#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Checkbox.hpp>
#include <ImGida/Field.hpp>

namespace ImGida::Tests {
    void CheckboxInteractions(const Theme& theme, float scale) {
        Host host;
        bool accepted = false, locked = false;
        CheckState group = CheckState::Indeterminate;
        int changes = 0;
        ImVec2 label, disabled, indicator;
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const int start = vertices.Size;
            const bool invalid = !accepted;
            changes += Checkbox("accept", "Accept terms", accepted, {.invalid = invalid});
            const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
            label = {b.x - 4, (a.y + b.y) / 2};
            Check(b.y - a.y == 32 * scale, "checkbox keeps its hit target across validation states");
            const float fringe = BorderFringe(scale);
            bool ring = false, errorLabel = false;
            for (int i = start; i < vertices.Size; ++i) {
                const auto& vertex = vertices[i];
                if (!(vertex.col & IM_COL32_A_MASK))
                    continue;
                ring |= vertex.pos.x < a.x - fringe;
                errorLabel |=
                    vertex.pos.x > a.x + 24 * scale && vertex.col == ImGui::GetColorU32(theme.destructive);
            }
            Check(ring == invalid && errorLabel == invalid, "checkbox validation colors the label and ring");

            Check(
                !Checkbox("locked", "Locked", locked, {.disabled = true, .invalid = true}),
                "disabled checkbox rejects activation"
            );
            disabled = ImGui::GetItemRectMin();
            disabled.x += 8 * scale;
            disabled.y += 16 * scale;
            Check(ImGui::GetStyle().Alpha == 1, "disabled checkbox restores host opacity");

            if (Checkbox("all", "", group))
                ++changes;
            indicator = ImGui::GetItemRectMin();
            indicator.x += 8 * scale;
            indicator.y += 16 * scale;
            Check(ImGui::GetItemRectSize().x == 16 * scale, "empty checkbox label reserves no gap");
            FieldDescription("A helper that wraps onto more than one line.", 90);
            Check(
                ImGui::GetItemRectSize().x <= 90 * scale &&
                    ImGui::GetItemRectSize().y > ImGui::GetFontSize() * 2,
                "field description wraps within its logical width"
            );
        };
        host.Frame(body);
        host.Frame(body);
        host.Click(disabled, body);
        Check(!locked && changes == 0, "disabled checkbox preserves the value");
        host.Click(indicator, body);
        Check(group == CheckState::Checked && changes == 1, "mixed checkbox activates to checked");
        host.Click(label, body);
        Check(accepted && changes == 2, "checkbox label changes the value once");
        host.Key(ImGuiKey_Tab, body);
        host.Key(ImGuiKey_Space, body);
        Check(!accepted && changes == 3, "keyboard activation restores the invalid state");
        host.Key(ImGuiKey_Tab, body);
        host.Key(ImGuiKey_Enter, body);
        Check(group == CheckState::Unchecked && changes == 4, "Tab skips disabled checkbox");

        ImGui::GetStyle().FontScaleDpi = scale;
        host.io.DisplaySize = {150 * scale, 320 * scale};
        const Content wrapped = [&] {
            ThemeScope scope(theme, scale);
            const float width = ImGui::GetContentRegionAvail().x;
            changes += Checkbox(
                "long", "Keep this application running in the background", accepted, {.wrapLabel = true}
            );
            const auto size = ImGui::GetItemRectSize();
            Check(size.x == width && size.y > 32 * scale, "a long checkbox label expands vertically");
            label = ImGui::GetItemRectMax();
            label.x -= 8 * scale;
            label.y -= 8 * scale;
        };
        host.Frame(wrapped);
        host.Click(label, wrapped);
        Check(accepted && changes == 5, "the last line of a wrapped checkbox toggles the value");
    }
} // namespace ImGida::Tests
