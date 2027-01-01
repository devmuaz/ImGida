#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/AlertDialog.hpp>
#include <ImGida/Icon.hpp>
#include <ImGida/Typography.hpp>

#include <cmath>

namespace ImGida::Tests {
    void AlertDialogInteractions(const Theme& theme, float scale) {
        Host host;
        host.io.DisplaySize = {600 * scale, 480 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        static ImVec2 pos, size, glyph;
        static float glyphSize;
        static ImU32 ink;
        constexpr Icon probe = [](ImDrawList&, ImVec2 center, float diameter, ImU32 color) {
            pos = ImGui::GetWindowPos();
            size = ImGui::GetWindowSize();
            glyph = center;
            glyphSize = diameter;
            ink = color;
        };
        bool open = true;
        int links = 0, decisions = 0;
        DialogResult last = DialogResult::None;
        AlertDialogOptions options{.confirm = "Share", .icon = probe};
        std::string_view description = "First line\nSettings";
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            auto result = AlertDialog("confirm", "Confirm?", description, open, options);
            if (result != DialogResult::None) {
                last = result;
                ++decisions;
            }
        };
        const auto settle = [&] {
            for (int i = 0; i < 6; ++i)
                host.Frame(body);
        };
        settle();
        Check(
            size.x == 384 * scale && std::abs(size.y - 167 * scale) < 2,
            "alert dialog with side media fits two description lines"
        );
        Check(
            glyph.x == pos.x + 36 * scale && glyph.y == pos.y + 36 * scale && glyphSize == 24 * scale,
            "alert icon is centered inside a 40 pixel leading tile"
        );
        host.Click({pos.x + size.x - 35 * scale, pos.y + size.y - 32 * scale}, body);
        settle();
        Check(!open && last == DialogResult::Confirm && decisions == 1, "confirmation fires exactly once");

        open = true;
        options = {.size = AlertDialogSize::Small,
                   .confirm = "Delete",
                   .destructive = true,
                   .icon = probe,
                   .link = "Settings",
                   .onLink = [&] { ++links; }};
        settle();
        Check(
            size.x == 320 * scale && std::abs(size.y - 223 * scale) < 2,
            "small alert stacks media above the heading"
        );
        Check(
            glyph.x == pos.x + size.x / 2 && glyph.y == pos.y + 36 * scale &&
                ink == ImGui::ColorConvertFloat4ToU32(theme.destructive),
            "destructive media is centered and tinted"
        );
        host.Key(ImGuiKey_Space, body);
        settle();
        Check(
            !open && links == 0 && last == DialogResult::Cancel && decisions == 2,
            "Cancel receives initial focus even with an inline link"
        );

        open = true;
        settle();
        host.Click({pos.x + size.x / 2, pos.y + 132 * scale}, body);
        host.Click({4, 4}, body);
        Check(links == 1 && open && decisions == 2, "link and backdrop leave the decision pending");
        host.Click({pos.x + 36 * scale, pos.y + size.y - 32 * scale}, body);
        settle();
        Check(!open && last == DialogResult::Cancel && decisions == 3, "left action cancels a small alert");

        host.io.DisplaySize.x = 300 * scale;
        open = true;
        settle();
        Check(size.x == 268 * scale, "small alerts keep viewport margins on narrow screens");
        host.Click({pos.x + size.x / 2 + 15 * scale, pos.y + size.y - 32 * scale}, body);
        settle();
        Check(!open && last == DialogResult::Confirm && decisions == 4, "right half confirms a narrow alert");

        open = true;
        options.closeOnConfirm = false;
        options.busyLabel = "Deleting...";
        settle();
        const auto action = [&](float side) {
            host.Click({pos.x + size.x * side, pos.y + size.y - 32 * scale}, body);
        };
        action(.75f);
        const float idleHeight = size.y;
        int messages = 0;
        options.feedback = [&] {
            ++messages;
            Caption("Working...");
        };
        options.busy = true;
        settle();
        Check(messages == 6 && size.y > idleHeight, "feedback draws once per frame above the footer");
        Check(
            open && last == DialogResult::Confirm && decisions == 5,
            "asynchronous confirmation fires once and leaves the dialog open"
        );
        action(.75f);
        action(.25f);
        host.Click({pos.x + size.x / 2, pos.y + 132 * scale}, body);
        host.Key(ImGuiKey_Escape, body);
        settle();
        Check(open && decisions == 5 && links == 1, "busy prompt blocks clicks, links and Escape");
        open = false;
        const int shown = messages;
        settle();
        Check(!open && decisions == 5 && messages == shown, "closing stops feedback without a cancellation");
        open = true;
        options.busy = false;
        options.feedback = {};
        description =
            "First line\nReview the current software license terms and conditions before proceeding";
        options.link = description.substr(description.find('\n') + 1);
        settle();
        const float center = pos.x + size.x / 2;
        host.Click({center, pos.y + 112 * scale}, body);
        Check(links == 1, "adjacent text is outside the link");
        host.Click({center, pos.y + 132 * scale}, body);
        host.Click({center, pos.y + 152 * scale}, body);
        Check(links == 3 && open && decisions == 5, "both lines of a wrapped link leave the prompt open");
        host.Key(ImGuiKey_Escape, body);
        Check(!open && last == DialogResult::Cancel && decisions == 6, "idle prompt allows Escape again");
    }
} // namespace ImGida::Tests
