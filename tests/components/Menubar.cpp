#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Menu.hpp>
#include <ImGida/Menubar.hpp>

#include <algorithm>
#include <cmath>

namespace ImGida::Tests {
    namespace {
        void MainMenubarInteractions(float scale) {
            Host host;
            ImGui::GetStyle().FontScaleDpi = scale;
            host.io.DisplaySize = {700 * scale, 360 * scale};
            static ImVec2 targetPos{}, togglePos{}, overflowPos{};
            const Icon overflowIcon = [](ImDrawList&, ImVec2 center, float, ImU32) {
                overflowPos = center;
            };
            const Icon targetIcon = [](ImDrawList&, ImVec2 center, float, ImU32) {
                targetPos = center;
            };
            const Icon toggleIcon = [](ImDrawList&, ImVec2 center, float, ImU32) {
                togglePos = center;
            };
            bool targetOpen = false, toggled = true, file = false, edit = false;
            int toggles = 0;
            Size actionSize = Size::Standard;
            float popupWidth = 0, preferred = 0;
            bool statusVisible = false;
            const auto targetMenu = [&] {
                targetOpen = true;
                popupWidth = ImGui::GetWindowWidth();
                const Color green = Color::FromRGB(0x14AD64);
                const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
                const int first = vertices.Size;
                int selected = 0;
                (void)MenuRadioItem("Phone", selected, 0, true, {.description = "ABCD", .dotColor = green});
                preferred = ImGui::CalcTextSize("Phone").x + ImGui::CalcTextSize("ABCD").x +
                            (8 + 12 + 8 + 12 + 22) * scale;
                statusVisible = false;
                for (int i = first; i < vertices.Size; ++i)
                    if (vertices[i].col == ImGui::ColorConvertFloat4ToU32(green))
                        statusVisible = true;
            };
            const MenuSection mainSections[] = {{"File",
                                                 [&] {
                                                     file = true;
                                                     (void)MenuItem("Open");
                                                 }},
                                                {"View", [&] {
                                                     edit = true;
                                                     (void)MenuItem("Zoom");
                                                 }}};
            const Content mainBar = [&] {
                ThemeScope scope(LightTheme(), scale);
                targetPos = togglePos = overflowPos = {};
                targetOpen = file = edit = false;
                const MenubarAction tools[] = {
                    {.id = "target",
                     .label = "A device whose long name should truncate instead of hiding its neighbors",
                     .icon = targetIcon,
                     .variant = ButtonVariant::Ghost,
                     .menu = {.items = targetMenu, .prefix = "Target", .width = 0}},
                    {.id = "panel",
                     .label = "Toggle panel",
                     .onActivate =
                         [&] {
                             toggled = !toggled;
                             ++toggles;
                         },
                     .icon = toggleIcon,
                     .variant = ButtonVariant::Ghost,
                     .iconOnly = true,
                     .selected = toggled,
                     .separatorBefore = true}};
                MainMenubar(
                    "main", mainSections,
                    {.actions = tools, .overflowIcon = overflowIcon, .actionSize = actionSize},
                    {.label = "App", .image = static_cast<ImTextureID>(42)}
                );
                const auto* viewport = ImGui::GetMainViewport();
                Check(
                    viewport->WorkPos.y == (actionSize == Size::Standard ? 44 : 40) * scale &&
                        viewport->WorkPos.y + viewport->WorkSize.y == host.io.DisplaySize.y,
                    "main menu reserves a single strip immediately, including on the first frame"
                );
            };
            const auto frame = [&] {
                ImGui::NewFrame();
                mainBar();
                const auto* viewport = ImGui::GetMainViewport();
                ImGui::SetNextWindowPos(viewport->WorkPos);
                ImGui::SetNextWindowSize(viewport->WorkSize);
                ImGui::Begin("workspace", nullptr, ImGuiWindowFlags_NoDecoration);
                ImGui::End();
                ImGui::Render();
            };
            const auto click = [&](ImVec2 point) {
                host.io.AddMousePosEvent(point.x, point.y);
                frame();
                host.io.AddMouseButtonEvent(ImGuiMouseButton_Left, true);
                frame();
                host.io.AddMouseButtonEvent(ImGuiMouseButton_Left, false);
                frame();
            };
            const auto settleMain = [&] {
                for (int i = 0; i < 5; ++i)
                    frame();
            };
            const auto drawsBrand = [] {
                for (const auto* list : ImGui::GetDrawData()->CmdLists)
                    for (const auto& command : list->CmdBuffer)
                        if (command.TexRef.GetTexID() == static_cast<ImTextureID>(42))
                            return true;
                return false;
            };
            settleMain();
            Check(drawsBrand(), "main menu submits the host's logo texture");
            Check(
                targetPos.x > 400 * scale && targetPos.x < 500 * scale &&
                    std::abs(togglePos.x - (host.io.DisplaySize.x - 27 * scale)) <= 1 &&
                    std::abs(togglePos.y - 22 * scale) <= 1 && !toggles,
                "long dropdown fits next to a right-aligned icon toggle with no startup activation"
            );
            click({100 * scale, 22 * scale});
            settleMain();
            Check(file && !edit, "branded main menu opens after the logo and title");
            host.io.AddMousePosEvent(145 * scale, 22 * scale);
            settleMain();
            Check(!file && edit, "main menu switches sections on hover");
            host.io.AddKeyEvent(ImGuiKey_Escape, true);
            frame();
            host.io.AddKeyEvent(ImGuiKey_Escape, false);
            frame();
            click(targetPos);
            settleMain();
            Check(targetOpen, "dropdown opens from the main menubar");
            Check(
                statusVisible && std::abs(popupWidth - preferred) <= 2,
                "a fitted dropdown reserves the description, dot and check without excess space"
            );
            click({400 * scale, 220 * scale});
            settleMain();
            Check(!targetOpen, "outside click dismisses the trailing dropdown");
            click(togglePos);
            Check(!toggled && toggles == 1, "main bar toggle invokes the host callback exactly once");
            host.io.DisplaySize.x = 108 * scale;
            settleMain();
            Check(
                !drawsBrand() && overflowPos.x > 0 && !targetPos.x && !togglePos.x,
                "main bar hides the brand and folds into one dropdown"
            );
            click(overflowPos);
            settleMain();
            Check(
                togglePos.y > targetPos.y && targetPos.y > overflowPos.y,
                "overflow preserves the dropdown and checkable action"
            );
            click(togglePos);
            settleMain();
            Check(toggled && toggles == 2 && !togglePos.x, "overflow toggles once and closes");
            host.io.DisplaySize.x = 700 * scale;
            actionSize = Size::Compact;
            settleMain();
            Check(
                std::abs(togglePos.x - (host.io.DisplaySize.x - 26 * scale)) <= 1 &&
                    std::abs(togglePos.y - 20 * scale) <= 1 && std::abs(targetPos.y - togglePos.y) <= 1,
                "compact actions are 28 logical pixels wide, centered with the dropdown"
            );
            click(togglePos);
            Check(!toggled && toggles == 3, "compact toggle remains interactive");
        }
    } // namespace

