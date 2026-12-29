#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Menu.hpp>
#include <ImGida/Menubar.hpp>

#include <algorithm>
#include <cmath>

namespace ImGida::Tests {
    void MenubarInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {600 * scale, 500 * scale};
        ImGui::GetStyle().FontScaleDpi = scale;
        bool file = false, edit = false, share = false, notes = false;
        ImVec2 bar{}, root{}, rootSize{}, child{}, childSize{}, notePos{};
        float rootDepth = 0, childDepth = 0, editWidth = 0;
        bool checked = false, showDisabled = false, disabledPressed = false;
        float wrappedHeight = 0, fileLabelWidth = 0;
        int selected = 0;
        ImVec2 checkPos{}, radioPos{}, disabledPos{};
        // Measure the last visible shadow stop before drawing the menu's contents.
        const auto shadowDepth = [] {
            const float edge = ImGui::GetWindowPos().y + ImGui::GetWindowSize().y;
            float bottom = edge;
            for (const auto& vertex : ImGui::GetWindowDrawList()->VtxBuffer)
                if (vertex.col & IM_COL32_A_MASK)
                    bottom = std::max(bottom, vertex.pos.y);
            return bottom - edge;
        };
        const MenuSection sections[] = {{"File##documents",
                                         [&] {
                                             file = true;
                                             root = ImGui::GetWindowPos();
                                             rootSize = ImGui::GetWindowSize();
                                             rootDepth = shadowDepth();
                                             Submenu("Share", [&] {
                                                 share = true;
                                                 child = ImGui::GetWindowPos();
                                                 childSize = ImGui::GetWindowSize();
                                                 childDepth = shadowDepth();
                                                 (void)MenuItem("Email link");
                                                 (void)MenuItem("Messages");
                                                 if (MenuItem("Notes"))
                                                     notes = true;
                                                 notePos = ImGui::GetItemRectMin();
                                             });
                                             MenuSeparator();
                                             (void)MenuItem("Print...", "⌘P");
                                             if (showDisabled) {
                                                 disabledPressed |=
                                                     MenuItem("New Incognito Window", nullptr, false);
                                                 disabledPos = ImGui::GetItemRectMin();
                                                 wrappedHeight = ImGui::GetItemRectSize().y;
                                             }
                                         }},
                                        {"Edit",
                                         [&] {
                                             edit = true;
                                             editWidth = ImGui::GetWindowSize().x;
                                             (void)MenuItem("Undo", "⌘Z");
                                             (void)MenuItem("Strikethrough", nullptr, true, &checked);
                                             checkPos = ImGui::GetItemRectMin();
                                             (void)MenuRadioItem("Default", selected, 0);
                                             (void)MenuRadioItem("Compact", selected, 1);
                                             radioPos = ImGui::GetItemRectMin();
                                         },
                                         256}};
        const Content body = [&] {
            file = edit = share = false;
            ThemeScope theme(LightTheme(), scale);
            bar = ImGui::GetCursorScreenPos();
            fileLabelWidth = ImGui::CalcTextSize("File").x;
            Menubar("documents", sections);
            Check(ImGui::GetItemRectSize().y == 32 * scale, "menubar height follows the theme scale");
        };
        auto settle = [&] {
            for (int i = 0; i < 8; ++i)
                host.Frame(body);
        };
        settle();
        const ImVec2 trigger{bar.x + 14 * scale, bar.y + 16 * scale};
        host.Click(trigger, body);
        settle();
        Check(file && !edit, "File trigger opens its panel");
        Check(root.x == bar.x && root.y == bar.y + 36 * scale, "menubar panel aligns with bar and gap");
        Check(
            rootSize.x == 144 * scale && rootSize.y == std::floor(73 * scale),
            "File panel and separator dimensions"
        );
        host.io.AddMousePosEvent(root.x + 20 * scale, root.y + 18 * scale);
        settle();
        Check(share, "hovering Share opens child panel");
        Check(
            child.x == root.x + 140 * scale && child.y == root.y + std::floor(scale),
            "submenu aligns with parent row"
        );
        Check(childSize.x == 128 * scale && childSize.y == 92 * scale, "Share panel dimensions");
        Check(
            std::abs(rootDepth - 7 * scale) < .1f && std::abs(childDepth - 18 * scale) < .1f,
            "menubar uses a compact panel shadow and a wider submenu shadow"
        );
        host.Click({notePos.x + 12 * scale, notePos.y + 14 * scale}, body);
        settle();
        Check(notes && !file && !share, "nested action closes both panels");
        host.Click(trigger, body);
        settle();
        host.io.AddMousePosEvent(bar.x + fileLabelWidth + 30 * scale, trigger.y);
        settle();
        Check(edit && !file, "moving across an open bar switches sections");
        Check(editWidth == 256 * scale, "menubar respects a section-specific width");
        host.Click({checkPos.x + 16 * scale, checkPos.y + 14 * scale}, body);
        settle();
        Check(edit && checked, "menubar checkbox toggles without dismissing the menu");
        host.Click({radioPos.x + 16 * scale, radioPos.y + 14 * scale}, body);
        settle();
        Check(edit && checked && selected == 1, "menubar radio selection keeps the checkbox and panel open");
        host.Key(ImGuiKey_Escape, body);
        settle();
        Check(!edit && !file, "Escape closes the active menubar section");
        showDisabled = true;
        host.Click(trigger, body);
        settle();
        Check(
            rootSize.x == 144 * scale && wrappedHeight >= 48 * scale,
            "long disabled labels wrap within the default menubar panel"
        );
        host.Click({disabledPos.x + 20 * scale, disabledPos.y + 32 * scale}, body);
        settle();
        Check(file && !disabledPressed, "clicking the second line of a disabled item leaves the menu open");
        host.Key(ImGuiKey_Home, body);
        settle();
        host.Key(ImGuiKey_RightArrow, body);
        settle();
        Check(share, "Right opens a focused submenu");
        host.Key(ImGuiKey_LeftArrow, body);
        settle();
        Check(file && !share, "Left returns to the menubar panel");
    }
} // namespace ImGida::Tests
