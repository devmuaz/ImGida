#include <ImGida/Tooltip.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Primitives.hpp"
#include <algorithm>
#include <bit>
#include <cmath>

namespace ImGida {
    namespace {
        // Only the hovered trigger needs a timer. Keep it in the host's ImGui storage
        // so switching windows or contexts cannot transfer a delay or dismissal.
        bool Ready(float delay, bool fallback) {
            if (!ImGui::IsItemVisible() || !ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
                return false;
            ImGuiID trigger = ImGui::GetItemID();
            if (!trigger) {
                // Passive icons and badges are Dummy items without a widget ID.
                const auto a = ImGui::GetItemRectMin();
                ImGui::PushID(static_cast<int>(a.x));
                trigger = ImGui::GetID(static_cast<int>(a.y));
                ImGui::PopID();
            }
            auto* storage = ImGui::GetStateStorage();
            const auto key = ImGui::GetID("##ImGidaTooltip");
            const auto ownerKey = key + 1, startKey = key + 2, explicitKey = key + 3, shownKey = key + 4;
            const int frame = ImGui::GetFrameCount();
            const int last = storage->GetInt(key, -1);
            if (storage->GetInt(shownKey, -1) == frame)
                return false;
            const float now = static_cast<float>(ImGui::GetTime());
            const int owner = std::bit_cast<int>(trigger);
            const bool fresh = last < frame - 1 || storage->GetInt(ownerKey) != owner;
            if (fresh) {
                storage->SetInt(ownerKey, owner);
                storage->SetFloat(startKey, now);
            }
            storage->SetInt(key, frame);
            if (ImGui::IsKeyPressed(ImGuiKey_Escape, false))
                storage->SetFloat(startKey, -1);

            // A truncated label runs inside its widget, before the caller can supply a
            // better hint. Give that call the first frame and priority on later frames.
            if (fallback && (fresh || storage->GetInt(explicitKey, -1) == frame - 1))
                return false;
            if (!fallback)
                storage->SetInt(explicitKey, frame);
            const float start = storage->GetFloat(startKey);
            if (start < 0 || (!Detail::KeyboardFocusVisible() && now - start < delay))
                return false;
            storage->SetInt(shownKey, frame);
            return true;
        }

        struct Placement {
            ImVec2 pos;
            ImVec2 direction; // Unit vector from the bubble toward its trigger.
        };

        Placement Place(TooltipSide side, ImVec2 a, ImVec2 b, ImVec2 size, ImVec2 lo, ImVec2 hi, float gap) {
            const bool vertical = side == TooltipSide::Top || side == TooltipSide::Bottom;
            const float before = vertical ? a.y - lo.y : a.x - lo.x;
            const float after = vertical ? hi.y - b.y : hi.x - b.x;
            const float needed = (vertical ? size.y : size.x) + gap;
            bool first = side == TooltipSide::Top || side == TooltipSide::Left;
            if ((first ? before : after) < needed)
                first = before >= after;

            ImVec2 pos{(a.x + b.x - size.x) / 2, (a.y + b.y - size.y) / 2};
            ImVec2 direction{};
            if (vertical) {
                pos.y = first ? a.y - needed : b.y + gap;
                direction.y = first ? 1.f : -1.f;
            } else {
                pos.x = first ? a.x - needed : b.x + gap;
                direction.x = first ? 1.f : -1.f;
            }
            if (std::max(before, after) < needed)
                direction = {}; // No room for a pointer between the bubble and the item.
            pos.x = std::clamp(std::round(pos.x), lo.x, std::max(lo.x, hi.x - size.x));
            pos.y = std::clamp(std::round(pos.y), lo.y, std::max(lo.y, hi.y - size.y));
            return {pos, direction};
        }

        void Arrow(
            ImDrawList& draw,
            ImVec2 a,
            ImVec2 b,
            ImVec2 anchor,
            ImVec2 dir,
            float radius,
            float length,
            ImU32 color
        ) {
            if (length <= 0 || (dir.x == 0 && dir.y == 0))
                return;
            auto edge = [&](float target, float low, float high) {
                const float inset = std::min(radius + length, (high - low) / 2);
                return std::clamp(target, low + inset, high - inset);
            };
            const float x = dir.x ? (dir.x > 0 ? b.x : a.x) : edge(anchor.x, a.x, b.x);
            const float y = dir.y ? (dir.y > 0 ? b.y : a.y) : edge(anchor.y, a.y, b.y);
            const float half = length + 1;
            draw.AddTriangleFilled(
                {x + dir.x * length, y + dir.y * length},
                {x - dir.x - dir.y * half, y - dir.y + dir.x * half},
                {x - dir.x + dir.y * half, y - dir.y - dir.x * half}, color
            );
        }

        bool DrawTooltip(std::string_view text, const TooltipOptions& options) {
            const auto [theme, s] = Detail::ThemeSelection::Current();
            const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
            const auto* vp = ImGui::GetMainViewport();
            const float margin = 4 * s;
            const ImVec2 lo{vp->WorkPos.x + margin, vp->WorkPos.y + margin};
            const ImVec2 hi{vp->WorkPos.x + vp->WorkSize.x - margin, vp->WorkPos.y + vp->WorkSize.y - margin};
            const float limit = std::max(1.f, std::min(options.maxWidth * s, hi.x - lo.x));
            const float px = std::clamp(options.padding.x * s, 0.f, limit / 3);
            const float py = std::max(0.f, options.padding.y * s);
            Detail::FontScope face(theme.mediumFont, ImGui::GetStyle().FontSizeBase * 12 / 14);
            const float line = std::ceil(ImGui::GetFontSize() * 4 / 3);
            auto keys = Detail::Keycaps(nullptr, {}, options.keys);
            float hint = keys.x > 0                 ? keys.x + 6 * s
                         : options.shortcut.empty() ? 0
                                                    : Detail::ShortcutWidth(options.shortcut) + 8 * s;
            if (hint > (limit - 2 * px) / 2) {
                hint = 0;
                keys = {};
            }
            const float wrap = std::max(1.f, limit - 2 * px - hint);
            const auto bounds = Detail::TextBlock(text, wrap, line, true);
            const float contentHeight = std::max(bounds.y, keys.y);
            const ImVec2 size{std::ceil(bounds.x + hint + 2 * px),
                              std::min(std::ceil(contentHeight + 2 * py), std::max(1.f, hi.y - lo.y))};
            const float radius = std::clamp(options.radius * s, 0.f, std::min(size.x, size.y) / 2);
            const float arrow = options.arrow ? 5 * s : 0;
            const auto [pos, dir] =
                Place(options.side, a, b, size, lo, hi, arrow + std::max(0.f, options.sideOffset * s));
            const ImVec2 end{pos.x + size.x, pos.y + size.y};
            const auto colors = options.colors.value_or(theme.tooltip);

            // Use ImGui's input-transparent tooltip layer to escape child and table clips.
            // The entire surface, including the pointer, is drawn by ImGida.
            const float bleed = arrow + 2;
            ImGui::SetNextWindowPos({pos.x - bleed, pos.y - bleed});
            ImGui::SetNextWindowSize({size.x + bleed * 2, size.y + bleed * 2});
            ImGui::SetNextWindowBgAlpha(0);
            ImGui::PushStyleVar(ImGuiStyleVar_PopupBorderSize, 0);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2{});
            const bool shown = ImGui::BeginTooltip();
            ImGui::PopStyleVar(2);
            if (shown) {
                auto& draw = *ImGui::GetWindowDrawList();
                const auto fill = ImGui::GetColorU32(colors.background);
                draw.AddRectFilled(pos, end, fill, radius);
                Arrow(draw, pos, end, {(a.x + b.x) / 2, (a.y + b.y) / 2}, dir, radius, arrow, fill);
                draw.PushClipRect(pos, end, true);
                Detail::TextBlock(
                    text, wrap, line, true, {pos.x + px, pos.y + py + (contentHeight - bounds.y) / 2},
                    ImGui::GetColorU32(colors.foreground)
                );
                if (keys.x > 0) {
                    auto tint = colors.foreground;
                    tint.w *= .2f;
                    Detail::Keycaps(
                        &draw, {end.x - px - keys.x, pos.y + (size.y - keys.y) / 2}, options.keys,
                        {.colors = ColorPair{tint, colors.foreground}}
                    );
                } else if (hint > 0) {
                    auto muted = colors.foreground;
                    muted.w *= .75f;
                    Detail::Shortcut(draw, {end.x - px, pos.y + size.y / 2}, options.shortcut, muted);
                }
                draw.PopClipRect();
                ImGui::EndTooltip();
            }
            return shown;
        }
    } // namespace

    void Detail::Label::ShowTooltip() const {
        const TooltipOptions options;
        if (!Empty() && Ready(options.delay, true))
            DrawTooltip({m_Begin, m_End}, options);
    }

    bool Tooltip(std::string_view text, const TooltipOptions& options) {
        ComponentScope componentScope(Component::Tooltip, options.style, false);
        return !text.empty() && Ready(options.delay, false) && DrawTooltip(text, options);
    }
} // namespace ImGida
