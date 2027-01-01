#include <ImGida/Layout.hpp>

#include "detail/Primitives.hpp"

#include <algorithm>
#include <cfloat>

namespace ImGida {
    namespace {
        float Gap(const ComponentScope& scope, float value) {
            const float inherited = scope.GetStyle().gap.value_or(scope.GetTheme().spacing.medium);
            return std::max(0.f, value < 0 ? inherited : value) * scope.Scale();
        }

        struct Group {
            Group() {
                ImGui::BeginGroup();
            }

            ~Group() {
                ImGui::EndGroup();
            }
        };

        struct DisabledGroup {
            inline static thread_local const DisabledGroup* current = nullptr;
            const DisabledGroup* previous = current;
            ImGuiContext* context = ImGui::GetCurrentContext();

            DisabledGroup() {
                current = this;
                ImGui::BeginDisabled();
            }

            DisabledGroup(const DisabledGroup&) = delete;
            DisabledGroup& operator=(const DisabledGroup&) = delete;

            ~DisabledGroup() {
                ImGui::EndDisabled();
                current = previous;
            }
        };

        struct ItemSpacing {
            explicit ItemSpacing(float gap) {
                ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, {gap, gap});
            }

            ~ItemSpacing() {
                ImGui::PopStyleVar();
            }
        };

        // A component suspends its parent flow while it draws. Its own labels, icons,
        // content slots and popups must never consume cells in the parent's grid.
        struct Flow {
            inline static thread_local Flow* active = nullptr;
            Flow* parent = active;
            ImGuiContext* context = ImGui::GetCurrentContext();
            ImDrawList* window = ImGui::GetWindowDrawList();
            Component kind;
            float gap;
            float scale;
            float estimate;
            int index = 0;
            ImGuiID widthKey = 0;
            float probeWidth = 0;

            Flow(Component kind, float gap, float scale, float estimate = 0)
                : kind(kind), gap(gap), scale(scale), estimate(estimate) {
                active = this;
            }

            ~Flow() {
                active = parent;
            }

            static Flow* Current() {
                return active && active->context == ImGui::GetCurrentContext() &&
                               active->window == ImGui::GetWindowDrawList()
                           ? active
                           : nullptr;
            }

