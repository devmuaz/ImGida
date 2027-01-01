#include <ImGida/Item.hpp>
#include <ImGida/Behavior.hpp>
#include <ImGida/Theme.hpp>
#include <ImGida/Tooltip.hpp>
#include "detail/Primitives.hpp"
#include "detail/Typeahead.hpp"
#include <algorithm>
#include <cmath>
#include <string>

namespace ImGida {
    namespace {
        struct Metrics {
            float x, y, gap, textGap, titleLine, descriptionLine;
        };

        Metrics Layout(ItemSize size) {
            switch (size) {
            case ItemSize::Menu:
                return {7, 4, 8, 0, 17, 16};
            case ItemSize::ExtraSmall:
                return {11, 9, 8, 2, 18, 16};
            case ItemSize::Small:
                return {11, 11, 8, 4, 19, 21};
            default:
                return {13, 11, 10, 4, 19, 21};
            }
        }

        // Callbacks may change application state. Remember their logical extents instead
        // of submitting them a second time for measurement.
        struct Slot {
            ImGuiID id;
            ImVec2 size;

            Slot(const char* name, const Content& content, float estimate, float scale, float height = 16)
                : id(ImGui::GetID(name)), size{} {
                if (content) {
                    auto* store = ImGui::GetStateStorage();
                    size = {store->GetFloat(id, estimate) * scale, store->GetFloat(id + 1, height) * scale};
                }
            }

            void Draw(const Content& content, ImVec2 pos, float scale) const {
                if (!content)
                    return;
                ImGui::SetCursorScreenPos(pos);
                ImGui::BeginGroup();
                content();
                ImGui::EndGroup();
                auto* store = ImGui::GetStateStorage();
                const auto measured = ImGui::GetItemRectSize();
                store->SetFloat(id, measured.x / scale);
                store->SetFloat(id + 1, measured.y / scale);
            }
        };

        void Image(ImTextureRef image, ImVec2 pos, float side, float scale) {
            if (image.GetTexID())
                ImGui::GetWindowDrawList()->AddImageRounded(
                    image, pos, {pos.x + side, pos.y + side}, {0, 0}, {1, 1},
                    ImGui::GetColorU32(ImVec4{1, 1, 1, 1}), 6 * scale
                );
        }

