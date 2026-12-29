#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/DropdownMenu.hpp>
#include <ImGida/Icon.hpp>
#include <ImGida/Item.hpp>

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
