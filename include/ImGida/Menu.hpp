#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Composition.hpp>
#include <optional>

namespace ImGida {

    /// Visual treatment for menu actions.
    enum class MenuVariant {
        /// Use the regular menu foreground and highlight.
        Default,

        /// Use destructive text and a tinted highlight for irreversible actions.
        Destructive
    };

    /// Per-row presentation for menu actions and choices.
    struct MenuItemOptions {
        /// Optional leading glyph drawn at 16 logical pixels.
        Icon icon = nullptr;

        /// Reserve the icon space on a text row to align it with neighboring icons.
        bool inset = false;

        /// Color treatment for the text and its highlight.
        MenuVariant variant = MenuVariant::Default;

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};

        /// Paint a non-interactive status or decoration between the label and any shortcut or check.
        Renderer trailing{};

        /// Width of the trailing slot in logical pixels, excluding its gap. Ignored without trailing.
        float trailingWidth = 16;

        /// Checkable and radio items stay open by default. Enable to close even on re-selection.
        bool closeOnActivate = false;

        /// Called once after the check state or radio selection has been updated. Also runs on ordinary
        /// actions and when the user activates the current radio choice again.
        Content onActivate{};

        /// Muted detail directly after the label. Shrinks first when the panel is narrow.
        std::string_view description{};

        /// Small status indicator before the shortcut or check. A custom trailing slot takes priority.
        std::optional<Color> dotColor{};
    };

    /// Draw an action or a checkable row in a menu. An ordinary action closes the menu. A checkable row
    /// toggles in place and keeps it open unless closeOnActivate is set.
    ///
    /// @param label Non-null, unique ImGui label. Use a ## suffix to distinguish identical visible labels.
    /// @param shortcut Optional null-terminated shortcut hint. The host handles the key binding.
    /// @param enabled False dims the row and blocks activation.
    /// @param[in,out] checked Optional pointer to a caller-owned check state. Pass null for an ordinary
    ///     action.
    /// @param options Presentation, activation callback and dismissal behavior.
    /// @return True in the frame the user activates the row.
    [[nodiscard]] bool MenuItem(
        const char* label,
        const char* shortcut = nullptr,
        bool enabled = true,
        bool* checked = nullptr,
        const MenuItemOptions& options = {}
    );

    /// Choose one value, keeping the menu open by default. The checkmark appears on the left in an
    /// embedded menubar and on the right in other menus, including the main menubar.
    ///
    /// @param label Non-null, unique ImGui label. Use a ## suffix to distinguish identical visible labels.
    /// @param[in,out] selected Current value shared by all rows in this radio group.
    /// @param value Value assigned to the selection when this row is activated.
    /// @param enabled False dims the row and blocks activation.
    /// @param options Presentation, activation callback and dismissal behavior.
    /// @return True only if activation changes the selected value. Use onActivate to detect re-selection.
    [[nodiscard]] bool MenuRadioItem(
        const char* label,
        int& selected,
        int value,
        bool enabled = true,
        const MenuItemOptions& options = {}
    );

    /// Draw a passive section heading. Embedded menubar headings occupy 28 logical pixels in height.
    /// Other menus, including MainMenubar, use a muted heading in a row 24 logical pixels high.
    ///
    /// @param text Visible heading text.
    /// @param inset Indent the heading to align with rows that reserve icon space.
    void MenuLabel(std::string_view text, bool inset = false);

    /// Draw a horizontal rule across the menu with spacing above and below.
    void MenuSeparator();

    /// Draw a nested menu inside a menu content callback. Hover or press Right to enter it. Left or Escape
    /// returns to its parent. Dropdown submenus start at 96 logical pixels wide and grow to fit labels.
    ///
    /// @param label Non-null, unique ImGui label. Use a ## suffix to distinguish identical visible labels.
    /// @param items Draw the nested rows while the submenu is open.
    /// @param enabled False dims the trigger and prevents opening.
    /// @param icon Optional symbol before the trigger label.
    void Submenu(const char* label, const Content& items, bool enabled = true, Icon icon = nullptr);

} // namespace ImGida
