#include "Catalog.hpp"
#include "GalleryStyle.hpp"
#include "SidebarItem.hpp"

#include <algorithm>
#include <cctype>
#include <Lucide/ImGui/Activity.hpp>
#include <Lucide/ImGui/AlignLeft.hpp>
#include <Lucide/ImGui/AppWindow.hpp>
#include <Lucide/ImGui/BadgeCheck.hpp>
#include <Lucide/ImGui/Bell.hpp>
#include <Lucide/ImGui/ChevronsUpDown.hpp>
#include <Lucide/ImGui/CircleDot.hpp>
#include <Lucide/ImGui/CircleUser.hpp>
#include <Lucide/ImGui/Columns2.hpp>
#include <Lucide/ImGui/Command.hpp>
#include <Lucide/ImGui/GripVertical.hpp>
#include <Lucide/ImGui/Group.hpp>
#include <Lucide/ImGui/Inbox.hpp>
#include <Lucide/ImGui/KeyRound.hpp>
#include <Lucide/ImGui/Keyboard.hpp>
#include <Lucide/ImGui/LayoutGrid.hpp>
#include <Lucide/ImGui/LayoutList.hpp>
#include <Lucide/ImGui/ListChecks.hpp>
#include <Lucide/ImGui/ListFilter.hpp>
#include <Lucide/ImGui/ListTree.hpp>
#include <Lucide/ImGui/Loader.hpp>
#include <Lucide/ImGui/Menu.hpp>
#include <Lucide/ImGui/MessageCircle.hpp>
#include <Lucide/ImGui/MessageSquare.hpp>
#include <Lucide/ImGui/MessageSquareWarning.hpp>
#include <Lucide/ImGui/Minus.hpp>
#include <Lucide/ImGui/Moon.hpp>
#include <Lucide/ImGui/MousePointerClick.hpp>
#include <Lucide/ImGui/Palette.hpp>
#include <Lucide/ImGui/PanelLeft.hpp>
#include <Lucide/ImGui/PanelTop.hpp>
#include <Lucide/ImGui/PanelsTopLeft.hpp>
#include <Lucide/ImGui/Paperclip.hpp>
#include <Lucide/ImGui/Search.hpp>
#include <Lucide/ImGui/SlidersHorizontal.hpp>
#include <Lucide/ImGui/SquareCheck.hpp>
#include <Lucide/ImGui/SquareMenu.hpp>
#include <Lucide/ImGui/SquareMousePointer.hpp>
#include <Lucide/ImGui/Sun.hpp>
#include <Lucide/ImGui/Table.hpp>
#include <Lucide/ImGui/Table2.hpp>
#include <Lucide/ImGui/Text.hpp>
#include <Lucide/ImGui/TextCursorInput.hpp>
#include <Lucide/ImGui/TextQuote.hpp>
#include <Lucide/ImGui/TextSearch.hpp>
#include <Lucide/ImGui/ToggleLeft.hpp>
#include <Lucide/ImGui/TriangleAlert.hpp>
#include <Lucide/ImGui/Type.hpp>
#include <Lucide/ImGui/Waypoints.hpp>
#include <Lucide/ImGui/X.hpp>

