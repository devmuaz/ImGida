#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/RadioGroup.hpp>

#include <cmath>

namespace ImGida::Tests {
    void RadioGroupInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {460 * scale, 420 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        const auto& theme = scale == 1.5f ? DarkTheme() : LightTheme();
        constexpr Option items[] = {
            {.id = "one", .label = "One", .description = "Select the first choice."},
            {.id = "two", .label = "Two", .disabled = true},
            {.id = "three", .label = "Three"},
        };
        int selected = -1, edits = 0;
        RadioGroupOptions options{.invalid = true, .spacing = 8};
        ImVec2 origin{}, size{};
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            const auto spacing = ImGui::GetStyle().ItemSpacing;
            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const int start = vertices.Size;
            edits += RadioGroup("number", items, selected, Orientation::Vertical, options);
            origin = ImGui::GetItemRectMin();
            size = ImGui::GetItemRectSize();
            bool errorLabel = false, errorCircle = false;
            for (int i = start; i < vertices.Size; ++i) {
                const auto& v = vertices[i];
                if (!(v.col & IM_COL32_A_MASK))
                    continue;
                // Account for the antialiased circle outline and its tessellation.
                Check(v.pos.x >= origin.x - 1.05f, "radio validation has no outer halo");
                if (v.col == ImGui::GetColorU32(theme.destructive)) {
                    errorLabel |= v.pos.x >= origin.x + 24 * scale;
                    errorCircle |= v.pos.x < origin.x + 16 * scale;
                }
            }
            const bool invalid = options.invalid && !options.disabled;
            Check(
                errorLabel == invalid && errorCircle == invalid, "radio text and outline reflect validation"
            );
            Check(
                ImGui::GetStyle().Alpha == 1 && ImGui::GetStyle().ItemSpacing.x == spacing.x &&
                    ImGui::GetStyle().ItemSpacing.y == spacing.y,
                "radio group restores opacity and spacing"
            );
        };
        auto click = [&](float x, float y) {
            host.Click({origin.x + x * scale, origin.y + y * scale}, body);
        };
        host.Frame(body);
        host.Frame(body);
        const float singleLine = size.y;
        Check(std::abs(singleLine - 90 * scale) < 2, "description and group gaps scale once");
        click(35, 58);
        Check(selected == -1 && edits == 0, "disabled radio is inert");
        click(46, 31);
        Check(selected == 0 && edits == 1, "clicking the description selects its radio");
        click(8, 8);
        Check(selected == 0 && edits == 1, "reactivating a selected radio leaves it selected");
        host.Key(ImGuiKey_DownArrow, body);
        Check(selected == 2 && edits == 2, "radio navigation skips a disabled middle item");
        host.Frame(body);
        host.Key(ImGuiKey_DownArrow, body);
        Check(selected == 0 && edits == 3, "radio navigation wraps to the first enabled item");
        options.disabled = true;
        host.Frame(body);
        host.Key(ImGuiKey_End, body);
        click(8, 82);
        Check(selected == 0 && edits == 3, "disabling a focused group blocks keyboard and pointer changes");
        options.disabled = options.invalid = false;
        host.io.DisplaySize.x = 125 * scale;
        host.Frame(body);
        host.Frame(body);
        Check(
            size.y > singleLine && size.x <= host.io.DisplaySize.x, "radio descriptions wrap in narrow fields"
        );
        click(8, size.y / scale - 8);
        Check(selected == 2 && edits == 4, "following choices move with wrapped text");
    }

    void Groups() {
        Host host;
        int selection = 0;
        int updates = 0;
        const Content body = [&] {
            if (RadioGroup("radio", choices, selection, Orientation::Horizontal))
                ++updates;
        };
        host.Frame(body);
        host.Frame(body);
        host.Click({24, 15}, body);
        host.Key(ImGuiKey_RightArrow, body);
        Check(selection == 2 && updates == 1, "radio arrows skip disabled choices");
        host.Frame(body);
        host.Key(ImGuiKey_End, body);
        Check(selection == 3, "End selects last radio");
    }
} // namespace ImGida::Tests
