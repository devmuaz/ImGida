#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Select.hpp>
#include <ImGida/Layout.hpp>

#include <cmath>

namespace ImGida::Tests {
    namespace {
        void PickerActivation(float scale) {
            Host host;
            int picks = 0;
            bool busy = true;
            ImVec2 origin{};
            const Content body = [&] {
                ThemeScope theme(LightTheme(), scale);
                origin = ImGui::GetCursorScreenPos();
                Disabled(
                    [&] {
                        picks +=
                            PickerButton("choose", "", {.placeholder = "Choose a resource", .width = 128});
                    },
                    busy
                );
                Check(
                    !ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId),
                    "picker leaves popup ownership to the caller"
                );
            };
            host.Frame(body);
            const ImVec2 target{origin.x + 24 * scale, origin.y + 12 * scale};
            host.Click(target, body);
            Check(picks == 0, "disabled group blocks the picker");
            busy = false;
            host.Click(target, body);
            Check(picks == 1, "clicking the picker activates it once");
            host.Key(ImGuiKey_Tab, body);
            host.Frame(body);
            host.Key(ImGuiKey_Enter, body);
            Check(picks == 2, "keyboard activation reuses the picker target");
        }

        void SelectStatus(float scale) {
            Host host;
            const Color green = Color::FromRGB(0x16A34A);
            constexpr char serial[] = "emulator-5554";
            const Option choices[] = {
                {"a", "Device"}, {.id = "b", .label = "Device", .description = serial, .dotColor = green}};
            int selected = 1;
            ImVec2 origin{};
            const Content body = [&] {
                ThemeScope theme(LightTheme(), scale);
                origin = ImGui::GetCursorScreenPos();
                const float plain = SelectTriggerWidth(choices, 0);
                const float marked = SelectTriggerWidth(choices, 1);
                Check(marked > plain, "a status dot reserves space in the selected value");
                const float expected = selected == 1 ? marked : plain;
                (void)Select("device", choices, selected, "", 0, {.fitContent = true, .fitPopup = true});
                Check(
                    std::abs(ImGui::GetItemRectSize().x - expected * scale) <= 1,
                    "fitted trigger includes only the current dot"
                );
            };
            const auto markedLists = [&] {
                int count = 0;
                for (const auto* draw : ImGui::GetDrawData()->CmdLists) {
                    for (const auto& vertex : draw->VtxBuffer) {
                        if (vertex.col == ImGui::ColorConvertFloat4ToU32(green)) {
                            ++count;
                            break;
                        }
                    }
                }
                return count;
            };
            host.Frame(body);
            Check(markedLists() == 1, "the selected dot appears on the trigger");
            host.Click({origin.x + 10 * scale, origin.y + 12 * scale}, body);
            host.io.AddMousePosEvent(-1, -1);
            host.Frame(body);
            Check(markedLists() == 2, "the open list and trigger both draw the status color");
            const auto muted = ImGui::ColorConvertFloat4ToU32(LightTheme().mutedText);
            int descriptionVertices = 0;
            for (const auto& vertex : ImGui::GetDrawData()->CmdLists.back()->VtxBuffer)
                if (vertex.col == muted)
                    ++descriptionVertices;
            Check(
                descriptionVertices == 4 * (sizeof(serial) - 1),
                "the fitted popup draws every description glyph alongside the checkmark"
            );
            host.Key(ImGuiKey_UpArrow, body);
            host.Key(ImGuiKey_Enter, body);
            host.Frame(body);
            Check(selected == 0, "status decoration preserves keyboard selection");
            Check(markedLists() == 0, "choosing a plain option removes the previous status dot");
        }

        void SelectFieldSizing(float scale) {
            Host host;
            ImGui::GetStyle().FontSizeBase = 14;
            ImGui::GetStyle().FontScaleDpi = scale;
            constexpr Option choices[] = {{"short", "One"}, {"long", "A longer translated value"}};
            int value = -1, draws = 0;
            Rect trigger{};
            float width = 0, right = 0, left = 0;
            SelectFieldOptions options{.description = "Choose an option.", .placeholder = "Select"};
            options.control.style.padding = Padding{12, 4};
            options.control.trigger = [&](const RenderContext& ctx) {
                ++draws;
                trigger = ctx.bounds;
                const auto* text = value < 0 ? options.placeholder : choices[value].label;
                if (!options.control.style.width)
                    Check(
                        std::abs(trigger.Width() - ImGui::CalcTextSize(text).x - (24 + 16 + 2) * scale) <= 1,
                        "field measures the text with the font used at draw time"
                    );
            };
            const Content body = [&] {
                ThemeScope theme(LightTheme(), scale);
                left = ImGui::GetCursorScreenPos().x;
                right = left + ImGui::GetContentRegionAvail().x;
                width = SelectTriggerWidth(choices, value, options.placeholder, options.control) * scale;
                Check(!SelectField("example", "Label", choices, value, options), "measurement is passive");
            };
            auto measure = [&](int index) {
                value = index;
                draws = 0;
                host.Frame(body);
                Check(draws == 1, "sizing runs the trigger exactly once");
                if (!options.style.fontSize)
                    Check(std::abs(trigger.Width() - width) <= 1, "field matches the public measurement");
                Check(std::abs(trigger.max.x - right) <= 1, "field aligns to the right on this frame");
                return trigger.Width();
            };
            host.io.DisplaySize = {560 * scale, 260 * scale};
            const float placeholder = measure(-1);
            const float small = measure(0);
            const float large = measure(1);
            Check(small < placeholder && placeholder < large, "field measures only the visible value");
            Check(measure(0) == small, "field shrinks after a long value");
            options.style.fontSize = 21;
            Check(measure(0) > small, "field inherits a larger row font before measuring");
            options.style.fontSize.reset();
            options.control.style.width = 110;
            Check(measure(1) == 110 * scale, "explicit select width wins");
            host.io.DisplaySize.x = 220 * scale;
            host.Frame(body);
            Check(std::abs(trigger.min.x - left) <= 1, "narrow fields stack below the label");
        }
    } // namespace

    void SelectInteractions(float scale) {
        PickerActivation(scale);
        SelectStatus(scale);
        SelectFieldSizing(scale);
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
        open();
        type("za");
        host.Key(ImGuiKey_Enter, body);
        Check(selected == 0 && edits == 4, "the label remains searchable alongside a description");
    }
} // namespace ImGida::Tests