        bool DrawItem(
            std::string_view id,
            std::string_view title,
            std::string_view description,
            ItemVariant variant,
            const Content& media,
            const Content& actions,
            const ItemOptions& options,
            bool interactive
        ) {
            Detail::Skin skin(id);
            const auto& [t, s] = skin.style;
            const auto& style = CurrentStyle();
            const bool list = variant == ItemVariant::List;
            auto m = Layout(options.size);
            if (list) {
                m.textGap = 2;
                m.descriptionLine = 17;
            }
            if (style.padding) {
                m.x = std::max(0.f, style.padding->x);
                m.y = std::max(0.f, style.padding->y);
            }
            m.gap = std::max(0.f, style.gap.value_or(m.gap));
            const bool menu = options.size == ItemSize::Menu;
            const bool compact = list || menu || options.size == ItemSize::ExtraSmall;
            const auto a = ImGui::GetCursorScreenPos();
            const float width = skin.Width(options.width);
            const float pad = std::min(m.x * s, width / 2);
            const float inside = std::max(1.f, width - 2 * pad);
            const float header = options.header.GetTexID() ? inside + 10 * s : 0;
            const Slot leading("##media", media, menu ? 26 : list ? 21 : 16, s, list ? 21 : 16);
            const Slot trailing("##actions", actions, interactive ? 16 : 72, s, list ? 18 : 16);
            Slot controls("##controls", options.actions, 72, s, 28);
            if (options.actions && options.actionSize.x > 0)
                controls.size.x = options.actionSize.x * s;
            if (options.actions && options.actionSize.y > 0)
                controls.size.y = options.actionSize.y * s;
            const float left = a.x + pad + (media ? leading.size.x + m.gap * s : 0);
            const float controlsX = std::max(a.x + pad, a.x + width - pad - controls.size.x);
            const float right = controlsX - (options.actions ? m.gap * s : 0);
            const float actionWidth = options.trailingWidth > 0 ? options.trailingWidth * s : trailing.size.x;
            const float beside = right - left - (actions ? actionWidth + m.gap * s : 0);
            const bool stack = actions && options.minTextWidth > 0 && beside < options.minTextWidth * s;
            const float room = std::max(1.f, stack ? right - left : beside);
            const float titleLine = std::max(m.titleLine * s, ImGui::GetFontSize());
            const float detailSize = compact ? ImGui::GetStyle().FontSizeBase * 12 / 14 : 0;
            const float gap = !title.empty() && !description.empty() ? m.textGap * s : 0;
            float titleHeight = title.empty() ? 0 : titleLine;
            if (options.wrapTitle && !title.empty()) {
                Detail::FontScope face(t.mediumFont);
                titleHeight = Detail::TextBlock(title, room, titleLine, true).y;
            }
            float detailHeight, detailLine;
            {
                Detail::FontScope face(nullptr, detailSize);
                detailLine = std::max(m.descriptionLine * s, ImGui::GetFontSize());
                detailHeight = list && !description.empty()
                                   ? detailLine
                                   : Detail::TextBlock(description, room, detailLine, true).y;
            }
            const float textHeight = titleHeight + gap + detailHeight;
            const float row = std::max({leading.size.y, textHeight, stack ? 0.f : trailing.size.y, 1.f});
            const float below = stack ? (list ? 2.f : m.gap) * s + trailing.size.y : 0;
            const float height = std::ceil(2 * m.y * s + header + std::max(row + below, controls.size.y));
            const ImVec2 b{a.x + width, a.y + height};
            const float top = a.y + header + (height - header - row - below) / 2;
            const float mid = top + row / 2;
            const float radius = style.radius.value_or(menu ? 8 : t.metrics.radius) * s;
            Interaction state{};
            auto fill = variant == ItemVariant::Muted ? t.neutral.resting.background : Color{};
            fill.w *= .5f;
            ImGui::BeginGroup();
            if (interactive) {
                ImGui::PushStyleColor(ImGuiCol_NavCursor, ImVec4{});
                const float hitWidth = options.actions ? std::max(1.f, controlsX - a.x) : width;
                state = Behavior::LastItem(
                    ImGui::InvisibleButton("##row", {hitWidth, height}, ImGuiButtonFlags_EnableNav)
                );
                state.selected = options.selected;
                ImGui::PopStyleColor();
                if (menu) {
                    Detail::Typeahead::Item(title, !(ImGui::GetItemFlags() & ImGuiItemFlags_Disabled));
                    if (state.activated)
                        ImGui::CloseCurrentPopup();
                }
                if (list) {
                    // Include the action strip in the hover paint only. Its buttons own their hits.
                    if (options.actions && !state.disabled && ImGui::IsWindowHovered() &&
                        ImGui::IsMouseHoveringRect({controlsX, a.y}, b))
                        state.hovered = true;
                    const float alpha = state.pressed    ? .12f
                                        : state.selected ? .08f
                                        : state.hovered  ? .045f
                                                         : 0.f;
                    fill = t.text.Alpha(alpha);
                } else if (state.selected)
                    fill = t.accent.resting.background.Alpha(
                        state.pressed   ? .15f
                        : state.hovered ? .12f
                                        : .08f
                    );
                else if (!menu && variant == ItemVariant::Outline)
                    fill = t.accent.resting.background.Alpha(
                        state.pressed   ? .07f
                        : state.hovered ? .04f
                                        : 0.f
                    );
                else if (state.hovered || Detail::KeyboardFocusVisible())
                    fill = state.pressed ? t.neutral.pressed : t.menuHighlight;
            }
            const auto borderWidth = style.borderWidth.value_or(t.metrics.borderWidth);
            const bool focusVisible = interactive && !menu && Detail::KeyboardFocusVisible();
            auto colors = style.Resolve(state);
            if (focusVisible && borderWidth <= 0 && !state.pressed && !style.focused.background)
                colors.background = style.hovered.background.value_or(t.menuHighlight);
            const Detail::StateOpacity opacity(colors);
            auto* draw = ImGui::GetWindowDrawList();
            if (options.divider) {
                const float y = a.y - ImGui::GetStyle().ItemSpacing.y / 2;
                const auto ink = options.dividerColor.value_or(t.border);
                draw->AddLine({a.x + pad, y}, {b.x - pad, y}, ImGui::GetColorU32(ink), s);
            }
            draw->AddRectFilled(a, b, ImGui::GetColorU32(colors.background.value_or(fill)), radius);
            if ((variant == ItemVariant::Outline || (list && state.selected) || colors.border) &&
                borderWidth > 0) {
                const auto border = list             ? t.text.Alpha(.28f)
                                    : state.selected ? t.inputBorder.Mix(t.focus, .6f)
                                                     : t.border;
                draw->AddRect(
                    a, b, ImGui::GetColorU32(colors.border.value_or(border)), radius, 0, borderWidth * s
                );
            }
            if (focusVisible && borderWidth > 0)
                Detail::FocusBorder(a, b, radius, t.focus, s);
            if (header > 0)
                Image(options.header, {a.x + pad, a.y + m.y * s}, inside, s);

            const float textY = mid - textHeight / 2;
            const auto titleColor = ImGui::GetColorU32(colors.foreground.value_or(t.text));
            bool truncated = false;
            if (titleHeight > titleLine) {
                Detail::FontScope face(t.mediumFont);
                Detail::TextBlock(title, room, titleLine, true, {left, textY}, titleColor);
            } else if (!title.empty()) {
                Detail::FontScope face(t.mediumFont);
                const ImVec2 pos{left, textY + (titleLine - ImGui::GetFontSize()) / 2};
                const ImVec4 clip{left, top, left + room, top + row};
                const Detail::Label label(title);
                const auto name = label.Fit(room);
                name.Draw(pos, clip, titleColor);
                truncated = name.truncated;
                if (name.truncated && interactive && !list)
                    label.ShowTooltip();
                if (!options.titleSuffix.empty() && !name.truncated && room > name.width) {
                    const float offset = name.width + 4 * s;
                    Detail::Label(options.titleSuffix)
                        .Fit(std::max(0.f, room - offset))
                        .Draw({pos.x + offset, pos.y}, clip, ImGui::GetColorU32(t.mutedText));
                }
            }
            if (!description.empty()) {
                Detail::FontScope face(nullptr, detailSize);
                const float y = textY + titleHeight + gap;
                if (list) {
                    const auto fitted = Detail::Label(description).Fit(room);
                    fitted.Draw(
                        {left, y + (detailLine - ImGui::GetFontSize()) / 2},
                        {left, top, left + room, top + row}, ImGui::GetColorU32(t.mutedText)
                    );
                    truncated |= fitted.truncated;
                } else {
                    Detail::TextBlock(
                        description, room, detailLine, true, {left, y}, ImGui::GetColorU32(t.mutedText)
                    );
                }
            }
            if (list && interactive && truncated)
                Tooltip(
                    std::string(title) + (title.empty() || description.empty() ? "" : "\n") +
                    std::string(description)
                );
            const float mediaY = list ? mid + (below - leading.size.y) / 2
                                 : description.empty() || menu
                                     ? mid - leading.size.y / 2
                                     : top + std::min(2 * s, (row - leading.size.y) / 2);
            leading.Draw(media, {a.x + pad, mediaY}, s);
            const float actionX =
                stack && right - left >= actionWidth ? left : std::max(a.x + pad, right - actionWidth);
            const float actionY = stack ? top + row + below - trailing.size.y : mid - trailing.size.y / 2;
            trailing.Draw(actions, {actionX, actionY}, s);
            controls.Draw(options.actions, {controlsX, mid + (below - controls.size.y) / 2}, s);
            ImGui::SetCursorScreenPos(a);
            ImGui::Dummy({width, height});
            ImGui::EndGroup();
            return state.activated;
        }
    } // namespace

