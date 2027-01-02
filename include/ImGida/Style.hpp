#pragma once

#include <ImGida/Draw.hpp>
#include <ImGida/Motion.hpp>

namespace ImGida {
    /// Style keys for Theme::components, StyleScope and Styled. A key can cover several related
    /// entry points. Nested controls resolve their own styles using their own keys.
    enum class Component {
        All,             ///< Common defaults applied before individual component defaults.
        Alert,           ///< Inline alerts with a message and optional actions.
        AlertDialog,     ///< Confirmation dialogs and their built-in actions.
        Attachment,      ///< File attachments and attachment collections.
        Avatar,          ///< Individual avatars and avatar groups.
        Badge,           ///< Short status labels and their width measurements.
        Breadcrumb,      ///< Paths made of navigable segments.
        Button,          ///< Individual buttons and ButtonWidth measurements.
        ButtonGroup,     ///< Actions presented as a connected group.
        Checkbox,        ///< Two-state and mixed-state checkboxes.
        Combobox,        ///< Searchable choice controls.
        Command,         ///< Command lists and command dialogs.
        ContextMenu,     ///< Menus opened from a context target.
        DataTable,       ///< Tables with sorting, filtering and pagination.
        Dialog,          ///< General-purpose modal dialogs.
        DropdownMenu,    ///< Menus opened by a dropdown trigger.
        Empty,           ///< Empty states and their media.
        Field,           ///< Form fields, FieldSet legends, descriptions and errors.
        HoverCard,       ///< Preview cards shown from a hover target.
        Icon,            ///< Standalone glyphs drawn with DrawIcon.
        Input,           ///< Single-line text and file inputs.
        InputGroup,      ///< Editors with leading, trailing or stacked content, including CopyField.
        InputOTP,        ///< One-time code entry.
        Item,            ///< Passive rows and interactive ItemButton rows.
        Kbd,             ///< Keyboard shortcut keycaps.
        Label,           ///< Standalone form labels.
        Marker,          ///< Status notes and interactive markers.
        Menu,            ///< Menu rows and the popup contents of Select.
        Menubar,         ///< Menubar and MainMenubar, including their measurements.
        Popover,         ///< Panels anchored to a trigger.
        Progress,        ///< Single-value and segmented progress bars.
        RadioGroup,      ///< Mutually exclusive choices.
        Select,          ///< Select triggers, their width measurements and PickerButton.
        Separator,       ///< Horizontal and vertical dividers.
        Spinner,         ///< Standalone loading indicators.
        Switch,          ///< Switches with an optional adjacent label.
        SwitchField,     ///< Setting rows with a trailing switch and optional description.
        Table,           ///< Table and TreeTable, including flat tree rows.
        Tabs,            ///< Tab strips with a filled track or an underline.
        Textarea,        ///< Multiline editors and read-only TextOutput.
        Toggle,          ///< Individual toggle buttons.
        ToggleGroup,     ///< Groups of toggle buttons.
        Tooltip,         ///< Hints attached to the previous item.
        Stack,           ///< Vertical groups of controls.
        Row,             ///< Single-line horizontal groups.
        Wrap,            ///< Rows that flow onto additional lines.
        Flex,            ///< Fixed and flexible slots that can stack in narrow spaces.
        Grid,            ///< Equal-width columns.
        Container,       ///< General layout regions.
        Spacer,          ///< Empty space reserved in a layout.
        Card,            ///< Padded card surfaces.
        Panel,           ///< Filled panel surfaces.
        ScrollArea,      ///< Scrollable content regions.
        Window,          ///< Top-level windows and workspace surfaces.
        ChildWindow,     ///< Windows embedded in a parent.
        Text,            ///< Body text drawn with Text.
        Heading,         ///< Heading text.
        Paragraph,       ///< Wrapping paragraphs and the optional Markdown integration.
        Caption,         ///< Secondary caption text.
        Link,            ///< Interactive text links.
        Code,            ///< Inline code text.
        Sidebar,         ///< Navigation sidebars.
        NavigationItem,  ///< Selectable navigation destinations.
        NavigationGroup, ///< Groups of navigation destinations.
        SearchField,     ///< Search inputs with optional clear actions.
        NumberInput,     ///< Numeric editors.
        FormRow,         ///< Responsive label and control rows.
        Collapsible,     ///< Individual expandable sections.
        Accordion,       ///< Groups of expandable sections.
        Toast,           ///< Floating and inline notifications.
        Skeleton,        ///< Loading placeholders.
        Splitter,        ///< Resizable panes and their divider.
        Property,        ///< Label and value pairs.
        Sparkline,       ///< Small inline charts.
        Steps,           ///< Ordered progress through a sequence.
        PasswordField    ///< Fixed-capacity password editors with a visibility action.
    };