namespace Gallery {
    namespace {
        using namespace ImGida;
        // Display order also drives the compact picker and sidebar.
        constexpr Option entries[] = {
            {"playground", "Theme Playground", false, "Customization", "", Lucide::ImGui::Palette},
            {"customization", "Styling & behavior", false, "Customization", "",
             Lucide::ImGui::SlidersHorizontal},
            {"layout", "Layout", false, "Foundations", "", Lucide::ImGui::LayoutGrid},
            {"typography", "Typography", false, "Foundations", "", Lucide::ImGui::Text},
            {"window", "Window", false, "Foundations", "", Lucide::ImGui::AppWindow},
            {"splitter", "Splitter", false, "Foundations", "", Lucide::ImGui::GripVertical},
            {"button", "Button", false, "Basic", "", Lucide::ImGui::MousePointerClick},
            {"badge", "Badge", false, "Basic", "", Lucide::ImGui::BadgeCheck},
            {"checkbox", "Checkbox", false, "Basic", "", Lucide::ImGui::SquareCheck},
            {"switch", "Switch", false, "Basic", "", Lucide::ImGui::ToggleLeft},
            {"label", "Label", false, "Basic", "", Lucide::ImGui::Type},
            {"spinner", "Spinner", false, "Basic", "", Lucide::ImGui::Loader},
            {"separator", "Separator", false, "Basic", "", Lucide::ImGui::Minus},
            {"toggle", "Toggle", false, "Basic", "", Lucide::ImGui::SquareMousePointer},
            {"buttons", "Button Group", false, "Basic", "", Lucide::ImGui::Columns2},
            {"toggles", "Toggle Group", false, "Basic", "", Lucide::ImGui::Group},
            {"forms", "Form helpers", false, "Forms", "", Lucide::ImGui::TextSearch},
            {"input", "Input", false, "Forms", "", Lucide::ImGui::TextCursorInput},
            {"textarea", "Textarea", false, "Forms", "", Lucide::ImGui::AlignLeft},
            {"input-group", "Input Group", false, "Forms", "", Lucide::ImGui::PanelsTopLeft},
            {"code", "Input OTP", false, "Forms", "", Lucide::ImGui::KeyRound},
            {"field", "Field", false, "Forms", "", Lucide::ImGui::ListChecks},
            {"select", "Select", false, "Forms", "", Lucide::ImGui::ChevronsUpDown},
            {"combo", "Combobox", false, "Forms", "", Lucide::ImGui::ListFilter},
            {"radio", "Radio Group", false, "Forms", "", Lucide::ImGui::CircleDot},
            {"disclosure", "Disclosure", false, "Display", "", Lucide::ImGui::ChevronsUpDown},
            {"feedback", "Feedback", false, "Display", "", Lucide::ImGui::Bell},
            {"alert", "Alert", false, "Display", "", Lucide::ImGui::TriangleAlert},
            {"file", "Attachment", false, "Display", "", Lucide::ImGui::Paperclip},
            {"avatar", "Avatar", false, "Display", "", Lucide::ImGui::CircleUser},
            {"empty", "Empty", false, "Display", "", Lucide::ImGui::Inbox},
            {"item", "Item", false, "Display", "", Lucide::ImGui::LayoutList},
            {"kbd", "Kbd", false, "Display", "", Lucide::ImGui::Keyboard},
            {"marker", "Marker", false, "Display", "", Lucide::ImGui::TextQuote},
            {"progress", "Progress", false, "Display", "", Lucide::ImGui::Activity},
            {"table", "Table", false, "Display", "", Lucide::ImGui::Table},
            {"data-table", "Data Table", false, "Display", "", Lucide::ImGui::Table2},
            {"navigation", "Sidebar", false, "Navigation", "", Lucide::ImGui::PanelLeft},
            {"path", "Breadcrumb", false, "Navigation", "", Lucide::ImGui::Waypoints},
            {"command", "Command", false, "Navigation", "", Lucide::ImGui::Command},
            {"menus", "Menubar", false, "Navigation", "", Lucide::ImGui::Menu},
            {"tabs", "Tabs", false, "Navigation", "", Lucide::ImGui::PanelsTopLeft},
            {"confirm", "Alert Dialog", false, "Overlays", "", Lucide::ImGui::MessageSquareWarning},
            {"context", "Context Menu", false, "Overlays", "", Lucide::ImGui::ListTree},
            {"dialog", "Dialog", false, "Overlays", "", Lucide::ImGui::AppWindow},
            {"dropdown", "Dropdown Menu", false, "Overlays", "", Lucide::ImGui::SquareMenu},
            {"hover", "Hover Card", false, "Overlays", "", Lucide::ImGui::PanelTop},
            {"popover", "Popover", false, "Overlays", "", Lucide::ImGui::MessageSquare},
            {"tooltip", "Tooltip", false, "Overlays", "", Lucide::ImGui::MessageCircle}};
        static_assert(std::size(entries) == static_cast<int>(Page::Tooltip) + 1);

        // Grouped examples are discoverable by their public API names.
        std::string_view SearchTerms(Page page) {
            switch (page) {
            case Page::Customization:
                return "Style StyleScope Draw Behavior Animation Motion Renderer Theme";
            case Page::Layout:
                return "Stack Row Grid Flex Wrap Spacer Container Card Panel ScrollArea";
            case Page::Typography:
                return "Heading Text Paragraph Caption Link Code";
            case Page::Window:
                return "ChildWindow";
            case Page::Forms:
                return "SearchField NumberInput FormRow";
            case Page::Disclosure:
                return "Accordion Collapsible";
            case Page::Feedback:
                return "Skeleton Toast";
            case Page::Navigation:
                return "NavigationGroup NavigationItem";
            default:
                return {};
            }
        }

        bool Matches(std::string_view value, std::string_view filter) {
            return filter.empty() ||
                   std::search(
                       value.begin(), value.end(), filter.begin(), filter.end(),
                       [](unsigned char a, unsigned char b) { return std::tolower(a) == std::tolower(b); }
                   ) != value.end();
        }

