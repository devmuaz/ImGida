#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Switch.hpp>

#include <algorithm>
#include <cmath>

namespace ImGida::Tests {
    void SwitchInteractions(const Theme& theme, float scale) {
        Host host;
        bool airplane = false, locked = false, shared = false, accepted = false;
        int changes = 0;
        ImVec2 label, disabled, cardBody, cardTrack, helper, fieldTrack;
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            changes += Switch("airplane", "Airplane Mode", airplane);
            auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
            label = {b.x - 3, (a.y + b.y) / 2};
            Check(b.y - a.y == 32 * scale, "standard switch target height");

            Check(
                !Switch("disabled", "Disabled", locked, {.disabled = true}),
                "disabled switch rejects activation"
            );
            a = ImGui::GetItemRectMin();
            disabled = {a.x + 16 * scale, a.y + 16 * scale};
            Check(ImGui::GetStyle().Alpha == 1, "disabled switch restores opacity");

            changes += SwitchField(
                "share", "Share", shared,
                {.description = "First line\nSecond line", .card = true, .width = 220}
            );
            a = ImGui::GetItemRectMin();
            b = ImGui::GetItemRectMax();
            Check(b.x - a.x == 220 * scale, "card width scales once");
            cardBody = {a.x + 15 * scale, b.y - 15 * scale};
            cardTrack = {b.x - 27 * scale, a.y + 21 * scale};

            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const int first = vertices.Size;
            const bool invalid = !accepted;
            changes += SwitchField(
                "terms", "Accept terms", accepted,
                {.description = "Required", .width = 220, .control = {.invalid = invalid}}
            );
            a = ImGui::GetItemRectMin();
            b = ImGui::GetItemRectMax();
            helper = {a.x + 10, b.y - 5};
            fieldTrack = {b.x - 16 * scale, a.y + 10 * scale};
            bool ring = false, errorLabel = false;
            for (int i = first; i < vertices.Size; ++i) {
                const auto& v = vertices[i];
                if (!(v.col & IM_COL32_A_MASK))
                    continue;
                ring |= v.pos.x > b.x + scale;
                errorLabel |= v.pos.x < b.x - 40 * scale && v.col == ImGui::GetColorU32(theme.destructive);
            }
            Check(ring == invalid && errorLabel == invalid, "switch validation updates track and label");
        };
        host.Frame(body);
        host.Frame(body);
        host.Click(disabled, body);
        host.Click(helper, body);
        Check(!locked && !accepted && changes == 0, "disabled track and plain helper are inert");
        host.Click(label, body);
        Check(airplane && changes == 1, "inline switch label toggles once");
        host.Key(ImGuiKey_Tab, body);
        host.Key(ImGuiKey_Space, body);
        Check(!airplane && changes == 2, "Space toggles focused switch");
        host.Key(ImGuiKey_Tab, body);
        host.Key(ImGuiKey_Enter, body);
        Check(shared && changes == 3, "Tab skips disabled switch and Enter activates card");
        host.Click(cardBody, body);
        Check(!shared && changes == 4, "choice card body toggles once");
        host.Click(cardTrack, body);
        Check(shared && changes == 5, "choice card track toggles once");
        host.Click(fieldTrack, body);
        Check(accepted && changes == 6, "invalid switch remains interactive");

        bool wrapped = false;
        ImVec2 lastLine{};
        const auto narrow = [&] {
            ThemeScope scope(theme, scale);
            (void)SwitchField("one", "One", locked, {.width = 118, .style = {.height = 28}});
            Check(ImGui::GetItemRectSize().y == 28 * scale, "switch field honors its minimum target height");
            (void)SwitchField(
                "multi", "A longer label on a narrow control should remain readable", wrapped,
                {.width = 118, .control = {.wrapLabel = true}, .style = {.height = 28}}
            );
            Check(ImGui::GetItemRectSize().y > 28 * scale, "wrapped labels grow beyond the minimum height");
            lastLine = {ImGui::GetItemRectMin().x + 5, ImGui::GetItemRectMax().y - 4};
        };
        host.Frame(narrow);
        host.Click(lastLine, narrow);
        Check(wrapped, "the final line of a wrapped field remains clickable");
        host.Frame(body);
        host.Frame([&] {
            ThemeScope scope(theme, scale);
            for (auto size : {Size::ExtraSmall, Size::Standard}) {
                const int first = ImGui::GetWindowDrawList()->VtxBuffer.Size;
                (void)Switch(size == Size::Standard ? "standard" : "small", "", locked, {.size = size});
                const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
                const auto bounds = ImGui::GetItemRectSize();
                const float width = size == Size::Standard ? 32.f : 24.f;
                const float height = size == Size::Standard ? 18.4f : 14.f;
                Check(bounds.x == width * scale && bounds.y == width * scale, "unlabeled switch size");
                float top = ImGui::GetItemRectMax().y, bottom = ImGui::GetItemRectMin().y;
                const ImU32 thumb = ImGui::GetColorU32(theme.switchOff.resting.foreground);
                int thumbPoints = 0;
                for (int i = first; i < vertices.Size; ++i) {
                    top = std::min(top, vertices[i].pos.y);
                    bottom = std::max(bottom, vertices[i].pos.y);
                    if (vertices[i].col == thumb)
                        ++thumbPoints;
                }
                Check(std::abs(bottom - top - height * scale) < 1.1f, "track height with AA fringe");
                Check(thumbPoints >= 24, "switch thumb has a smooth perimeter at small radii");
            }
        });
    }
} // namespace ImGida::Tests