    /// Font settings for one text role. An explicit component style takes precedence.
    struct TextStyle {
        /// Borrowed font. Leave null to use the role's fallback font.
        ImFont* font = nullptr;

        /// Size in logical pixels. Zero keeps the current size.
        float size = 0;
    };

    /// Default text roles for a theme. Keep each assigned font alive while the theme is in use.
    struct Typography {
        /// Base font and size for controls and ordinary text.
        TextStyle body{};

        /// Font and size for Heading. Dialog and AlertDialog titles and FieldSet legends share
        /// the font but keep their own size. Style::font takes precedence. A null heading font
        /// falls back to Theme::mediumFont, then to the current font.
        TextStyle heading{nullptr, 22};

        /// Labels beside or above form controls.
        TextStyle label{};

        /// Smaller supporting text and short captions.
        TextStyle caption{nullptr, 12};

        /// Explanatory text below a field label.
        TextStyle description{};

        /// Inline code. Supply a monospace font here if desired.
        TextStyle code{};

        /// Interactive text links.
        TextStyle link{};

        /// Paragraph text, independent of heading and caption sizes.
        TextStyle paragraph{};
    };

    /// Paint overrides for one interaction state. Each omitted value inherits independently.
    struct StateStyle {
        /// Fill behind the component's contents.
        std::optional<Color> background{};

        /// Text and glyph color.
        std::optional<Color> foreground{};

        /// Outline color where the component draws a border.
        std::optional<Color> border{};

        /// Opacity relative to the enclosing Dear ImGui style, from zero to one.
        std::optional<float> opacity{};
    };

    /// Snapshot of a submitted item for the current frame. Flags can be combined.
    struct Interaction {
        /// Item bounds in screen coordinates, ready for use with Draw.
        Rect bounds{};

        /// The pointer is over an interactive item.
        bool hovered = false;

        /// The control is held active. This can remain true across several frames.
        bool pressed = false;

        /// The control holds keyboard or gamepad navigation focus.
        bool focused = false;

        /// A single activation occurred this frame. Use this flag to trigger an action.
        bool activated = false;

        /// The control represents a selected choice or an on state.
        bool selected = false;

        /// Input is disabled for this control.
        bool disabled = false;

        /// The control represents work in progress and can have a distinct appearance.
        bool busy = false;

        /// The value is marked as failing validation.
        bool invalid = false;

        /// At least part of the item is visible in the current clip rectangle.
        bool visible = false;
    };

    /// Drawing inputs and interaction flags borrowed for one synchronous renderer invocation.
    struct RenderContext : Interaction {
        /// Draw into the component's current list using the inherited screen-space bounds.
        Draw draw;

        /// Borrowed display text, possibly empty for an icon-only control.
        std::string_view label;

        /// Multiply logical lengths by this factor before drawing. The bounds are already scaled.
        float scale;

        /// Style key of the control requesting the drawing.
        Component component;
    };

    /// Paint within the supplied bounds. The component handles layout, input and focus.
    /// Keep captured resources alive through the call and do not retain the context.
    using Renderer = std::function<void(const RenderContext&)>;

    /// Button-specific spelling of the shared renderer context.
    using ButtonRenderContext = RenderContext;

