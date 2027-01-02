#pragma once

#include <ImGida/Control.hpp>
#include <ImGida/Style.hpp>
#include <map>
#include <memory>

namespace ImGida {

    /// Matching sRGB fill and text colors with straight alpha.
    struct ColorPair {
        /// Fill behind the content.
        Color background;

        /// Text and glyph color on that fill.
        Color foreground;
    };

    /// Colors for a control at rest, on hover and while pressed.
    struct InteractiveColors {
        /// Default fill and foreground.
        ColorPair resting;

        /// Replacement fill while the pointer is over the control.
        Color hovered;

        /// Replacement fill while the control is held down.
        Color pressed;
    };

    /// Control size and insets in logical pixels.
    struct ControlMetrics {
        /// Minimum height. A large font can require more room.
        float height;

        /// Horizontal inset on each side of the content.
        float paddingX;

        /// Minimum vertical inset above and below the content.
        float paddingY;
    };

    /// Shared dimensions in logical pixels. Supply unscaled values. Components apply the active ThemeScope
    /// scale.
    struct ThemeMetrics {
        /// Space between a glyph and its label.
        float gap = 6.0f;

        /// Base corner radius for controls.
        float radius = 10.0f;

        /// Thickness of control outlines.
        float borderWidth = 1.0f;

        /// Diameter of the busy or disabled indicator on a button without a custom icon.
        float indicatorSize = 11.0f;

        /// Height and insets for Size::Compact.
        ControlMetrics compact{28.0f, 9.0f, 4.0f};

        /// Height and insets for Size::Standard.
        ControlMetrics standard{32.0f, 10.0f, 5.0f};

        /// Height and insets for Size::Comfortable.
        ControlMetrics comfortable{40.0f, 16.0f, 7.0f};

        /// Side length of a standard checkbox indicator.
        float checkboxSize = 16.0f;

        /// Corner radius of a standard checkbox indicator.
        float checkboxRadius = 4.0f;

        /// Width of the standard switch track.
        float switchWidth = 32.0f;

        /// Height of the standard switch track.
        float switchHeight = 18.4f;

        /// Inset between the thumb and the edge of the standard track.
        float switchInset = 1.2f;

        /// Height and insets for Size::ExtraSmall.
        ControlMetrics extraSmall{24, 8, 3};

        /// Height and insets for Size::Large.
        ControlMetrics large{36, 10, 6};

        /// Space between a checkbox and its label.
        float checkboxGap = 8.0f;

        /// Space between a switch track and its label.
        float switchGap = 8.0f;

        /// Padding above and below a stacked field label. Dialog bodies use zero for a compact layout.
        float fieldLabelPaddingY = 2.5f;

        /// Minimum height of a popup choice. Large text can increase the row height.
        float optionHeight = 28;

        /// Minimum height of a command row.
        float commandHeight = 32;

        /// Corner radius for popups and menus.
        float popupRadius = 10;

        /// Default icon size before adjustments for the control size.
        float iconSize = 16;

        /// Minimum vertical frame padding for field contents.
        float fieldPaddingY = 3;

        /// Default gap between parts of a field or input group.
        float fieldGap = 8;
    };

    /// Sparse component defaults. Copies share the table until the next edit.
    class ComponentStyles {
      public:
        /// Get a mutable entry, creating it if absent. Editing a shared table first copies it.
        Style& operator[](Component component);

        /// Look up the exact key without inserting or merging defaults. Returns nullptr when absent.
        const Style* Find(Component component) const;

      private:
        using Table = std::map<Component, Style>;
        std::shared_ptr<Table> m_Table;
    };

    /// Semantic sRGB colors with straight alpha, layout metrics and an optional font. Copy LightTheme() or
    /// DarkTheme() to customize. Defaults derived from other fields are copied at initialization.
    struct Theme {
        /// Background for the host canvas.
        Color canvas;

        /// Fill for raised panels and popups.
        Color surface;

