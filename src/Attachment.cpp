#include <ImGida/Attachment.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Icons.hpp"
#include <ImGida/Spinner.hpp>
#include "detail/Primitives.hpp"

#include <algorithm>
#include <cmath>

namespace ImGida {
    namespace {
        float AttachmentWidth(const AttachmentOptions& options) {
            return options.width > 0                              ? options.width
                   : options.orientation == Orientation::Vertical ? 120.f
                                                                  : 384.f;
        }

        void ScrollStrip(
            std::span<const AttachmentEntry> entries,
            float gap,
            const Detail::ThemeSelection& style
        ) {
            const auto& [theme, scale] = style;
            const float x = ImGui::GetScrollX(), limit = ImGui::GetScrollMaxX();
            if (limit <= 0)
                return;
            const auto& io = ImGui::GetIO();
            auto* store = ImGui::GetStateStorage();
            const auto deadline = ImGui::GetID("snap"), origin = ImGui::GetID("start");
            const float now = static_cast<float>(ImGui::GetTime());
            const float due = store->GetFloat(deadline);

            // ImGui has already applied this frame's wheel delta. Save the previous
            // position at the start of the gesture and snap only after scrolling pauses.
            if (ImGui::IsWindowHovered() && (io.MouseWheelH || (io.KeyShift && io.MouseWheel))) {
                if (!due)
                    store->SetFloat(origin, store->GetFloat(ImGui::GetID("previous"), x));
                store->SetFloat(deadline, now + .14f);
            } else if (due && now >= due) {
                // Even a single wheel notch should advance to another card.
                const float start = store->GetFloat(origin);
                float target = x > start ? limit : 0;
                float offset = 0;
                for (const auto& entry : entries) {
                    if ((x > start ? offset > start + 1 : offset < start - 1) &&
                        std::abs(offset - x) < std::abs(target - x))
                        target = offset;
                    offset += AttachmentWidth(entry.options) * scale + gap;
                }
                if (x != start)
                    ImGui::SetScrollX(target);
                store->SetFloat(deadline, 0);
            }
            store->SetFloat(ImGui::GetID("previous"), x);

            auto* draw = ImGui::GetWindowDrawList();
            const auto a = ImGui::GetWindowPos(), size = ImGui::GetWindowSize();
            const ImVec2 b{a.x + size.x, a.y + size.y};
            const float fade = std::min(40 * scale, size.x / 4);
            const ImU32 solid = ImGui::GetColorU32(theme.canvas), clear = solid & ~IM_COL32_A_MASK;
            if (x > 0)
                draw->AddRectFilledMultiColor(a, {a.x + fade, b.y}, solid, clear, clear, solid);
            if (x < limit)
                draw->AddRectFilledMultiColor({b.x - fade, a.y}, b, clear, solid, solid, clear);
        }
    } // namespace

