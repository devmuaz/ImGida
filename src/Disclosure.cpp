#include <ImGida/Disclosure.hpp>
#include <ImGida/Behavior.hpp>
#include <ImGida/Navigation.hpp>

#include "detail/Counter.hpp"
#include "detail/Icons.hpp"
#include "detail/Primitives.hpp"

namespace ImGida {
    namespace {
        bool TreeHeader(const AccordionItem& item, bool open, const Style& style, std::string_view badge) {
            const auto& theme = CurrentTheme();
            const float s = CurrentScale();
            const Detail::FontScope font(theme.mediumFont);
            const auto state = Behavior::Button(
                "header", {.width = style.width.value_or(0),
                           .height = Detail::ControlHeight(theme.ControlDimensions(), s) / s,
                           .disabled = item.disabled,
                           .selected = open}
            );
            if (!state.visible)
                return state.activated;
            Draw draw;
            const auto rect = state.bounds;
            const auto colors = style.Resolve(state);
            const Detail::StateOpacity opacity(colors);
            const float strength = state.pressed ? .1f : state.hovered ? .05f : 0.f;
            const float radius = theme.metrics.radius * s;
            draw.RoundedRect(rect, colors.background.value_or(theme.text.Alpha(strength)), radius);
            if (colors.border)
                draw.Outline(rect, *colors.border, radius, theme.metrics.borderWidth * s);
            const float icon = theme.metrics.iconSize * s;
            const float gap = theme.metrics.gap * s;
            const auto muted =
                ImGui::GetColorU32(state.disabled ? theme.disabled.foreground : theme.mutedText);
            const auto ink = ImGui::GetColorU32(
                state.disabled ? theme.disabled.foreground : colors.foreground.value_or(theme.text)
            );
            const float mid = rect.Center().y;
            float x = rect.min.x;
            draw.Clip(rect, [&] {
                const auto arrow = open ? Detail::Icons::Expand : Detail::Icons::Submenu;
                arrow(draw.Native(), {x + icon / 2, mid}, icon, muted);
                x += icon + gap;
                if (item.icon) {
                    item.icon(draw.Native(), {x + icon / 2, mid}, icon, muted);
                    x += icon + gap;
                }
                const Rect area{{x, rect.min.y}, {rect.max.x - gap, rect.max.y}};
                const float count = Detail::Counter(badge, &area);
                const float right =
                    count > 0 && count <= area.Width() ? area.max.x - count - gap : rect.max.x;
                const Detail::Label label(item.title);
                const auto text = label.Fit(std::max(0.f, right - x));
                if (right > x)
                    text.Draw({x, mid - ImGui::GetFontSize() / 2}, {x, rect.min.y, right, rect.max.y}, ink);
                if (text.truncated)
                    label.ShowTooltip();
            });
            return state.activated;
        }

        bool Section(
            const AccordionItem& item,
            bool& open,
            const Style& style,
            bool toggleImmediately,
            const CollapsibleOptions& options = {}
        ) {
            Detail::Skin skin(item.id);
            ImGui::BeginGroup();
            auto header = style;
            // The outer disclosure already faded the entire group.
            header.opacity.reset();
            header.normal.opacity.reset();
            const bool tree = options.variant == CollapsibleVariant::Tree;
            const bool activated =
                tree ? TreeHeader(item, open, header, options.badge)
                     : NavigationItem(
                           "header", item.title, open,
                           {.icon = item.icon,
                            .trailingIcon = open ? Detail::Icons::Expand : Detail::Icons::Submenu,
                            .disabled = item.disabled,
                            .style = header}
                       );
            if (toggleImmediately && activated)
                open = !open;
            if (item.body && open) {
                ImGui::BeginDisabled(item.disabled);
                if (tree) {
                    const auto& [theme, s] = skin.style;
                    const float offset = (theme.metrics.iconSize + theme.metrics.gap) * s;
                    const auto start = ImGui::GetCursorScreenPos();
                    const float x = start.x + theme.metrics.iconSize * s / 2;
                    ImGui::Indent(offset);
                    ImGui::BeginGroup();
                    item.body();
                    ImGui::EndGroup();
                    ImGui::Unindent(offset);
                    const float bottom = ImGui::GetItemRectMax().y;
                    if (bottom > start.y)
                        Draw{}.Line({x, start.y}, {x, bottom}, theme.border, s);
                } else {
                    item.body();
                }
                ImGui::EndDisabled();
            }
            ImGui::EndGroup();
            return activated;
        }
    } // namespace

    bool Collapsible(
        std::string_view id,
        std::string_view title,
        bool& open,
        const Content& body,
        const CollapsibleOptions& options
    ) {
        const ComponentScope scope(Component::Collapsible, options.style);
        return Section(
            {id, title, body, options.disabled, options.icon}, open, scope.GetStyle(), true, options
        );
    }

    bool Collapsible(
        std::string_view id,
        std::string_view title,
        const Content& body,
        const CollapsibleOptions& options
    ) {
        auto& storage = *ImGui::GetStateStorage();
        const auto key = id.empty() ? ImGui::GetID("") : ImGui::GetID(id.data(), id.data() + id.size());
        bool open = storage.GetBool(key, options.defaultOpen);
        const bool changed = Collapsible(id, title, open, body, options);
        storage.SetBool(key, open);
        return changed;
    }

    bool Accordion(
        std::string_view id,
        int& expanded,
        std::span<const AccordionItem> items,
        const AccordionOptions& options
    ) {
        const ComponentScope scope(Component::Accordion, options.style);
        Detail::Skin skin(id);
        // Snapshot the selection. A lower heading can activate after the old body has already run.
        const int current = expanded;
        int next = current;
        ImGui::BeginGroup();
        for (std::size_t i = 0; i < items.size(); ++i) {
            bool open = static_cast<int>(i) == current;
            if (Section(items[i], open, scope.GetStyle(), false))
                next = open && options.collapsible ? -1 : static_cast<int>(i);
        }
        ImGui::EndGroup();
        if (next == current)
            return false;
        expanded = next;
        return true;
    }
} // namespace ImGida
