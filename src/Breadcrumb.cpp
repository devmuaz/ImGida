#include <ImGida/Breadcrumb.hpp>
#include <ImGida/Theme.hpp>
#include <ImGida/DropdownMenu.hpp>
#include "detail/Icons.hpp"
#include "detail/Primitives.hpp"
#include <algorithm>

namespace ImGida {
    namespace {
        bool Crumb(std::string_view text, Icon icon, bool link, float iconSize, float fixedWidth = 0) {
            const auto& [theme, s] = Detail::ThemeSelection::Current();
            const Detail::Label label(text);
            const float room = std::max(1.f, ImGui::GetContentRegionAvail().x);
            const float glyph = icon ? iconSize * s : 0;
            const float extra = glyph + (icon && !label.Empty() ? 4 * s : 0);
            const float width = fixedWidth > 0 ? fixedWidth * s : label.Width() + extra;
            const ImVec2 size{std::clamp(width, 1.f, room), std::max(20 * s, ImGui::GetTextLineHeight())};
            bool pressed = false;
            if (link) {
                ImGui::PushStyleColor(ImGuiCol_NavCursor, ImVec4{});
                pressed = ImGui::InvisibleButton("##link", size, ImGuiButtonFlags_EnableNav);
                ImGui::PopStyleColor();
            } else {
                ImGui::Dummy(size);
            }
            if (!ImGui::IsItemVisible())
                return pressed;

            const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
            const bool hovered = link && ImGui::IsItemHovered();
            const bool focused = link && Detail::KeyboardFocusVisible();
            if (hovered)
                ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
            if (focused)
                Detail::FocusBorder({a.x - 3 * s, a.y}, {b.x + 3 * s, b.y}, 4 * s, theme.focus, s);
            const bool current = !link && !icon;
            const auto ink = ImGui::GetColorU32(current || hovered || focused ? theme.text : theme.mutedText);
            const float center = a.y + size.y / 2;
            if (!label.Empty()) {
                const auto fitted = label.Fit(std::max(0.f, size.x - extra));
                fitted.Draw({a.x, center - ImGui::GetTextLineHeight() / 2}, {a.x, a.y, b.x, b.y}, ink);
                if (fitted.truncated)
                    label.ShowTooltip();
            }
            if (icon && size.x >= glyph) {
                const float x = label.Empty() ? a.x + size.x / 2 : b.x - glyph / 2;
                icon(*ImGui::GetWindowDrawList(), {x, center}, glyph, ink);
            }
            return pressed;
        }
    } // namespace

    bool BreadcrumbLink(std::string_view id, std::string_view label, Icon trailingIcon) {
        ComponentScope componentScope(Component::Breadcrumb);
        Detail::Skin skin(id);
        return Crumb(label, trailingIcon, true, 12);
    }

    int Breadcrumb(std::string_view id, Options path, int visibleItems) {
        return Breadcrumb(id, path, {.visibleItems = visibleItems});
    }

    int Breadcrumb(std::string_view id, Options path, const BreadcrumbOptions& options) {
        ComponentScope componentScope(Component::Breadcrumb, options.style);
        if (path.empty())
            return -1;
        Detail::Skin skin(id);
        const float s = skin.style.scale;
        const int count = static_cast<int>(path.size());
        const bool collapse = options.visibleItems >= 3 && count > options.visibleItems;
        const Icon separator = options.separator ? options.separator : Detail::Icons::BreadcrumbSeparator;
        const float gap = 6 * s;
        int clicked = -1;
        ImGui::BeginGroup();
        for (int i = 0; i < count; ++i) {
            const bool overflow = collapse && i == 1;
            if (i > 0) {
                // Wrap a separator and its following label together.
                const float width =
                    overflow ? (options.overflowMenu ? 24 : 16) * s : Detail::Label(path[i].label).Width();
                const float remaining = ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x -
                                        ImGui::GetItemRectMax().x;
                if (remaining >= width + 2 * gap + 14 * s)
                    ImGui::SameLine(0, gap);
                Crumb({}, separator, false, 14);
                ImGui::SameLine(0, gap);
            }
            if (overflow) {
                const int next = count - options.visibleItems + 2;
                if (options.overflowMenu) {
                    DropdownMenu(
                        "##ancestors", [](bool) { return Crumb({}, Detail::Icons::Overflow, true, 16, 24); },
                        [&] {
                            for (int hidden = i; hidden < next; ++hidden) {
                                Detail::Skin row(path[hidden].id);
                                if (MenuItem(path[hidden].label, nullptr, !path[hidden].disabled))
                                    clicked = hidden;
                            }
                        },
                        {.width = 128, .align = PopoverAlign::Start}
                    );
                } else {
                    Crumb({}, Detail::Icons::Overflow, false, 16);
                }
                i = next - 1;
            } else if (i == count - 1) {
                Crumb(path[i].label, nullptr, false, 0);
            } else {
                const auto& item = path[i];
                Detail::Skin row(item.id);
                ImGui::BeginDisabled(item.disabled);
                const bool pressed =
                    options.renderLink ? options.renderLink(item) : BreadcrumbLink("link", item.label);
                ImGui::EndDisabled();
                if (pressed && !item.disabled)
                    clicked = i;
            }
        }
        ImGui::EndGroup();
        return clicked;
    }
} // namespace ImGida