        /// Primary text and glyph color.
        Color text;

        /// Secondary text, descriptions and hints.
        Color mutedText;

        /// Dividers and panel outlines.
        Color border;

        /// General keyboard focus color.
        Color focus;

        /// Palette for primary actions and active indicators.
        InteractiveColors accent;

        /// Palette for secondary actions and subtle highlights.
        InteractiveColors neutral;

        /// Fill and foreground for inactive controls.
        ColorPair disabled;

        /// Control dimensions in logical pixels.
        ThemeMetrics metrics;

        /// Border of resting fields and outlined controls.
        Color inputBorder = border;

        /// Track and thumb palette for an unchecked switch.
        InteractiveColors switchOff = neutral;

        /// Error messages, validation indicators and destructive actions.
        Color destructive{0.73f, 0.12f, 0.12f, 1.0f};

        /// Fill for text fields and outline buttons.
        Color inputFill = surface;

        /// Resting fill opacity for destructive actions, expressed as a fraction.
        float destructiveOpacity = 0.10f;

        /// Background of a hovered or keyboard-highlighted menu row.
        Color menuHighlight = neutral.resting.background;

        /// Borrowed medium-weight font for labels and actions. Also used for headings, dialog
        /// titles and FieldSet legends when typography.heading.font is null. Keep it valid while
        /// in use. A null pointer uses the current font.
        ImFont* mediumFont = nullptr;

        /// Border of focused editors and selection fields. Invalid editors use the destructive color.
        Color inputFocusBorder = focus;

        /// Bubble fill and text colors for explicit hints and shortened labels.
        ColorPair tooltip{text, canvas};

        /// Font and size overrides for text roles. The host owns the referenced fonts.
        Typography typography{};

        /// Default layout gaps and insets in logical pixels.
        Spacing spacing{};

        /// Transition timings, easing and the theme-wide motion switch.
        Motion motion{};

        /// Base overrides applied before component defaults and styles in the current scope.
        Style style{};

        /// Per-component overrides. Component::All applies before the specific component's entry.
        ComponentStyles components{};

        /// Default size of actions, navigation, tabs, single-line editors and choice controls.
        Size controlSize = Size::Standard;

        /// Logical height and padding of a control that inherits this theme's size.
        [[nodiscard]] const ControlMetrics& ControlDimensions() const;
    };

    /// Starting points for MakeTheme. Each preset has a light and a dark palette.
    enum class Preset {
        /// Use the built-in neutral palette and standard metrics.
        Default,

        /// Reduce spacing, text sizes and control heights, and use blue accents.
        /// To change only the control size, set Theme::controlSize to Size::Compact instead.
        Compact,

        /// Use generous spacing, rounded surfaces and violet accents.
        Soft,

        /// Use flat surfaces, borderless inputs and teal accents.
        Minimal,

        /// Use square corners, thicker borders and orange accents.
        Industrial,

        /// Increase contrast, border width and text size, and disable motion by default.
        HighContrast
    };

    /// Create an editable theme. Set dark to true for the dark variant of the chosen preset.
    /// Store the result in a variable that outlives any ThemeScope borrowing it.
    [[nodiscard]] Theme MakeTheme(Preset preset = Preset::Default, bool dark = false);

    /// Borrow the effective theme for the current Dear ImGui context, or DarkTheme() outside a scope.
    /// Component overrides can make this reference local to the current component.
    [[nodiscard]] const Theme& CurrentTheme() noexcept;

    /// Logical-to-screen scale for the current context. Defaults to one outside a ThemeScope.
    [[nodiscard]] float CurrentScale() noexcept;

    /// Borrow the innermost component's merged style for the active theme, or the theme's base style.
    /// StyleScope overrides are merged when a component enters its ComponentScope.
    [[nodiscard]] const Style& CurrentStyle() noexcept;

    /// Access the built-in palette for light backgrounds.
    ///
    /// @return An immutable theme with static lifetime. Copy it before customizing.
    [[nodiscard]] const Theme& LightTheme() noexcept;