        float Brand(const Theme& theme, const Palette& colors, float s, bool compact) {
            const auto p = ImGui::GetCursorScreenPos();
            auto& draw = *ImGui::GetWindowDrawList();
            ImGui::PushFont(theme.mediumFont, 18);
            draw.AddText({p.x, p.y + 5 * s}, colors.text, "ImGida");
            const float end = p.x + ImGui::CalcTextSize("ImGida").x;
            ImGui::PopFont();
            if (!compact)
                draw.AddText({end + 6 * s, p.y + 8 * s}, colors.muted, "Gallery");
            return end;
        }
    } // namespace

    using namespace ImGida;

    void Catalog::Navigation(const Theme& theme, float s, bool narrow, bool& darkMode) {
        const auto colors = Colors(darkMode);
        const auto origin = ImGui::GetCursorScreenPos();
        const float width = ImGui::GetContentRegionAvail().x;
        ImGui::SetCursorScreenPos({origin.x + 16 * s, origin.y + 16 * s});
        const float titleEnd = Brand(theme, colors, s, narrow);
        ImGui::SetCursorScreenPos({origin.x + width - 44 * s, origin.y + 16 * s});
        if (Button(
                "theme", "",
                {.size = Size::Compact,
                 .variant = ButtonVariant::Ghost,
                 .icon = darkMode ? Lucide::ImGui::Sun : Lucide::ImGui::Moon}
            ))
            darkMode = !darkMode;
        Tooltip(darkMode ? "Light mode" : "Dark mode");

        if (narrow) {
            focusFilter = false;
            ImGui::SetCursorScreenPos({titleEnd + 16 * s, origin.y + 14 * s});
            const float pickerWidth = ImGui::GetContentRegionAvail().x / s - 60;
            int index = static_cast<int>(page);
            if (Select("components", entries, index, "Component", pickerWidth, {.alignSelected = false})) {
                page = static_cast<Page>(index);
                filter.clear();
            }
            return;
        }

        ImGui::SetCursorScreenPos({origin.x + 14 * s, origin.y + 60 * s});
        // Request focus on mouse down so the editor is active by the time the mouse is released.
        const bool pressingClear = !filter.empty() && ImGui::IsMouseClicked(ImGuiMouseButton_Left) &&
                                   ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows) &&
                                   ImGui::IsMouseHoveringRect(clearMin, clearMax);
        bool clear = false;
        // Keep the trailing slot mounted so the editor stays in the same ImGui ID scope.
        auto clearButton = [&] {
            if (filter.empty()) {
                ImGui::Dummy({24 * s, 24 * s});
                return;
            }
            clear = Button(
                "clear", "",
                {.size = Size::ExtraSmall, .variant = ButtonVariant::Ghost, .icon = Lucide::ImGui::X}
            );
            clearMin = ImGui::GetItemRectMin();
            clearMax = ImGui::GetItemRectMax();
            clear |= ImGui::IsItemClicked();
        };
        const bool edited = InputGroup(
            "filter", filter, {.placeholder = "Find a component", .width = width / s - 28},
            {
                .leading = [&] { DrawIcon(Lucide::ImGui::Search, 15, theme.mutedText); },
                .trailing = clearButton,
                .trailingWidth = 24,
                .focusEditor = pressingClear || focusFilter,
                .trailingInset = 4,
            }
        );
        focusFilter = clear && !pressingClear;
        if (clear)
            filter.clear();

