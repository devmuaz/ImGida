#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Combobox.hpp>

#include <cstdint>
#include <string>

namespace ImGida::Tests {
    void ComboboxInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {460 * scale, 420 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        constexpr Option items[] = {
            {"a", "Apple", false, "Fruit"},       {"b", "Banana", true, "Fruit"},
            {"c", "Carrot", false, "Vegetables"}, {"d", "Daikon", false, "Vegetables"},
            {"e", "Endive", false, "Vegetables"}, {"f", "Fennel", false, "Vegetables"},
        };
        const auto& theme = scale == 1.5f ? DarkTheme() : LightTheme();
        int value = -1, edits = 0;
        std::string query;
        ComboboxOptions opt{.disabled = true,
                            .invalid = true,
                            .showClear = true,
                            .autoHighlight = true,
                            .groupSeparators = true};
        bool open = false, border = false;
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            ImGui::SetCursorScreenPos({40 * scale, 40 * scale});
            border = FocusBorder(
                [&] { edits += Combobox("produce", items, value, query, "Pick", 216, opt); },
                opt.invalid ? theme.destructive : theme.inputFocusBorder
            );
            open = ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId);
            const auto size = ImGui::GetItemRectSize();
            Check(size.x == 216 * scale && size.y == 32 * scale, "combobox trigger scales once");
        };
        auto click = [&](float x = 80, float y = 56) {
            host.Click({x * scale, y * scale}, body);
            for (int i = 0; i < 4; ++i)
                host.Frame(body);
        };
        auto type = [&](const char* text) {
            host.io.AddInputCharactersUTF8(text);
            host.Frame(body);
            host.Frame(body);
        };
        host.Frame(body);
        host.Frame(body);
        click();
        Check(!open && !border && !edits, "disabled combobox suppresses focus and errors");
        opt.disabled = false;
        click();
        Check(open && border, "invalid combobox focuses with the error border");
        type("Vege");
        host.Key(ImGuiKey_Enter, body);
        Check(
            !open && query.empty() && value == 2 && edits == 1, "group match selects the first enabled item"
        );
        opt.invalid = false;
        click();
        Check(open && border && query.empty(), "selected label reopens without filtering");
        type("nothing");
        Check(query == "nothing", "typing replaces the selected label");
        host.Key(ImGuiKey_Enter, body);
        host.Frame(body);
        Check(open && value == 2 && edits == 1, "empty results cannot change selection");
        host.Key(ImGuiKey_Escape, body);
        Check(!open && value == 2 && edits == 1 && query.empty(), "cancel restores the selected label");
        click(240);
        Check(value == -1 && edits == 2 && !open, "clear button resets only the selection");
        click(240);
        Check(open && border, "chevron opens suggestions and focuses the editor");
        click(70, 165);
        Check(open && edits == 2 && value == -1, "separator is not selectable");
        click(70, 207);
        Check(!open && value == 2 && edits == 3, "pointer selection accounts for group headings and divider");
        opt.maxListHeight = 80;
        click();
        for (int i = 0; i < 3; ++i)
            host.Key(ImGuiKey_DownArrow, body);
        host.Key(ImGuiKey_Enter, body);
        Check(!open && value == 5 && edits == 4, "keyboard navigation reaches offscreen results");
        opt.popup = true;
        opt.popupWidth = 284;
        click();
        type("app");
        Check(open && query == "app", "popup search receives focus");
        host.Key(ImGuiKey_Enter, body);
        Check(!open && value == 0 && edits == 5 && query.empty(), "popup search commits a match");
        click();
        opt.disabled = true;
        host.Frame(body);
        Check(!open && edits == 5, "disabling closes the popup without selection");
    }

    void Chips() {
        Host host;
        std::string query;
        std::uint8_t selected[] = {0, 0, 0, 0};
        int changes = 0;
        float height = 0;
        bool open = false;
        const Content body = [&] {
            if (Combobox("multi", choices, selected, query, "Pick", 144))
                ++changes;
            height = ImGui::GetItemRectSize().y;
            open = ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId);
        };
        host.Frame(body);
        host.Frame(body);
        host.Click({20, 20}, body);
        host.io.AddInputCharactersUTF8("Bet");
        host.Frame(body);
        host.Key(ImGuiKey_Enter, body);
        Check(selected[2] == 1 && changes == 1, "multi-select adds matching choice");
        for (int i = 0; i < 5; ++i)
            host.Frame(body);
        Check(open && query.empty(), "multiple selection keeps the list open after Enter");
        host.io.AddInputCharactersUTF8("Gam");
        host.Frame(body);
        Check(open && query == "Gam", "multiple selection accepts another filter");
        host.Key(ImGuiKey_Enter, body);
        host.Frame(body);
        host.Frame(body);
        Check(selected[3] && changes == 2 && height > 32, "chips wrap inside the control");
        host.Key(ImGuiKey_Backspace, body);
        Check(!selected[3] && changes == 3, "Backspace removes the last chip");
        host.Click({20, 18}, body);
        Check(selected[2] == 0 && changes == 4, "clicking chip removes selection");
        for (int i = 0; i < 5; ++i)
            host.Frame(body);
        host.Click({36, 62}, body);
        for (int i = 0; i < 5; ++i)
            host.Frame(body);
        Check(open && selected[0] && changes == 5, "pointer selection adds a chip without dismissal");
        host.io.AddInputCharactersUTF8("gam");
        host.Frame(body);
        Check(query == "gam", "input regains focus after clicking a row");
        host.Click({460, 320}, body);
        host.Frame(body);
        Check(!open && query.empty() && changes == 5, "clicking outside discards only the search text");
        host.Frame([&] {
            std::uint8_t tooFew[] = {1};
            query = "keep";
            const auto before = ImGui::GetCursorScreenPos();
            Check(!Combobox("mismatch", choices, tooFew, query), "mismatched chip state reports no change");
            Check(
                tooFew[0] == 1 && query == "keep" && ImGui::GetCursorScreenPos().y == before.y,
                "a selection length mismatch preserves the query, selection and layout"
            );
        });
    }

    void ComboboxDescriptions(float scale) {
        Host host;
        host.io.DisplaySize = {480 * scale, 360 * scale};
        ImGui::GetStyle().FontScaleDpi = scale;
        static ImVec2 first, second;
        constexpr Option entries[] = {{.id = "alpha",
                                       .label = "Alpha",
                                       .icon = [](ImDrawList&, ImVec2 p, float, ImU32) { first = p; },
                                       .description = "Production environment"},
                                      {.id = "beta",
                                       .label = "Beta",
                                       .icon = [](ImDrawList&, ImVec2 p, float, ImU32) { second = p; },
                                       .description = "Preview environment"}};
        int selected = -1, edits = 0;
        std::string query;
        const Content body = [&] {
            ThemeScope theme(LightTheme(), scale);
            edits += Combobox("deployment", entries, selected, query, "Choose", 240);
        };
        first = second = {};
        host.Frame(body);
        host.Click({36 * scale, 20 * scale}, body);
        for (int i = 0; i < 4; ++i)
            host.Frame(body);
        Check(first.y > 0 && second.y - first.y == 46 * scale, "descriptions reserve a second line per row");
        host.Click({second.x + 30 * scale, second.y + 12 * scale}, body);
        Check(edits == 1 && selected == 1 && query.empty(), "clicking the subtitle commits its option once");
    }
} // namespace ImGida::Tests
