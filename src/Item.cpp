#include <ImGida/Item.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Primitives.hpp"
#include "detail/Typeahead.hpp"
#include <algorithm>
#include <cmath>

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

            Slot(const char* name, const Content& content, float estimate, float scale)
                : id(ImGui::GetID(name)), size{} {
                if (content) {
                    auto* store = ImGui::GetStateStorage();
                    size = {store->GetFloat(id, estimate) * scale, store->GetFloat(id + 1, 16) * scale};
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
            const auto m = Layout(options.size);
            const bool menu = options.size == ItemSize::Menu;
            const bool compact = menu || options.size == ItemSize::ExtraSmall;
            const auto a = ImGui::GetCursorScreenPos();
            const float width = skin.Width(options.width);
            const float pad = std::min(m.x * s, width / 2);
            const float inside = std::max(1.f, width - 2 * pad);
            const float header = options.header.GetTexID() ? inside + 10 * s : 0;
            const Slot leading("##media", media, menu ? 26 : 16, s);
            const Slot trailing("##actions", actions, interactive ? 16 : 72, s);
            const float left = a.x + pad + (media ? leading.size.x + m.gap * s : 0);
            const float right = a.x + width - pad;
            const float actionX = std::max(a.x + pad, right - trailing.size.x);
            const float room = std::max(1.f, actionX - left - (actions ? m.gap * s : 0));
            const float titleLine = std::max(m.titleLine * s, ImGui::GetFontSize());
            const float detailSize = compact ? ImGui::GetStyle().FontSizeBase * 12 / 14 : 0;
            const float gap = !title.empty() && !description.empty() ? m.textGap * s : 0;
            const float titleHeight = title.empty() ? 0 : titleLine;
            float detailHeight, detailLine;
            {
                Detail::FontScope face(nullptr, detailSize);
                detailLine = std::max(m.descriptionLine * s, ImGui::GetFontSize());
                detailHeight = Detail::TextBlock(description, room, detailLine, true).y;
            }
            const float textHeight = titleHeight + gap + detailHeight;
            const float row = std::max({leading.size.y, textHeight, trailing.size.y, 1.f});
            const float height = std::ceil(2 * m.y * s + header + row);
            const ImVec2 b{a.x + width, a.y + height};
            const float top = a.y + header + (height - header - row) / 2;
            const float mid = top + row / 2;
            const float radius = (menu ? 8 : t.metrics.radius) * s;
            bool activated = false;
            auto fill = variant == ItemVariant::Muted ? t.neutral.resting.background : Color{};
            fill.w *= .5f;
            ImGui::BeginGroup();
            if (interactive) {
                ImGui::PushStyleColor(ImGuiCol_NavCursor, ImVec4{});
                activated = ImGui::InvisibleButton("##row", {width, height}, ImGuiButtonFlags_EnableNav);
                ImGui::PopStyleColor();
                if (menu) {
                    Detail::Typeahead::Item(title, !(ImGui::GetItemFlags() & ImGuiItemFlags_Disabled));
                    if (activated)
                        ImGui::CloseCurrentPopup();
                }
                if (ImGui::IsItemHovered() || Detail::KeyboardFocusVisible())
                    fill = ImGui::IsItemActive() ? t.neutral.pressed : t.menuHighlight;
            }
            auto* draw = ImGui::GetWindowDrawList();
            draw->AddRectFilled(a, b, ImGui::GetColorU32(fill), radius);
            if (variant == ItemVariant::Outline)
                draw->AddRect(a, b, ImGui::GetColorU32(t.border), radius, 0, s);
            if (interactive && !menu && Detail::KeyboardFocusVisible())
                Detail::FocusBorder(a, b, radius, t.focus, s);
            if (header > 0)
                Image(options.header, {a.x + pad, a.y + m.y * s}, inside, s);

            const float textY = mid - textHeight / 2;
            if (!title.empty()) {
                Detail::FontScope face(t.mediumFont);
                const ImVec2 pos{left, textY + (titleLine - ImGui::GetFontSize()) / 2};
                const ImVec4 clip{left, top, left + room, top + row};
                const auto name = Detail::Label(title).Fit(room);
                name.Draw(pos, clip, ImGui::GetColorU32(t.text));
                if (!options.titleSuffix.empty() && !name.truncated && room > name.width) {
                    const float offset = name.width + 4 * s;
                    Detail::Label(options.titleSuffix)
                        .Fit(std::max(0.f, room - offset))
                        .Draw({pos.x + offset, pos.y}, clip, ImGui::GetColorU32(t.mutedText));
                }
            }
            if (!description.empty()) {
                Detail::FontScope face(nullptr, detailSize);
                Detail::TextBlock(
                    description, room, detailLine, true, {left, textY + titleHeight + gap},
                    ImGui::GetColorU32(t.mutedText)
                );
            }
            const float mediaY = description.empty() || menu
                                     ? mid - leading.size.y / 2
                                     : top + std::min(2 * s, (row - leading.size.y) / 2);
            leading.Draw(media, {a.x + pad, mediaY}, s);
            trailing.Draw(actions, {actionX, mid - trailing.size.y / 2}, s);
            ImGui::SetCursorScreenPos(a);
            ImGui::Dummy({width, height});
            ImGui::EndGroup();
            return activated;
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
