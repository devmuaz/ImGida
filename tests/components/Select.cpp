#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Select.hpp>

namespace ImGida::Tests {
    void SelectInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {480 * scale, 480 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        constexpr Option items[] = {
            {"a", "Apple", false, "Fruit"},       {"b", "Banana", true, "Fruit"},
            {"c", "Carrot", false, "Vegetables"}, {"d", "Daikon", false, "Vegetables"},
            {"e", "Endive", false, "Vegetables"}, {"f", "Fennel", false, "Vegetables"},
            {"g", "Garlic", false, "Vegetables"}, {"h", "Horseradish", false, "Vegetables"},
        };
        int value = -1, edits = 0;
        bool open = false;
        SelectOptions opt{.clearable = true, .disabled = true, .invalid = true, .groupSeparators = true};
        const ImVec2 trigger{120 * scale, 225 * scale};
        const Content body = [&] {
            ThemeScope scope(scale == 1.5f ? DarkTheme() : LightTheme(), scale);
            ImGui::SetCursorScreenPos({40 * scale, trigger.y - 16 * scale});
            edits += Select("produce", items, value, "Pick", 192, opt);
            open = ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId);
            if (!open && !ImGui::IsItemActive()) {
                const auto size = ImGui::GetItemRectSize();
                Check(size.x == 192 * scale && size.y == 32 * scale, "Select trigger scales once");
            }
        };
        auto click = [&](float offset = 0) {
            host.Click({trigger.x, trigger.y + offset * scale}, body);
            host.Frame(body);
        };
        host.Frame(body);
        host.Frame(body);
        click();
        Check(!open && value == -1 && !edits, "disabled Select ignores clicks");
        opt.disabled = false;
        click();
        Check(open, "invalid Select still opens");
        click(56);
        Check(open && value == -1, "disabled Select option is inert");
        click(124);
        Check(!open && value == 2 && edits == 1, "grouped rows account for placeholder, divider and label");
        opt.invalid = false;
        click();
        click();
        Check(!open && value == 2 && edits == 1, "active choice aligns with trigger across group boundaries");

        opt.alignSelected = false;
        opt.maxPopupHeight = 144;
        value = -1;
        click();
        click(90);
        Check(!open && value == 0 && edits == 2, "edge alignment places the list below the trigger");
        opt.alignSelected = true;
        click();
        host.Key(ImGuiKey_End, body);
        host.Frame(body);
        host.Key(ImGuiKey_Enter, body);
        host.Frame(body);
        Check(!open && value == 7 && edits == 3, "End and Enter reach the last row of a scrolling list");
        opt.maxPopupHeight = 280;
        click();
        click();
        Check(!open && value == 7 && edits == 3, "reopening the final row keeps it over the trigger");
        click();
        opt.disabled = true;
        host.Frame(body);
        host.Frame(body);
        Check(!open && value == 7 && edits == 3, "disabling an open Select closes it without editing");

        opt.disabled = false;
        opt.alignSelected = false;
        opt.maxPopupHeight = 144;
        value = -1;
        click();
        host.io.AddMousePosEvent(trigger.x, trigger.y + 156 * scale);
        for (int i = 0; i < 60; ++i)
            host.Frame(body);
        Check(open && value == -1 && edits == 3, "hovering a scroll arrow never selects a row");
        click(146);
        Check(!open && value == 7 && edits == 4, "bottom arrow reveals the last option");
        click();
        host.io.AddMousePosEvent(trigger.x, trigger.y + 92 * scale);
        host.Frame(body);
        host.io.AddMouseWheelEvent(0, 8);
        host.Frame(body);
        host.Frame(body);
        click(62);
        Check(!open && value == -1 && edits == 5, "wheel scrolling reaches the clearable placeholder");
    }

    void SelectTypeahead() {
        Host host;
        constexpr Option items[] = {
            {.id = "za", .label = "ZA", .description = "South Africa"},
            {.id = "ws", .label = "WS", .disabled = true, .description = "Samoa"},
            {.id = "es", .label = "ES", .description = "Spain"},
            {.id = "lk", .label = "LK", .description = "Sri Lanka"},
            {.id = "nz", .label = "New Zealand"},
        };
        int selected = -1, edits = 0;
        const Content body = [&] {
            edits += Select("country", items, selected, "Country", 200, {.alignSelected = false});
        };
        const auto type = [&](const char* text) {
            host.io.AddInputCharactersUTF8(text);
            // The matching row receives focus on the following submission.
            for (int i = 0; i < 4; ++i)
                host.Frame(body);
        };
        const auto open = [&] {
            host.Click({40, 24}, body);
            host.Frame(body);
            host.Frame(body);
        };
        host.Frame(body);
        open();
        type("S");
        type("r");
        Check(selected == -1 && edits == 0, "typing moves focus without committing a selection");
        host.Key(ImGuiKey_Enter, body);
        Check(selected == 3 && edits == 1, "description prefix spans frames and ignores case");
        open();
        type("s");
        type("s");
        host.Key(ImGuiKey_Enter, body);
        Check(selected == 2 && edits == 2, "repeating the initial cycles past disabled choices");
        open();
        type("so");
        const float delta = host.io.DeltaTime;
        host.io.DeltaTime = 1;
        host.Frame(body);
        host.io.DeltaTime = delta;
        type("newz");
        host.Key(ImGuiKey_Enter, body);
        Check(selected == 4 && edits == 3, "expired prefix resets and label matching skips spaces");
    }
} // namespace ImGida::Tests
