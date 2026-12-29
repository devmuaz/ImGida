#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/Command.hpp>

#include <string>

namespace ImGida::Tests {
    void CommandInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {500 * scale, 420 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        const auto& theme = scale == 1.5f ? DarkTheme() : LightTheme();
        constexpr Option commands[] = {
            {"a", "Alpha", false, "First", "⌘A", TestIcon},
            {"b", "Beta", true, "First"},
            {"c", "Charlie", false, "First"},
            {"d", "Delta", false, "Second"},
            {"e", "Echo", false, "Second"},
            {"f", "Foxtrot", false, "Second"},
        };
        std::string query;
        bool open = false;
        int picked = -1, calls = 0, behind = 0;
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            behind += Button("behind", "Behind");
            const int result = CommandDialog("picker", commands, query, open, "Search", 96);
            if (result >= 0) {
                picked = result;
                ++calls;
            }
        };
        auto show = [&] {
            host.Frame(body);
            open = true;
            query.clear();
            for (int i = 0; i < 6; ++i)
                host.Frame(body);
        };
        show();
        host.io.AddInputCharactersUTF8("cHa");
        host.Frame(body);
        Check(query == "cHa", "command dialog focuses the search field on open");
        host.Key(ImGuiKey_Enter, body);
        Check(
            !open && picked == 2 && calls == 1,
            "filtered selection returns its original index and closes once"
        );

        show();
        host.Key(ImGuiKey_DownArrow, body);
        host.Key(ImGuiKey_Enter, body);
        Check(
            !open && picked == 2 && calls == 2, "reopening resets the highlight and arrows skip disabled rows"
        );
        show();
        host.Key(ImGuiKey_UpArrow, body);
        host.Key(ImGuiKey_Enter, body);
        Check(!open && picked == 5 && calls == 3, "command selection wraps to the last scrollable result");

        show();
        host.Click({190 * scale, 256 * scale}, body);
        Check(open && calls == 3, "disabled command cannot be invoked");
        host.Click({190 * scale, 224 * scale}, body);
        Check(!open && picked == 0 && calls == 4, "clicking a command closes the palette");
        show();
        host.io.AddInputCharactersUTF8("no results");
        host.Frame(body);
        host.Key(ImGuiKey_Enter, body);
        Check(open && calls == 4, "empty results cannot invoke a command");
        host.Key(ImGuiKey_Escape, body);
        Check(!open && calls == 4, "Escape dismisses the command palette without choosing");
        show();
        host.Click({20, 20}, body);
        Check(!open && calls == 4 && behind == 0, "command backdrop dismisses without click-through");
    }
} // namespace ImGida::Tests