    /// Partial component overrides. Dimensions are logical pixels. An absent property inherits,
    /// while an explicit zero can remove padding, spacing or a border. Each component uses the
    /// properties that apply to its layout and rendering.
    struct Style {
        /// Requested width, subject to the component's own sizing and available room.
        std::optional<float> width{};

        /// Requested height. Controls can grow to fit text or other required content.
        std::optional<float> height{};

        /// Corner radius. Set to zero for square corners.
        std::optional<float> radius{};

        /// Horizontal and vertical insets inside the component.
        std::optional<Padding> padding{};

        /// Space between adjacent children or parts of the control.
        std::optional<float> gap{};

        /// Thickness of the outline where supported.
        std::optional<float> borderWidth{};

        /// Text size overriding the theme's typography role.
        std::optional<float> fontSize{};

        /// Size of icons that follow the component's icon metric.
        std::optional<float> iconSize{};

        /// Borrowed font. A null pointer leaves the inherited font unchanged.
        ImFont* font = nullptr;

        /// Base fill before state overrides.
        std::optional<Color> background{};

        /// Base text and glyph color.
        std::optional<Color> foreground{};

        /// Base outline color.
        std::optional<Color> border{};

        /// Base opacity from zero to one, relative to the parent style.
        std::optional<float> opacity{};

        /// Set to false to suppress motion. True still respects Theme::motion.enabled.
        std::optional<bool> animated{};

        /// Paint applied over the base colors and opacity in every state.
        StateStyle normal{};

        /// Pointer hover overrides.
        StateStyle hovered{};

        /// Overrides while the control is held.
        StateStyle pressed{};

        /// Keyboard or gamepad focus overrides.
        StateStyle focused{};

        /// Overrides for a selected or checked control.
        StateStyle selected{};

        /// Validation error overrides.
        StateStyle invalid{};

        /// Overrides while an operation is in progress.
        StateStyle busy{};

        /// Disabled appearance, applied last.
        StateStyle disabled{};

        /// Merge explicit values into this style. Each state inherits separately.
        /// Base paint in overrides also updates normal before its explicit state values are applied.
        void Merge(const Style& overrides);

        /// Resolve paint properties without modifying the style. Later states override only
        /// the properties they set. The order is base, normal, selected, focused, hovered,
        /// pressed, invalid, busy and disabled. Unset properties remain empty for the control to fill.
        [[nodiscard]] StateStyle Resolve(const Interaction& state) const;
    };

    /// Temporarily override matching components in the current Dear ImGui context.
    /// Scopes copy their styles, apply from outermost to innermost and must end in reverse order.
    class StyleScope {
      public:
        /// Apply to every component entered while the scope is active.
        explicit StyleScope(const Style& style);

        /// Apply only to the target key, or to all components for Component::All.
        StyleScope(Component target, const Style& style);

        /// Remove this layer and restore the enclosing style scopes.
        ~StyleScope();

        /// A scope owns one position in the style stack and cannot be copied.
        StyleScope(const StyleScope&) = delete;

        /// Assignment would invalidate the nesting order.
        StyleScope& operator=(const StyleScope&) = delete;

      private:
        friend class ComponentScope;
        void Apply(Component target, Style& style) const;
        Style m_Style;
        Component m_Target;
        ImGuiContext* m_Context;
        const StyleScope* m_Previous;
    };

    /// Call content once under a temporary StyleScope and forward its return value.
    /// The enclosing styles are restored even if the callback throws.
    template <typename Fn> decltype(auto) Styled(Component target, const Style& style, Fn&& content) {
        StyleScope scope(target, style);
        return content();
    }

    namespace Detail {
        void* EnterLayout();
        void LeaveLayout(void* layout);

        struct LayoutItem {
            explicit LayoutItem(bool enabled = true)
                : parent(enabled ? EnterLayout() : nullptr), active(enabled) {
            }

            void* parent;
            bool active;

            ~LayoutItem() {
                if (active)
                    LeaveLayout(parent);
            }
        };
    } // namespace Detail
} // namespace ImGida