    void Item(
        std::string_view id,
        std::string_view title,
        std::string_view description,
        ItemVariant variant,
        const Content& media,
        const Content& actions,
        const ItemOptions& options
    ) {
        ComponentScope componentScope(Component::Item, options.style);
        DrawItem(id, title, description, variant, media, actions, options, false);
    }

    bool ItemButton(
        std::string_view id,
        std::string_view title,
        std::string_view description,
        ItemVariant variant,
        const Content& media,
        const Content& trailing,
        const ItemOptions& options
    ) {
        ComponentScope componentScope(Component::Item, options.style);
        return DrawItem(id, title, description, variant, media, trailing, options, true);
    }

    void ItemGroup(std::string_view id, const Content& items, float gap) {
        ComponentScope componentScope(Component::Item);
        Detail::Skin skin(id);
        ImGui::BeginGroup();
        ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, std::max(0.f, gap) * skin.style.scale);
        if (items)
            items();
        ImGui::PopStyleVar();
        ImGui::EndGroup();
    }

    void ItemImage(ImTextureRef image, float side) {
        ComponentScope componentScope(Component::Item);
        const float s = Detail::ThemeSelection::Current().scale;
        const float size = std::clamp(side * s, 1.f, std::max(1.f, ImGui::GetContentRegionAvail().x));
        ImGui::Dummy({size, size});
        if (ImGui::IsItemVisible())
            Image(image, ImGui::GetItemRectMin(), size, s);
    }
} // namespace ImGida
