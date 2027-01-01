#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/Badge.hpp>
#include <ImGida/DropdownMenu.hpp>
#include <ImGida/Icon.hpp>
#include <ImGida/Item.hpp>
#include <ImGida/Layout.hpp>

#include <cmath>

namespace ImGida::Tests {
    void ItemInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {500 * scale, 500 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        const auto& theme = scale == 1.5f ? DarkTheme() : LightTheme();
        const ImTextureRef image(static_cast<ImTextureID>(42));
        ImVec2 start{}, end{}, button{}, link{}, thumb{};
        int frames = 0, draws = 0, presses = 0, visits = 0;
        const Content body = [&] {
            ++frames;
            ThemeScope scope(theme, scale);
            ItemGroup("group", [&] {
                Item(
                    "first", "Track", "Artist", ItemVariant::Outline,
                    [&] {
                        ItemImage(image);
                        thumb = ImGui::GetItemRectMin();
                        Check(ImGui::GetItemRectSize().x == 40 * scale, "item image uses logical pixels");
                    },
                    [&] {
                        ++draws;
                        presses += Button("add", "Add", {.size = Size::Compact, .width = 54});
                        button = ImGui::GetItemRectMax();
                    },
                    {.titleSuffix = "Album"}
                );
                start = ImGui::GetItemRectMin();
                end = ImGui::GetItemRectMax();
                visits +=
                    ItemButton("docs", "Documentation", "Open the guide.", ItemVariant::Default, {}, [] {
                        DrawIcon(TestIcon);
                    });
                link = ImGui::GetItemRectMin();
            });
            Item(
                "card", "Header", "Two\nlines", ItemVariant::Outline, {}, {}, {.width = 176, .header = image}
            );
            const auto card = ImGui::GetItemRectSize();
            Check(
                card.x == 176 * scale && card.y == std::ceil(247 * scale),
                "item header reserves a square above both lines"
            );
            Item("small", "Small", "Details", ItemVariant::Outline, {}, {}, {.size = ItemSize::ExtraSmall});
            Check(
                ImGui::GetItemRectSize().y == 54 * scale, "extra small item uses shorter lines and padding"
            );
        };
        for (int i = 0; i < 4; ++i)
            host.Frame(body);
        Check(end.y - start.y == 66 * scale, "item height includes description and padding");
        Check(
            std::abs(thumb.x - start.x - 13 * scale) < 1 && std::abs(end.x - button.x - 13 * scale) < 1,
            "item media and action have equal outer insets"
        );
        Check(std::abs(button.y - 14 * scale - (start.y + end.y) / 2) < 1, "item action is centered");
        Check(link.y - end.y == 16 * scale, "item group uses the requested gap");
        host.Click({start.x + 90 * scale, start.y + 25 * scale}, body);
        Check(!presses && !visits, "a passive item does not forward clicks to its action");
        host.Click({button.x - 12 * scale, button.y - 12 * scale}, body);
        Check(presses == 1 && visits == 0, "trailing action handles its own click");
        host.Key(ImGuiKey_Tab, body); // Show keyboard focus on the clicked action.
        host.Key(ImGuiKey_Tab, body);
        host.Key(ImGuiKey_Space, body);
        Check(presses == 1 && visits == 1, "item action and keyboard row activation are independent");
        host.Click({end.x - 5 * scale, link.y + 20 * scale}, body);
        Check(visits == 2 && draws == frames, "entire row activates and each callback runs once per frame");

        bool selected = true;
        std::string_view status = "Ready";
        int submissions = 0, activations = 0;
        ImVec2 rowMin{}, rowMax{}, badgeMin{}, badgeMax{};
        const Content list = [&] {
            ThemeScope scope(theme, scale);
            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const int first = vertices.Size;
            const auto tint = Color::Hex("#AABBCC");
            activations += ItemButton(
                "entry", "Device", "Description", ItemVariant::Outline, [] { DrawIcon(TestIcon); },
                [&] {
                    ++submissions;
                    Badge(status);
                    badgeMin = ImGui::GetItemRectMin();
                    badgeMax = ImGui::GetItemRectMax();
                },
                {.style = {.selected = {.background = tint}},
                 .selected = selected,
                 .trailingWidth = BadgeWidth(status),
                 .minTextWidth = 120}
            );
            rowMin = ImGui::GetItemRectMin();
            rowMax = ImGui::GetItemRectMax();
            bool painted = false;
            for (int i = first; i < vertices.Size; ++i)
                painted |= vertices[i].col == ImGui::GetColorU32(tint);
            Check(painted == selected, "item resolves selected state independently of activation");
        };
        host.Frame(list);
        status = "Running...";
        host.Frame(list);
        Check(
            submissions == 2 && std::abs(rowMax.x - badgeMax.x - 13 * scale) <= 1,
            "badge width changes on this frame without repeating its renderer"
        );
        const float wide = rowMax.y - rowMin.y;
        host.io.DisplaySize.x = 212 * scale;
        host.Frame(list);
        Check(
            rowMax.y - rowMin.y > wide && badgeMin.y > rowMin.y + 48 * scale && badgeMax.y <= rowMax.y,
            "narrow item moves trailing content below the text inside the hit target"
        );
        host.Click({badgeMin.x + scale, badgeMin.y + scale}, list);
        Check(activations == 1, "the stacked status is part of the selectable row");
        selected = false;
        host.Frame(list);

        int picks = 0, runs = 0, commands = 0;
        ImVec2 run{}, more{}, command{};
        bool opened = false;
        const Content actions = [&] {
            Row({.gap = 4}, [&] {
                const ButtonOptions button{
                    .size = Size::Compact, .variant = ButtonVariant::Ghost, .icon = TestIcon};
                runs += Button("run", "", button);
                run = ImGui::GetItemRectMin();
                DropdownMenu(
                    "more", "",
                    [&] {
                        opened = true;
                        commands += MenuItem("Details");
                        command = ImGui::GetItemRectMin();
                    },
                    {.width = 160, .align = PopoverAlign::End}, button
                );
                more = ImGui::GetItemRectMin();
            });
        };
        const auto hoverFill = Color::Hex("#AB34EF");
        bool hovered = false;
        const Content devices = [&] {
            ThemeScope scope(theme, scale);
            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const int first = vertices.Size;
            opened = false;
            picks += ItemButton(
                "device", "Device", "A long description that must stay on a single line at narrow widths",
                ItemVariant::List, [] { DrawIcon(TestIcon, 21); },
                [&] {
                    StatusBadge("Ready", CurrentTheme().mutedText);
                    badgeMin = ImGui::GetItemRectMin();
                },
                {.style = {.hovered = {.background = hoverFill}},
                 .selected = true,
                 .trailingWidth = StatusBadgeWidth("Ready"),
                 .minTextWidth = 120,
                 .actions = actions,
                 .actionSize = {60, 28},
                 .divider = true}
            );
            rowMin = ImGui::GetItemRectMin();
            rowMax = ImGui::GetItemRectMax();
            hovered = false;
            for (int i = first; i < vertices.Size; ++i)
                hovered |= vertices[i].col == ImGui::GetColorU32(hoverFill);
        };
        host.io.DisplaySize.x = 460 * scale;
        host.Frame(devices);
        const float tall = rowMax.y - rowMin.y;
        Check(
            badgeMin.x < run.x && run.x < more.x && std::abs(rowMax.x - more.x - 41 * scale) <= 1,
            "list actions and status fit on the first frame"
        );
        host.io.AddMousePosEvent(run.x + 8 * scale, run.y + 8 * scale);
        host.Frame(devices);
        Check(hovered, "the selected list row stays highlighted over an independent action");
        host.Click({run.x + 8 * scale, run.y + 8 * scale}, devices);
        Check(runs == 1 && !picks && !opened, "a trailing action never selects its parent");
        host.Click({more.x + 8 * scale, more.y + 8 * scale}, devices);
        host.Frame(devices);
        host.Frame(devices);
        Check(opened && !picks && runs == 1, "the independent menu opens from the last action");
        Check(!hovered, "the open menu blocks hover on the parent row");
        host.Click({command.x + 12 * scale, command.y + 12 * scale}, devices);
        host.Frame(devices);
        Check(commands == 1 && !opened && !picks, "menu activation closes only the menu");
        host.io.DisplaySize.x = 255 * scale;
        host.Frame(devices);
        Check(
            std::abs(rowMax.y - rowMin.y - tall - 20 * scale) <= 1 && badgeMin.y > run.y &&
                std::abs(run.y + 14 * scale - (rowMin.y + rowMax.y) / 2) <= 1,
            "the status moves below the description while actions remain centered on a narrow row"
        );
        host.Click({badgeMin.x + scale, badgeMin.y + scale}, devices);
        Check(picks == 1 && runs == 1 && !opened, "the stacked status still selects the row");
        host.Key(ImGuiKey_Tab, devices); // Reveal keyboard focus after the pointer click.
        host.Key(ImGuiKey_Tab, devices);
        host.Key(ImGuiKey_Space, devices);
        Check(picks == 1 && runs == 2, "keyboard navigation reaches the independent actions");

        {
            ItemList rows;
            Check(rows.Empty(), "a filtered list starts empty");
            Check(!rows.Next().divider && !rows.Empty(), "the first visible row has no divider");
            Check(rows.Next().divider, "adjacent unselected rows have one divider");
            const auto chosen = rows.Next({.selected = true, .trailingWidth = 64});
            Check(
                chosen.selected && chosen.divider && chosen.trailingWidth == 64,
                "selection keeps the preceding divider and other row options"
            );
            Check(rows.Next().divider, "the row after a selection keeps its divider");
        }

        const auto outline = Color::Hex("#BC1234");
        const auto selection = Color::Hex("#1357BD");
        const auto dividerInk = theme.border.Alpha(.7f);
        Style pickerStyle{.borderWidth = 0,
                          .hovered = {.background = hoverFill, .border = outline},
                          .selected = {.background = selection, .border = outline}};
        bool filled = false, bordered = false, ring = false, divider = false;
        const Content picker = [&] {
            ThemeScope scope(theme, scale);
            ItemList rows(pickerStyle, dividerInk);
            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const int first = vertices.Size;
            (void)ItemButton(
                "picker", "Option", {}, ItemVariant::List, {}, {}, rows.Next({.selected = true})
            );
            rowMin = ImGui::GetItemRectMin();
            Item("second", "Second", {}, ItemVariant::Default, {}, {}, rows.Next());
            const auto painted = [&](Color color) {
                return std::any_of(vertices.begin() + first, vertices.end(), [&](const ImDrawVert& vertex) {
                    return vertex.col == ImGui::GetColorU32(color);
                });
            };
            filled = painted(selection);
            hovered = painted(hoverFill);
            bordered = painted(outline);
            ring = painted(theme.focus);
            divider = painted(dividerInk);
        };
        host.io.AddMousePosEvent(0, 0);
        host.Frame(picker);
        Check(filled && divider && !bordered, "a borderless list retains its selection fill and dividers");
        host.Click({rowMin.x + 12 * scale, rowMin.y + 12 * scale}, picker);
        Check(hovered && !bordered, "hover paints only the borderless row fill");
        host.io.AddMousePosEvent(0, 0);
        host.Frame(picker);
        Check(filled && !hovered, "pointer focus does not leave the hover fill behind");
        host.Key(ImGuiKey_Tab, picker);
        host.Frame(picker);
        Check(hovered && !ring && !bordered, "borderless keyboard focus uses the hover fill");
        pickerStyle.borderWidth.reset();
        host.Frame(picker);
        Check(filled && ring && bordered, "standard rows retain selection and keyboard outlines");

        int wrappedClicks = 0;
        const Content wrapping = [&] {
            ThemeScope scope(theme, scale);
            const auto media = [] {
                DrawIcon(TestIcon, 16);
            };
            const auto trailing = [&] {
                ImGui::Dummy({40 * scale, 16 * scale});
                badgeMin = ImGui::GetItemRectMin();
            };
            ItemOptions options{.size = ItemSize::ExtraSmall, .width = 166, .trailingWidth = 40};
            const auto row = [&](const char* id) {
                Item(id, "Package setup", "Details", ItemVariant::Default, media, trailing, options);
                return ImGui::GetItemRectSize().y;
            };
            Check(row("shortened") == 54 * scale, "long item titles stay on one line by default");
            options.wrapTitle = true;
            Check(row("wrapped") == 72 * scale, "a wrapped title adds one line above the description");
            Check(
                std::abs(badgeMin.y - ImGui::GetItemRectMin().y - 28 * scale) <= 1,
                "the trailing slot is centered against the full wrapped row"
            );
            wrappedClicks += ItemButton(
                "wrapped-button", "Package setup", "Details", ItemVariant::Default, media, trailing, options
            );
            rowMin = ImGui::GetItemRectMin();
            Check(ImGui::GetItemRectSize().y == 72 * scale, "a button wraps like a passive item");
            options.minTextWidth = 90;
            Check(row("stacked") == 78 * scale, "stacking the trailing slot frees room for the title");
        };
        host.Frame(wrapping);
        host.Click({rowMin.x + 50 * scale, rowMin.y + 64 * scale}, wrapping);
        Check(wrappedClicks == 1, "the hit area includes the extra title line");
    }

    void ItemMenu() {
        Host host;
        bool open = false;
        int disabled = 0, chosen = 0;
        const Content body = [&] {
            open = false;
            DropdownMenu("projects", "Projects", [&] {
                open = true;
                const ItemOptions options{.size = ItemSize::Menu};
                (void)ItemButton("home", "Home", {}, ItemVariant::Default, {}, {}, options);
                ImGui::BeginDisabled();
                disabled += ItemButton("old", "Project One", {}, ItemVariant::Default, {}, {}, options);
                ImGui::EndDisabled();
                chosen += ItemButton("new", "Project Two", {}, ItemVariant::Default, {}, {}, options);
            });
        };
        host.Frame(body);
        host.Click({24, 20}, body);
        host.Frame(body);
        host.Frame(body);
        Check(open, "dropdown opens with item rows");
        host.io.AddInputCharactersUTF8("pro");
        for (int i = 0; i < 4; ++i)
            host.Frame(body);
        host.Key(ImGuiKey_Enter, body);
        host.Frame(body);
        Check(
            !open && chosen == 1 && disabled == 0,
            "menu item typeahead skips disabled rows and Enter closes the popup"
        );
    }
} // namespace ImGida::Tests