    /// Access the default palette for controls without an active theme scope.
    ///
    /// @return An immutable dark theme with static lifetime. Copy it before customizing.
    [[nodiscard]] const Theme& DarkTheme() noexcept;

    /// Implementation details used by the component library.
    namespace Detail {

        /// Internal lookup of the active theme and scale for a context.
        struct ThemeSelection;
        class StateOpacity;
    } // namespace Detail

    /// Select a borrowed theme and scale for the current Dear ImGui context. Scopes may nest. Destroy them in
    /// reverse construction order on the same thread. With no matching scope, components use DarkTheme() at
    /// scale one.
    class ThemeScope {
      public:
        /// Activate a theme. An ImGui context must be current.
        ///
        /// @param theme Theme to use until destruction. It must outlive this scope.
        /// @param scale Logical-to-screen scale factor. A nonpositive or nonfinite value falls back to one.
        explicit ThemeScope(const Theme& theme, float scale = 1.0f) noexcept;

        /// Deleted to prevent a dangling reference to a temporary theme.
        ///
        /// @param theme Temporary theme that would expire before the scope ends.
        /// @param scale Requested scale factor.
        ThemeScope(const Theme&& theme, float scale = 1.0f) = delete;

        /// Restore the previous theme and scale for this context.
        ~ThemeScope();

        /// Copy construction is disabled because each scope occupies one position in the stack.
        ///
        /// @param other Scope that would be copied.
        ThemeScope(const ThemeScope& other) = delete;

        /// Copy assignment is disabled to preserve the nesting order.
        ///
        /// @param other Scope that would replace this one.
        ThemeScope& operator=(const ThemeScope& other) = delete;

      private:
        friend struct Detail::ThemeSelection;

        /// Theme borrowed from the caller.
        const Theme& m_Theme;

        /// Validated scale factor for this scope.
        float m_Scale;

        /// Context that was current at construction.
        ImGuiContext* m_Context;

        /// Previous scope on this thread, possibly for a different context.
        const ThemeScope* m_Previous;
    };

    /// Resolve component defaults, enclosing scopes and the instance style in that order.
    /// Custom controls can use this scope to participate in automatic layout and theming.
    class ComponentScope {
      public:
        /// Apply the component's style to the current Dear ImGui context for this scope.
        ///
        /// @param component Style key for the control being measured or drawn.
        /// @param style Local overrides, applied after enclosing StyleScope values.
        /// @param layout Set to false for measurement or an overlay that consumes no parent layout slot.
        explicit ComponentScope(Component component, const Style& style = {}, bool layout = true);

        /// Restore the previous theme, font and style, then finish the layout slot if one was opened.
        ~ComponentScope();

        /// Each scope owns one position in the component stack and cannot be copied.
        ComponentScope(const ComponentScope&) = delete;

        /// Replacing an active scope would invalidate the nesting order.
        ComponentScope& operator=(const ComponentScope&) = delete;

        /// Effective theme with the component's metric and color overrides. Valid for this scope only.
        const Theme& GetTheme() const {
            return m_Theme;
        }

        /// Scale captured when this component entered its theme scope.
        float Scale() const {
            return m_Scale;
        }

        /// Merged style before interaction states are resolved. Valid for the lifetime of the scope.
        const Style& GetStyle() const {
            return m_Style;
        }

      private:
        friend class Detail::StateOpacity;
        friend const Style& CurrentStyle() noexcept;
        Detail::LayoutItem m_Item;
        const ComponentScope* m_Previous;
        ImGuiContext* m_Context;
        const Theme& m_Base;
        float m_Scale;
        Style m_Style;
        Theme m_Theme;
        ThemeScope m_Scope;
        float m_ParentAlpha = 1;
        float m_Alpha = 1;
        int m_Colors = 0;
        int m_Vars = 0;
        bool m_Font = false;
    };
} // namespace ImGida