    AttachmentAction Attachment(
        std::string_view id,
        std::string_view filename,
        std::string_view description,
        const AttachmentOptions& opt
    ) {
        ComponentScope componentScope(Component::Attachment, opt.style);
        Detail::Skin skin(id);
        const auto& [t, s] = skin.style;
        const bool vertical = opt.orientation == Orientation::Vertical;
        const bool xs = !vertical && opt.size == Size::ExtraSmall;
        const bool small = !vertical && opt.size == Size::Compact;
        const bool error = opt.state == AttachmentState::Error;
        const bool transfer =
            opt.state == AttachmentState::Uploading || opt.state == AttachmentState::Processing;
        const float pad = (xs ? 5 : small ? 7 : 9) * s, gap = (xs ? 6 : 8) * s;
        const float w = skin.Width(AttachmentWidth(opt));
        const float media = vertical ? std::max(s, w - 2 * pad) : (xs ? 28 : small ? 32 : 40) * s;
        const float h = 2 * pad + media + (vertical ? gap + 36 * s : 0);
        const ImVec2 a = ImGui::GetCursorScreenPos(), b{a.x + w, a.y + h};
        const bool retry = error && opt.retryable;
        const int actions = opt.removable + opt.copyable + retry;
        const float actionSize = 24 * s;
        const float actionX = std::max(a.x, b.x - pad - (vertical ? 4 * s : 0) - actionSize * actions);
        const float actionY = vertical ? a.y + pad + 4 * s : a.y + (h - actionSize) / 2;

        ImGui::BeginGroup();
        AttachmentAction result = AttachmentAction::None;
        if (opt.trigger) {
            // The action buttons are submitted later, inside the card's open target.
            if (actions)
                ImGui::SetNextItemAllowOverlap();
            if (ImGui::InvisibleButton("open", {w, h}, ImGuiButtonFlags_EnableNav))
                result = AttachmentAction::Open;
        } else {
            ImGui::Dummy({w, h});
        }

        auto& draw = *ImGui::GetWindowDrawList();
        const float radius = (xs ? 14 : small ? 16 : 18) * s;
        const bool hovered = opt.trigger && ImGui::IsItemHovered();
        draw.AddRectFilled(
            a, b, ImGui::GetColorU32(hovered ? t.neutral.resting.background : t.surface), radius
        );
        auto errorColor = [&](float opacity) {
            auto color = t.destructive;
            color.w *= opacity;
            return ImGui::GetColorU32(color);
        };
        const ImU32 border = error ? errorColor(.4f) : ImGui::GetColorU32(t.border);
        if (opt.state == AttachmentState::Idle)
            Detail::DashedRect(draw, a, b, radius, border, s);
        else
            draw.AddRect(a, b, border, radius, 0, s);
        if (opt.trigger && ImGui::IsItemFocused() && ImGui::GetIO().NavVisible)
            draw.AddRect(a, b, ImGui::GetColorU32(t.focus), radius, 0, 2 * s);

        const ImVec2 m{a.x + pad, a.y + pad}, n{m.x + media, m.y + media};
        const ImVec2 center{m.x + media / 2, m.y + media / 2};
        draw.PushClipRect(a, b, true);
        if (opt.image.GetTexID())
            draw.AddImageRounded(opt.image, m, n, {0, 0}, {1, 1}, IM_COL32_WHITE, 10 * s);
        else
            draw.AddRectFilled(
                m, n,
                error ? errorColor(t.destructiveOpacity) : ImGui::GetColorU32(t.neutral.resting.background),
                10 * s
            );
        if (transfer || !opt.image.GetTexID()) {
            const Icon icon = opt.icon ? opt.icon : transfer ? SpinnerIcon : Detail::Icons::File;
            const auto ink = error ? t.destructive : transfer ? t.mutedText : t.text;
            icon(draw, center, (vertical ? 24 : xs ? 14 : 16) * s, ImGui::GetColorU32(ink));
        }

        const float left = vertical ? m.x + 4 * s : n.x + gap;
        const float right = vertical ? n.x - 4 * s : actionX - (actions ? 4 * s : 0);
        const float available = std::max(0.f, right - left);
        const ImVec4 clip{left, a.y, left + available, b.y};
        const float mid = vertical ? n.y + gap + 18 * s : a.y + h / 2;
        const float lineGap = (small ? 16 : 19) * s;
        const float base = ImGui::GetStyle().FontSizeBase;
        {
            Detail::FontScope face(t.mediumFont, (small || xs) ? base * 12 / 14 : 0.f);
            const auto name = Detail::Label(filename).Fit(available);
            const float y = mid - (description.empty() ? 0 : lineGap / 2) - ImGui::GetFontSize() / 2;
            const int start = draw.VtxBuffer.Size;
            name.Draw({left, std::round(y)}, clip, ImGui::GetColorU32(opt.shimmer ? t.mutedText : t.text));
            if (opt.shimmer)
                Detail::Shimmer(draw, start, left, name.width, s);
        }
        if (!description.empty()) {
            Detail::FontScope face(nullptr, base * 12 / 14);
            const float y = mid + lineGap / 2 - ImGui::GetFontSize() / 2;
            Detail::Label(description)
                .Fit(available)
                .Draw({left, std::round(y)}, clip, ImGui::GetColorU32(error ? t.destructive : t.mutedText));
        }
        draw.PopClipRect();

        float x = actionX;
        auto action = [&](const char* name, Icon icon, AttachmentAction value) {
            ImGui::SetCursorScreenPos({x, actionY});
            if (Button(
                    name, "",
                    {.size = Size::ExtraSmall, .variant = ButtonVariant::Ghost, .width = 24, .icon = icon}
                ))
                result = value;
            x += actionSize;
        };
        if (opt.copyable)
            action("copy", Detail::Icons::Copy, AttachmentAction::Copy);
        if (retry)
            action("retry", Detail::Icons::Retry, AttachmentAction::Retry);
        if (opt.removable)
            action("remove", Detail::Icons::Remove, AttachmentAction::Remove);
        ImGui::EndGroup();
        return result;
    }

    AttachmentEvent AttachmentGroup(std::string_view id, std::span<const AttachmentEntry> entries) {
        ComponentScope componentScope(Component::Attachment);
        if (entries.empty())
            return {};
        Detail::Skin skin(id);
        const float scale = skin.style.scale;
        const float gap = 12 * scale;
        float width = gap * (entries.size() - 1);
        for (const auto& entry : entries)
            width += AttachmentWidth(entry.options) * scale;
        ImGui::SetNextWindowContentSize({width, 0});
        skin.Var(ImGuiStyleVar_WindowPadding, {0, 0});
        AttachmentEvent event;
        if (ImGui::BeginChild(
                "files", {skin.Width(0), 0},
                ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysAutoResize | ImGuiChildFlags_NavFlattened,
                ImGuiWindowFlags_HorizontalScrollbar | ImGuiWindowFlags_NoScrollbar |
                    ImGuiWindowFlags_NoBackground
            )) {
            for (std::size_t i = 0; i < entries.size(); ++i) {
                if (i)
                    ImGui::SameLine(0, gap);
                const auto& entry = entries[i];
                auto action = Attachment(entry.id, entry.filename, entry.description, entry.options);
                if (action != AttachmentAction::None)
                    event = {static_cast<int>(i), action};
            }
            ScrollStrip(entries, gap, skin.style);
        }
        ImGui::EndChild();
        return event;
    }
} // namespace ImGida