            void Next() {
                if (kind == Component::Grid) {
                    ImGui::TableNextColumn();
                    if (ImGui::TableGetRowIndex() > 0)
                        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + gap);
                } else if (kind == Component::Wrap) {
                    ImGui::PushID("##wrapWidths");
                    widthKey = ImGui::GetID(index);
                    ImGui::PopID();
                    const float width = ImGui::GetStateStorage()->GetFloat(widthKey, estimate) * scale;
                    const float remaining = ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x -
                                            ImGui::GetItemRectMax().x;
                    // If the item grows beyond our estimate, it may hit the right edge before
                    // reaching its natural size. Measure it on a full line next frame.
                    probeWidth = 0;
                    if (index && remaining >= width + gap) {
                        if (remaining > width + gap)
                            probeWidth = remaining - gap;
                        ImGui::SameLine(0, gap);
                    }
                } else if (index) {
                    ImGui::SameLine(0, gap);
                }
                ++index;
            }
        };

        void Linear(Component kind, const LayoutOptions& options, const Content& children) {
            ComponentScope scope(kind, options.style);
            Group group;
            const auto gap = Gap(scope, options.gap);
            if (kind == Component::Row) {
                Flow row(kind, gap, scope.Scale());
                if (children)
                    children();
            } else {
                ItemSpacing spacing(gap);
                if (children)
                    children();
            }
        }

        // Column clipping and available-width queries stay native, including inside editors.
        // The same table ID survives responsive changes to the number of columns.
        constexpr int maxColumns = 512;

        struct Columns {
            bool visible;

            Columns(int count, float gap) {
                ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, {gap / 2, 0});
                visible = ImGui::BeginTable(
                    "##columns", count,
                    ImGuiTableFlags_SizingStretchSame | ImGuiTableFlags_NoPadOuterX |
                        ImGuiTableFlags_NoSavedSettings
                );
            }

            ~Columns() {
                if (visible)
                    ImGui::EndTable();
                ImGui::PopStyleVar();
            }
        };

        void Surface(
            Component kind,
            std::string_view id,
            const Content& content,
            const ContainerOptions& options
        ) {
            ComponentScope scope(kind, options.style);
            const auto& theme = scope.GetTheme();
            const auto& style = scope.GetStyle();
            const float scale = scope.Scale();
            const bool card = kind == Component::Card;
            const bool filled = card || kind == Component::Panel;
            const float pad = card ? theme.spacing.large : filled ? theme.spacing.medium : 0.f;
            const auto padding = style.padding.value_or(Padding{pad, pad});
            const auto x = options.padding.x < 0 ? padding.x : options.padding.x;
            const auto y = options.padding.y < 0 ? padding.y : options.padding.y;
            const float radius = style.radius.value_or(filled ? theme.metrics.radius : 0.f);
            const float edge = style.borderWidth.value_or(card ? theme.metrics.borderWidth : 0.f);
            const float width = style.width.value_or(options.width);
            const float height = style.height.value_or(options.height);

            Detail::Skin skin(id);
            const auto colors = style.Resolve({});
            skin.Color(ImGuiCol_ChildBg, colors.background.value_or(filled ? theme.surface : Color{}));
            skin.Color(ImGuiCol_Border, colors.border.value_or(theme.border));
            skin.Color(ImGuiCol_Text, colors.foreground.value_or(theme.text));
            skin.Var(ImGuiStyleVar_WindowPadding, {std::max(0.f, x) * scale, std::max(0.f, y) * scale});
            skin.Var(ImGuiStyleVar_ChildRounding, std::max(0.f, radius) * scale);
            skin.Var(ImGuiStyleVar_ChildBorderSize, std::max(0.f, edge) * scale);

            ImGuiChildFlags flags = ImGuiChildFlags_AlwaysUseWindowPadding;
            if (edge > 0)
                flags |= ImGuiChildFlags_Borders;
            const bool autoHeight = height <= 0 && kind != Component::ScrollArea;
            if (autoHeight)
                flags |= ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysAutoResize |
                         ImGuiChildFlags_NavFlattened;
            const auto scroll = options.horizontalScroll ? ImGuiWindowFlags_HorizontalScrollbar : 0;
            ImVec2 size{skin.Width(width), std::max(0.f, height) * scale};
            const float minimum = std::max(1.f, options.minHeight * scale);
            bool measuring = false;
            if (autoHeight && (options.centered || options.minHeight > 0)) {
                auto* measured = ImGui::GetStateStorage()->GetBoolRef(ImGui::GetID("##measured"));
                measuring = !*measured;
                *measured = true;
            }
            if (options.centered) {
                const auto origin = ImGui::GetCursorScreenPos();
                const auto room = ImGui::GetContentRegionAvail();
                const float inset = 2 * std::max(0.f, options.margin) * scale;
                size.x = std::min(size.x, std::max(1.f, room.x - inset));
                const float limit = std::max(1.f, room.y - inset);
                const ImVec2 center{origin.x + room.x / 2, origin.y + room.y / 2};
                // Dear ImGui defers pivots while measuring a new auto-fit child. Give that
                // hidden pass a centered viewport so its provisional bounds cannot scroll
                // the parent. From the first visible frame the native pivot tracks content.
                if (autoHeight)
                    ImGui::SetNextWindowSizeConstraints(
                        {size.x, measuring ? limit : std::min(minimum, limit)}, {size.x, limit}
                    );
                else
                    size.y = size.y > 0 ? std::min(size.y, limit) : limit;
                if (measuring)
                    ImGui::SetNextWindowPos({center.x - size.x / 2, center.y - limit / 2});
                else
                    ImGui::SetNextWindowPos(center, ImGuiCond_Always, {0.5f, 0.5f});
            } else if (autoHeight && options.minHeight > 0) {
                // Give a new child a visible first frame before its content size is available.
                if (measuring)
                    size.y = minimum;
                ImGui::SetNextWindowSizeConstraints({0, minimum}, {FLT_MAX, FLT_MAX});
            }
            if (options.resetScroll)
                ImGui::SetNextWindowScroll({0, 0});
            const bool visible = ImGui::BeginChild("##surface", size, flags, scroll);

            struct Child {
                ~Child() {
                    ImGui::EndChild();
                }
            } child;

            if (visible && content) {
                ItemSpacing spacing(Gap(scope, options.gap));
                content();
            }
        }
    } // namespace

    void* Detail::EnterLayout() {
        auto* flow = Flow::Current();
        if (flow) {
            Flow::active = nullptr;
            flow->Next();
        }
        return flow;
    }

    void Detail::LeaveLayout(void* parent) {
        if (!parent)
            return;
        auto* flow = static_cast<Flow*>(parent);
        if (flow->kind == Component::Wrap) {
            float width = ImGui::GetItemRectSize().x;
            if (flow->probeWidth > 0 && width == flow->probeWidth)
                width += 1;
            ImGui::GetStateStorage()->SetFloat(flow->widthKey, width / flow->scale);
        }
        Flow::active = flow;
    }

    bool Detail::InDisabledGroup() {
        for (auto* group = DisabledGroup::current; group; group = group->previous)
            if (group->context == ImGui::GetCurrentContext())
                return true;
        return false;
    }

    void Disabled(const Content& content, bool disabled) {
        if (!content)
            return;
        if (!disabled)
            return content();
        const DisabledGroup group;
        content();
    }

    float AvailableWidth() {
        return std::max(0.f, ImGui::GetContentRegionAvail().x / CurrentScale());
    }

    float AvailableHeight() {
        return std::max(0.f, ImGui::GetContentRegionAvail().y / CurrentScale());
    }

    void Stack(const LayoutOptions& options, const Content& children) {
        Linear(Component::Stack, options, children);
    }

    void Stack(const Content& children) {
        Stack({}, children);
    }

    void Row(const LayoutOptions& options, const Content& children) {
        Linear(Component::Row, options, children);
    }

    void Row(const Content& children) {
        Row({}, children);
    }

    void Spacer(float extent) {
        const auto* flow = Flow::Current();
        const bool horizontal = flow && (flow->kind == Component::Row || flow->kind == Component::Wrap);
        Spacer(horizontal ? Vec2{extent, 0} : Vec2{0, extent});
    }

    void Spacer(Vec2 size) {
        ComponentScope scope(Component::Spacer);
        const float scale = scope.Scale();
        ImGui::Dummy({std::max(0.f, size.x) * scale, std::max(0.f, size.y) * scale});
    }

    void Wrap(std::string_view id, const WrapOptions& options, const Content& children) {
        ComponentScope scope(Component::Wrap, options.style);
        Group group;
        Detail::Skin skin(id);
        const float gap = Gap(scope, options.gap);
        skin.Var(ImGuiStyleVar_ItemSpacing, {gap, gap});
        Flow wrap(Component::Wrap, gap, scope.Scale(), std::max(0.f, options.estimatedWidth));
        if (children)
            children();
    }

    void Grid(std::string_view id, const GridOptions& options, const Content& children) {
        ComponentScope scope(Component::Grid, options.style);
        Detail::Skin skin(id);
        const float gap = Gap(scope, options.gap);
        const float minWidth = std::max(0.f, options.minWidth) * scope.Scale();
        int count = std::clamp(options.columns, 1, maxColumns);
        if (minWidth > 0) {
            const float fit = (ImGui::GetContentRegionAvail().x + gap) / (minWidth + gap);
            count = static_cast<int>(std::clamp(fit, 1.f, static_cast<float>(count)));
        }
        Group group;
        Columns columns(count, gap);
        if (columns.visible && children) {
            Flow grid(Component::Grid, gap, scope.Scale());
            children();
        }
    }

    void Flex(std::string_view id, std::span<const FlexSlot> slots, const FlexOptions& options) {
        if (slots.empty())
            return;
        ComponentScope scope(Component::Flex, options.style);
        Detail::Skin skin(id);
        const float gap = Gap(scope, options.gap);
        const float scale = scope.Scale();
        const float available = ImGui::GetContentRegionAvail().x;
        float fixed = gap * static_cast<float>(slots.size() - 1);
        float weight = 0, lightest = 0;
        const auto grow = [](const FlexSlot& slot) {
            return slot.grow > 0 ? slot.grow : 1.f;
        };
        for (const auto& slot : slots) {
            if (slot.width > 0) {
                fixed += slot.width * scale;
            } else {
                const float fraction = grow(slot);
                weight += fraction;
                lightest = lightest ? std::min(lightest, fraction) : fraction;
            }
        }
        const float required =
            fixed + (lightest > 0 ? std::max(0.f, options.minWidth) * scale * weight / lightest : 0);
        const bool stack = slots.size() > maxColumns || available < required;
        Group group;
        Columns columns(stack ? 1 : static_cast<int>(slots.size()), gap);
        if (!columns.visible)
            return;
        if (!stack) {
            for (const auto& slot : slots) {
                if (slot.width > 0)
                    ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, slot.width * scale);
                else
                    ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthStretch, grow(slot));
            }
        }
        // Measure each slot once, excluding the offset used to center it. This lets
        // the row shrink again when a wrapping message becomes shorter.
        const bool center = options.centerVertically && !stack;
        auto* storage = ImGui::GetStateStorage();
        const auto heightKey = center ? ImGui::GetID("row-height") : 0;
        const float previous = center ? storage->GetFloat(heightKey, 1.f) : 0;
        float tallest = 1;
        int index = 0;
        for (const auto& slot : slots) {
            const int key = index++;
            if (stack && !slot.content)
                continue;
            ImGui::TableNextColumn();
            if (ImGui::TableGetRowIndex() > 0)
                ImGui::SetCursorPosY(ImGui::GetCursorPosY() + gap);
            if (slot.content) {
                ImGui::PushID(key);

                struct PopID {
                    ~PopID() {
                        ImGui::PopID();
                    }
                } pop;

                if (center) {
                    Detail::CenterSlot("slot-height", slot.content, previous);
                    tallest = std::max(tallest, ImGui::GetItemRectSize().y);
                } else {
                    slot.content();
                }
            }
        }
        if (center)
            storage->SetFloat(heightKey, tallest);
    }

    void Flex(std::string_view id, std::initializer_list<FlexSlot> slots, const FlexOptions& options) {
        Flex(id, std::span<const FlexSlot>(slots), options);
    }

    void Container(std::string_view id, const Content& content, const ContainerOptions& options) {
        Surface(Component::Container, id, content, options);
    }

    void Panel(std::string_view id, const Content& content, const ContainerOptions& options) {
        Surface(Component::Panel, id, content, options);
    }

    void Card(std::string_view id, const Content& content, const ContainerOptions& options) {
        Surface(Component::Card, id, content, options);
    }

    void ScrollArea(std::string_view id, const Content& content, const ContainerOptions& options) {
        Surface(Component::ScrollArea, id, content, options);
    }

    void ScrollToItem(float alignment) {
        ImGui::SetScrollHereY(std::clamp(alignment, 0.f, 1.f));
    }
} // namespace ImGida