    void MenubarInteractions(float scale) {
        MainMenubarInteractions(scale);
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
        host.Key(ImGuiKey_Escape, body);
        settle();

        bool choicesOpen = false, disabled = false;
        int activations = 0, changes = 0;
        Rect status;
        const MenuSection choices[] = {
            {"Select", [&] {
                 choicesOpen = true;
                 changes += MenuRadioItem(
                     "Active device", selected, 1, !disabled,
                     {.trailing =
                          [&](const RenderContext& slot) {
                              status = slot.bounds;
                              Check(slot.selected == (selected == 1), "radio status sees current selection");
                              Check(slot.disabled == disabled, "radio status sees disabled state");
                          },
                      .trailingWidth = 12,
                      .closeOnActivate = true,
                      .onActivate = [&] { ++activations; }}
                 );
             }}};
        const Content radios = [&] {
            ThemeScope scope(LightTheme(), scale);
            choicesOpen = false;
            Menubar("chooser", choices);
        };
        auto openChoices = [&] {
            host.Frame(radios);
            host.Click(trigger, radios);
            for (int i = 0; i < 5; ++i)
                host.Frame(radios);
            Check(choicesOpen && status.Width() == 12 * scale, "radio has a scaled status slot");
        };
        openChoices();
        host.Click(status.Center(), radios);
        host.Frame(radios);
        Check(
            !choicesOpen && activations == 1 && changes == 0, "reselect activates and closes without changing"
        );
        selected = 0;
        disabled = true;
        openChoices();
        host.Click(status.Center(), radios);
        Check(choicesOpen && activations == 1 && changes == 0, "disabled radio ignores activation");
        disabled = false;
        host.Key(ImGuiKey_Home, radios);
        host.Key(ImGuiKey_Enter, radios);
        host.Frame(radios);
        Check(
            !choicesOpen && activations == 2 && changes == 1 && selected == 1,
            "keyboard activation changes and closes"
        );

        static ImVec2 actionPos{}, overflowPos{};
        static ImU32 actionColor = 0;
        const Icon actionIcon = [](ImDrawList&, ImVec2 center, float, ImU32 color) {
            actionPos = center;
            actionColor = color;
        };
        const Icon overflowIcon = [](ImDrawList&, ImVec2 center, float, ImU32) {
            overflowPos = center;
        };
        int clicks = 0;
        const MenubarAction actions[] = {
            {"close", "Close document", [&] { ++clicks; }, actionIcon, ButtonVariant::Destructive},
            {"hidden", "Hidden", [&] { Check(false, "hidden actions stay hidden"); }, actionIcon,
             ButtonVariant::Primary, false}};
        const MenubarOptions options{.actions = actions, .overflowIcon = overflowIcon};
        float sectionsWidth = 0, full = 0;
        const Content responsive = [&] {
            actionPos = overflowPos = {};
            ThemeScope scope(LightTheme(), scale);
            sectionsWidth = MenubarWidth(sections);
            full = MenubarWidth(sections, options);
            const float button =
                ButtonWidth("Close document", {.variant = ButtonVariant::Destructive, .icon = actionIcon});
            Check(std::abs(full - sectionsWidth - button - 8) < .1f, "menubar measures visible actions only");
            Check(MenubarHeight() == 32, "menubar reports logical height");
            Menubar("responsive", sections, options);
        };
        auto resize = [&](float width) {
            host.io.DisplaySize.x = std::ceil(width * scale) + 2 * ImGui::GetStyle().WindowPadding.x;
            for (int i = 0; i < 6; ++i)
                host.Frame(responsive);
        };
        resize(460);
        Check(actionPos.x > 0 && overflowPos.x == 0, "wide bar shows a trailing button");
        host.Click(actionPos, responsive);
        Check(clicks == 1, "full action activates");
        resize(sectionsWidth + 44);
        Check(
            overflowPos.x == 0 && std::abs(actionPos.x - (host.io.DisplaySize.x - bar.x - 16 * scale)) <= 1,
            "compact action right aligns"
        );
        host.Click(actionPos, responsive);
        Check(clicks == 2, "compact action activates");
        resize(78);
        Check(overflowPos.x > 0 && actionPos.x > overflowPos.x, "compact sections leave room for actions");
        resize(60);
        Check(overflowPos.x > 0 && actionPos.x == 0, "narrow bar folds actions");
        host.Click(overflowPos, responsive);
        for (int i = 0; i < 6; ++i)
            host.Frame(responsive);
        Check(actionPos.y > overflowPos.y, "folded action appears inside overflow");
        Check(
            actionColor == ImGui::GetColorU32(LightTheme().destructive),
            "folded action retains its destructive color"
        );
        host.Click(actionPos, responsive);
        host.Frame(responsive);
        Check(clicks == 3 && actionPos.x == 0, "overflow invokes the same action and closes");
        resize(full);
        Check(actionPos.x > 0 && overflowPos.x == 0, "resizing restores the full bar");

        auto tall = LightTheme();
        tall.components[Component::Button].height = 48;
        host.io.DisplaySize = {600 * scale, 300 * scale};
        const Content wide = [&] {
            ThemeScope scope(tall, scale);
            Check(MenubarHeight() == 48, "menubar reserves the themed button height");
            const auto start = ImGui::GetCursorScreenPos();
            Menubar("tall", sections, options);
            Check(std::abs(actionPos.y - start.y - 24 * scale) <= 1, "button fits the measured bar");
        };
        host.Frame(wide);
        host.Frame(wide);

        tall.components[Component::DropdownMenu].fontSize = 50;
        tall.components[Component::Menu].fontSize = 14;
        bool scrolled = false, painted = false, opened = false;
        ImVec2 panel{}, panelSize{};
        float scroll = 0;
        const MenuSection devices[] = {
            {"Devices",
             [&] {
                 opened = true;
                 panel = ImGui::GetWindowPos();
                 panelSize = ImGui::GetWindowSize();
                 scroll = ImGui::GetScrollY();
                 (void)MenuRadioItem(
                     "A device with a much longer name", selected, 0, true,
                     {.icon = actionIcon, .trailing = [&](const RenderContext&) { painted = true; }}
                 );
                 for (int i = 1; i <= 24; ++i) {
                     ImGui::PushID(i);
                     (void)MenuRadioItem("Phone", selected, i);
                     ImGui::PopID();
                 }
                 if (scrolled)
                     ImGui::SetScrollY(ImGui::GetScrollMaxY());
             }},
            {"Tools", {}}};
        const Content narrow = [&] {
            ThemeScope scope(tall, scale);
            painted = opened = false;
            actionPos = overflowPos = {};
            const float height = MenubarHeight() * scale;
            Check(height >= 60 * scale, "menubar reserves overflow trigger height");
            ImGui::BeginChild("narrow", {72 * scale, height});
            Menubar("devices", devices, {.overflowIcon = overflowIcon});
            Check(std::abs(ImGui::GetItemRectSize().y - height) <= 1, "overflow fits the measured bar");
            ImGui::EndChild();
        };
        auto settleDevices = [&] {
            for (int i = 0; i < 10; ++i)
                host.Frame(narrow);
        };
        settleDevices();
        Check(overflowPos.x > 0, "a narrow host collapses its menus");
        host.Click(overflowPos, narrow);
        settleDevices();
        host.io.AddMousePosEvent(overflowPos.x, overflowPos.y + 52 * scale);
        settleDevices();
        Check(opened && painted && actionPos.x > 0, "visible device renders both icon and status");
        const auto initial = panel;
        const float initialWidth = panelSize.x;
        Check(initialWidth > 200 * scale && initialWidth < 400 * scale, "panel fits the long device name");
        scrolled = true;
        settleDevices();
        Check(opened && scroll > 0 && !painted && actionPos.x == 0, "clipped rows skip both renderers");
        Check(
            panel.x == initial.x && panel.y == initial.y && panelSize.x == initialWidth,
            "scrolling the widest device offscreen keeps the submenu in place"
        );
    }
} // namespace ImGida::Tests
