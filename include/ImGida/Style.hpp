#pragma once

#include <ImGida/Draw.hpp>
#include <ImGida/Motion.hpp>

namespace ImGida {
    enum class Component {
        All,
        Alert,
        AlertDialog,
        Attachment,
        Avatar,
        Badge,
        Breadcrumb,
        Button,
        ButtonGroup,
        Checkbox,
        Combobox,
        Command,
        ContextMenu,
        DataTable,
        Dialog,
        DropdownMenu,
        Empty,
        Field,
        HoverCard,
        Icon,
        Input,
        InputGroup,
        InputOTP,
        Item,
        Kbd,
        Label,
        Marker,
        Menu,
        Menubar,
        Popover,
        Progress,
        RadioGroup,
        Select,
        Separator,
        Spinner,
        Switch,
        SwitchField,
        Table,
        Tabs,
        Textarea,
        Toggle,
        ToggleGroup,
        Tooltip,
        Stack,
        Row,
        Wrap,
        Flex,
        Grid,
        Container,
        Spacer,
        Card,
        Panel,
        ScrollArea,
        Window,
        ChildWindow,
        Text,
        Heading,
        Paragraph,
        Caption,
        Link,
        Code,
        Sidebar,
        NavigationItem,
        NavigationGroup,
        SearchField,
        NumberInput,
        FormRow,
        Collapsible,
        Accordion,
        Toast,
        Skeleton,
        Splitter,
        Property,
        Sparkline,
        Steps
    };

    struct TextStyle {
        ImFont* font = nullptr;
        float size = 0;
    };

    struct Typography {
        TextStyle body{}, heading{nullptr, 22}, label{}, caption{nullptr, 12}, description{}, code{}, link{},
            paragraph{};
    };

    /// Sparse values inherit from less specific styles. An explicit zero is different from an omitted value.
    struct StateStyle {
        std::optional<Color> background{}, foreground{}, border{};
        std::optional<float> opacity{};
    };

    struct Interaction {
        Rect bounds{};
        bool hovered = false;
        bool pressed = false;
        bool focused = false;
        bool activated = false;
        bool selected = false;
        bool disabled = false;
        bool busy = false;
        bool invalid = false;
        bool visible = false;
    };

    /// Drawing callbacks are synchronous. Use the supplied bounds without applying scale again.
    struct RenderContext : Interaction {
        Draw draw;
        std::string_view label;
        float scale;
        Component component;
    };

    using Renderer = std::function<void(const RenderContext&)>;
    using ButtonRenderContext = RenderContext;

    struct Style {
        std::optional<float> width{}, height{}, radius{};
        std::optional<Padding> padding{};
        std::optional<float> gap{}, borderWidth{}, fontSize{}, iconSize{};
        ImFont* font = nullptr;
        std::optional<Color> background{}, foreground{}, border{};
        std::optional<float> opacity{};
        std::optional<bool> animated{};
        StateStyle normal{}, hovered{}, pressed{}, focused{}, selected{}, invalid{}, busy{}, disabled{};

        /// Merge explicit properties. Each state inherits separately.
        void Merge(const Style& overrides);
        [[nodiscard]] StateStyle Resolve(const Interaction& state) const;
    };

    /// Scope a partial style to all controls or a single component type. Nest scopes in stack order.
    class StyleScope {
      public:
        explicit StyleScope(const Style& style);
        StyleScope(Component target, const Style& style);
        ~StyleScope();
        StyleScope(const StyleScope&) = delete;
        StyleScope& operator=(const StyleScope&) = delete;

      private:
        friend class ComponentScope;
        void Apply(Component target, Style& style) const;
        Style m_Style;
        Component m_Target;
        ImGuiContext* m_Context;
        const StyleScope* m_Previous;
    };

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
