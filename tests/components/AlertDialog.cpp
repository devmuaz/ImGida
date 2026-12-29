#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/AlertDialog.hpp>
#include <ImGida/Icon.hpp>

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
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            auto result = AlertDialog("confirm", "Confirm?", "First line\nSettings", open, options);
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
    }
} // namespace ImGida::Tests