        ImGui::SetCursorScreenPos({origin.x, origin.y + 104 * s});
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {10 * s, 6 * s});
        if (ImGui::BeginChild(
                "list", {}, ImGuiChildFlags_AlwaysUseWindowPadding | ImGuiChildFlags_NavFlattened
            )) {
            ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 2 * s);
            auto* store = ImGui::GetStateStorage();
            const auto selection = ImGui::GetID("selection");
            const bool reveal = store->GetInt(selection) != static_cast<int>(page) || edited || clear;
            if (edited || clear)
                ImGui::SetScrollY(0);
            std::string_view group;
            for (const auto& entry : entries) {
                const auto target = static_cast<Page>(&entry - entries);
                if (!Matches(entry.label, filter) && !Matches(entry.group, filter) &&
                    !Matches(SearchTerms(target), filter))
                    continue;
                if (group != entry.group) {
                    if (!group.empty())
                        ImGui::Dummy({0, 12 * s});
                    group = entry.group;
                    const auto p = ImGui::GetCursorScreenPos();
                    ImGui::PushFont(theme.mediumFont, 12);
                    ImGui::GetWindowDrawList()->AddText(
                        {p.x + 10 * s, p.y + 5 * s}, colors.muted, entry.group
                    );
                    ImGui::PopFont();
                    ImGui::Dummy({0, 24 * s});
                }
                if (SidebarItem(entry.id, entry.label, page == target, entry.icon))
                    page = target;
                if (page == target && filter.empty() && reveal)
                    ImGui::SetScrollHereY();
            }
            store->SetInt(selection, static_cast<int>(page));
            if (group.empty()) {
                ImGui::Indent(10 * s);
                ImGui::TextDisabled("No matching components");
                ImGui::Unindent(10 * s);
            }
            ImGui::PopStyleVar();
        }
        ImGui::EndChild();
        ImGui::PopStyleVar();
    }

    void Catalog::Draw(const Theme& theme, float scale) {
        switch (page) {
        case Page::Playground:
#ifndef IMGIDA_PREVIEWS
            playground.Draw(theme, codeFont, scale);
#endif
            return;
        case Page::Customization:
            return DrawCustomizationPage(theme, codeFont, scale);
        case Page::Layout:
            return DrawLayoutPage(theme, codeFont, scale);
        case Page::Typography:
            return DrawTypographyPage(theme, codeFont, scale);
        case Page::Window:
            return DrawWindowPage(theme, codeFont, scale);
        case Page::Splitter:
            return DrawSplitterPage(theme, codeFont, scale);
        case Page::Forms:
            return DrawFormsPage(theme, codeFont, scale);
        case Page::Disclosure:
            return DrawDisclosurePage(theme, codeFont, scale);
        case Page::Feedback:
            return DrawFeedbackPage(theme, codeFont, scale);
        case Page::Navigation:
            return DrawNavigationPage(theme, codeFont, scale);
        case Page::Button:
            return DrawButtonPage(theme, codeFont, scale);
        case Page::Badge:
            return DrawBadgePage(theme, codeFont, scale);
        case Page::Checkbox:
            return DrawCheckboxPage(theme, codeFont, scale);
        case Page::Switch:
            return DrawSwitchPage(theme, codeFont, scale);
        case Page::Label:
            return DrawLabelPage(theme, codeFont, scale);
        case Page::Spinner:
            return DrawSpinnerPage(theme, codeFont, scale);
        case Page::Separator:
            return DrawSeparatorPage(theme, codeFont, scale);
        case Page::Input:
            return DrawInputPage(theme, codeFont, scale);
        case Page::Textarea:
            return DrawTextareaPage(theme, codeFont, scale);
        case Page::InputGroup:
            return DrawInputGroupPage(theme, codeFont, scale);
        case Page::InputOTP:
            return DrawInputOTPPage(theme, codeFont, scale);
        case Page::Field:
            return DrawFieldPage(theme, codeFont, scale);
        case Page::Tooltip:
            return DrawTooltipPage(theme, codeFont, scale);
        case Page::Kbd:
            return DrawKbdPage(theme, codeFont, scale);
        case Page::Marker:
            return DrawMarkerPage(theme, codeFont, scale);
        case Page::Popover:
            return DrawPopoverPage(theme, codeFont, scale);
        case Page::HoverCard:
            return DrawHoverCardPage(theme, codeFont, scale);
        case Page::DropdownMenu:
            return DrawDropdownMenuPage(theme, codeFont, scale, images);
        case Page::Dialog:
            return DrawDialogPage(theme, codeFont, scale);
        case Page::ContextMenu:
            return DrawContextMenuPage(theme, codeFont, scale);
        case Page::AlertDialog:
            return DrawAlertDialogPage(theme, codeFont, scale);
        case Page::Tabs:
            return DrawTabsPage(theme, codeFont, scale);
        case Page::Menubar:
            return DrawMenubarPage(theme, codeFont, scale);
        case Page::Command:
            return DrawCommandPage(theme, codeFont, scale);
        case Page::Breadcrumb:
            return DrawBreadcrumbPage(theme, codeFont, scale);
        case Page::Table:
            return DrawTablePage(theme, codeFont, scale);
        case Page::DataTable:
            return DrawDataTablePage(theme, codeFont, scale);
        case Page::Progress:
            return DrawProgressPage(theme, codeFont, scale);
        case Page::Item:
            return DrawItemPage(theme, codeFont, scale, images);
        case Page::Empty:
            return DrawEmptyPage(theme, codeFont, scale, images);
        case Page::Avatar:
            return DrawAvatarPage(theme, codeFont, scale, images);
        case Page::Attachment:
            return DrawAttachmentPage(theme, codeFont, scale, images);
        case Page::Alert:
            return DrawAlertPage(theme, codeFont, scale);
        case Page::RadioGroup:
            return DrawRadioGroupPage(theme, codeFont, scale);
        case Page::Combobox:
            return DrawComboboxPage(theme, codeFont, scale);
        case Page::Select:
            return DrawSelectPage(theme, codeFont, scale);
        case Page::ToggleGroup:
            return DrawToggleGroupPage(theme, codeFont, scale, weights);
        case Page::ButtonGroup:
            return DrawButtonGroupPage(theme, codeFont, scale);
        case Page::Toggle:
            return DrawTogglePage(theme, codeFont, scale);
        }
    }
} // namespace Gallery
