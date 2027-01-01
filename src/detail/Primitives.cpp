#include "Primitives.hpp"
#include "Icons.hpp"
#include <algorithm>
#include <cmath>
#include <numbers>

namespace ImGida::Detail {
    Skin::Skin(std::string_view id) : style(ThemeSelection::Current()) {
        const char* start = id.empty() ? "" : id.data();
        ImGui::PushID(start, start + id.size());
    }

    Skin::~Skin() {
        ImGui::PopStyleColor(m_Colors);
        ImGui::PopStyleVar(m_Vars);
        ImGui::PopID();
    }

    void Skin::Color(ImGuiCol index, ImVec4 value) {
        ImGui::PushStyleColor(index, value);
        ++m_Colors;
    }

    void Skin::Var(ImGuiStyleVar index, float value) {
        ImGui::PushStyleVar(index, value);
        ++m_Vars;
    }

    void Skin::Var(ImGuiStyleVar index, ImVec2 value) {
        ImGui::PushStyleVar(index, value);
        ++m_Vars;
    }

    void Skin::Surface() {
        const auto& [t, s] = style;
        Color(ImGuiCol_Text, t.text);
        Color(ImGuiCol_TextDisabled, t.mutedText);
        Color(ImGuiCol_Border, t.inputBorder);
        Color(ImGuiCol_BorderShadow, {});
        Color(ImGuiCol_PopupBg, t.surface);
        Color(ImGuiCol_FrameBg, t.inputFill);
        Color(ImGuiCol_FrameBgHovered, t.neutral.resting.background);
        Color(ImGuiCol_FrameBgActive, t.inputFill);
        Color(ImGuiCol_Header, t.neutral.resting.background);
        Color(ImGuiCol_HeaderHovered, t.neutral.hovered);
        Color(ImGuiCol_HeaderActive, t.neutral.pressed);
        Color(ImGuiCol_Button, t.surface);
        Color(ImGuiCol_ButtonHovered, t.neutral.hovered);
        Color(ImGuiCol_ButtonActive, t.neutral.pressed);
        Color(ImGuiCol_CheckMark, t.text);
        Color(ImGuiCol_NavCursor, t.focus);
        Color(ImGuiCol_Separator, t.border);
        Var(ImGuiStyleVar_FrameBorderSize, t.metrics.borderWidth * s);
        Var(ImGuiStyleVar_FrameRounding, t.metrics.radius * s);
        Var(ImGuiStyleVar_PopupRounding, t.metrics.popupRadius * s);
        Var(ImGuiStyleVar_PopupBorderSize, t.metrics.borderWidth * s);
        const auto& control = t.ControlDimensions();
        Var(ImGuiStyleVar_FramePadding,
            {control.paddingX * s,
             std::max(
                 t.metrics.fieldPaddingY * s, (std::ceil(control.height * s) - ImGui::GetFontSize()) / 2
             )});
    }

    float Skin::Width(float logical) const {
        logical = CurrentStyle().width.value_or(logical);
        const float room = std::max(1.0f, ImGui::GetContentRegionAvail().x);
        return logical > 0 ? std::min(room, logical * style.scale) : room;
    }

    InteractiveColors VariantColors(const Theme& theme, ButtonVariant variant) {
        switch (variant) {
        case ButtonVariant::Primary:
            return theme.accent;
        case ButtonVariant::Secondary:
            return theme.neutral;
        case ButtonVariant::Destructive: {
            auto fill = [&](float additional) {
                ImVec4 tint = theme.destructive;
                tint.w = std::clamp(theme.destructiveOpacity + additional, 0.f, 1.f);
                return tint;
            };
            return {{fill(0), theme.destructive}, fill(.1f), fill(.2f)};
        }
        case ButtonVariant::Link:
            return {{{}, theme.text}, {}, {}};
        case ButtonVariant::Ghost:
        case ButtonVariant::Outline:
            return {{variant == ButtonVariant::Outline ? theme.inputFill : Color{}, theme.text},
                    theme.neutral.resting.background,
                    theme.neutral.hovered};
        }
        return theme.neutral;
    }

    void Text(std::string_view text, ImVec4 color, TextLayout layout) {
        if (!text.empty())
            ImGui::Dummy(DrawTextAtCursor(text, color, layout));
    }

    ImVec2 DrawTextAtCursor(std::string_view text, ImVec4 color, TextLayout layout) {
        const auto [theme, scale] = ThemeSelection::Current();
        FontScope face(layout.medium ? theme.mediumFont : nullptr);
        const float size = ImGui::GetFontSize(), lineHeight = std::round(size * 20 / 14);
        const float available = std::max(1.f, ImGui::GetContentRegionAvail().x - layout.rightInset);
        // Tight labels trim the outer padding but keep space between wrapped lines.
        const float trim = layout.tight ? lineHeight - size : 0.f;
        auto pos = ImGui::GetCursorScreenPos();
        pos.y += layout.paddingY - trim * .5f;
        auto bounds = TextBlock(text, available, lineHeight, layout.wrap, pos, ImGui::GetColorU32(color));
        bounds.y += 2 * layout.paddingY - trim;
        return bounds;
    }

    void Shimmer(ImDrawList& draw, int start, float left, float width, float scale) {
        if (!CurrentTheme().motion.enabled)
            return;
        const float band = 60 * scale;
        const float phase = static_cast<float>(std::fmod(ImGui::GetTime(), 1.8) / 1.8);
        const float center = left - band + (width + 2 * band) * phase;
        for (int i = start; i < draw.VtxBuffer.Size; ++i) {
            auto& vertex = draw.VtxBuffer[i];
            const float distance = std::min(1.f, std::abs(vertex.pos.x - center) / band);
            const auto alpha = (vertex.col & IM_COL32_A_MASK) >> IM_COL32_A_SHIFT;
            const auto faded = static_cast<ImU32>(alpha * (.28f + .72f * distance));
            vertex.col = (vertex.col & ~IM_COL32_A_MASK) | (faded << IM_COL32_A_SHIFT);
        }
    }

    ImVec2 AlignedTextBlock(
        std::string_view text,
        float available,
        float lineHeight,
        bool wrap,
        ImVec2 pos,
        ImU32 color,
        float alignment,
        float underline,
        TextLink* link
    ) {
        if (text.empty() || available <= 0)
            return {};
        auto* font = ImGui::GetFont();
        auto* draw = ImGui::GetWindowDrawList();
        const float size = ImGui::GetFontSize();
        const char* line = text.data();
        const char* end = line + text.size();
        const auto match = link && !link->label.empty() ? text.find(link->label) : std::string_view::npos;
        const char* linkStart = match == std::string_view::npos ? end : line + match;
        const char* linkEnd = linkStart == end ? end : linkStart + link->label.size();
        float height = 0, width = 0;
        const char* paragraph = std::find(line, end, '\n');
        while (line < end) {
            const char* stop =
                wrap ? font->CalcWordWrapPosition(size, line, paragraph, available) : paragraph;
            stop = std::min(stop, paragraph);

            // Even when the first glyph is wider than the line, advance by a whole UTF-8 code point.
            while (stop < paragraph && (static_cast<unsigned char>(*stop) & 0xc0) == 0x80)
                ++stop;
            if (stop == line && stop < paragraph) {
                ++stop;
                while (stop < paragraph && (static_cast<unsigned char>(*stop) & 0xc0) == 0x80)
                    ++stop;
            }

            const float lineWidth = ImGui::CalcTextSize(line, stop).x;
            if (color) {
                const float offset = std::max(0.f, available - lineWidth) * alignment;
                draw->AddText({pos.x + offset, pos.y + height + (lineHeight - size) / 2}, color, line, stop);
                if (link && stop > linkStart && line < linkEnd) {
                    const char* start = std::max(line, linkStart);
                    const float x = pos.x + offset + ImGui::CalcTextSize(line, start).x;
                    const float y = pos.y + height;
                    const float w = ImGui::CalcTextSize(start, std::min(stop, linkEnd)).x;
                    if (w > 0)
                        link->parts.push_back({{x, y}, {x + w, y + lineHeight}});
                }
                if (underline > 0 && lineWidth > 0) {
                    const float y = pos.y + height + lineHeight;
                    draw->AddRectFilled(
                        {pos.x + offset, y - 2 * underline}, {pos.x + offset + lineWidth, y - underline},
                        color
                    );
                }
            }

            width = std::max(width, lineWidth);
            height += lineHeight;
            line = stop;
            if (line < end && *line == '\n') {
                ++line;
                paragraph = std::find(line, end, '\n');
            } else
                while (line < end && (*line == ' ' || *line == '\t'))
                    ++line;
        }
        return {std::min(available, width), height};
    }

    // AddRectFilled clamps the radius below half the height, leaving flat ends on small pills.
    void Pill(ImDrawList& draw, ImVec2 a, ImVec2 b, ImU32 color, float stroke) {
        if (!(color & IM_COL32_A_MASK))
            return;
        const float radius = (b.y - a.y) * 0.5f;
        if (b.x - a.x == 2 * radius) {
            const ImVec2 center{a.x + radius, a.y + radius};
            if (stroke > 0)
                draw.AddCircle(center, radius - stroke * .5f + .5f, color, CircleSegments, stroke);
            else
                draw.AddCircleFilled(center, radius, color, CircleSegments);
            return;
        }
        if (b.x - a.x < 2 * radius) {
            if (stroke > 0)
                draw.AddRect(a, b, color, radius, 0, stroke);
            else
                draw.AddRectFilled(a, b, color, radius);
            return;
        }
        constexpr float halfPi = std::numbers::pi_v<float> * 0.5f;
        const float r = radius - stroke * 0.5f;
        draw.PathArcTo({b.x - radius, a.y + radius}, r, -halfPi, halfPi, CircleSegments / 2);
        draw.PathArcTo({a.x + radius, a.y + radius}, r, halfPi, 3 * halfPi, CircleSegments / 2);
        if (stroke > 0)
            draw.PathStroke(color, ImDrawFlags_Closed, stroke);
        else
            draw.PathFillConvex(color);
    }

    float ActionGroup(const char* id, const Content& actions, float room) {
        // A right-aligned callback must still have the whole row to measure against.
        // Otherwise a longer label is clipped to the previous width on every frame.
        ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2{});
        const bool table = room > 0 && ImGui::BeginTable(
                                           id, 1,
                                           ImGuiTableFlags_NoPadOuterX | ImGuiTableFlags_NoSavedSettings |
                                               ImGuiTableFlags_SizingStretchSame,
                                           {std::max(1.f, room), 0}
                                       );
        if (table)
            ImGui::TableNextColumn();
        ImGui::PopStyleVar();
        ImGui::BeginGroup();
        if (actions)
            actions();
        ImGui::EndGroup();
        const float width = ImGui::GetItemRectSize().x;
        if (table)
            ImGui::EndTable();
        return width;
    }

    void CenterSlot(const char* key, const Content& draw, float rowHeight) {
        if (!draw)
            return;
        // A slot can contain actions. Measure once per frame and reuse the previous extent.
        auto* storage = ImGui::GetStateStorage();
        const ImGuiID id = ImGui::GetID(key);
        const bool vertical = rowHeight > 0;
        const float space = vertical ? rowHeight : ImGui::GetContentRegionAvail().x;
        const float last = storage->GetFloat(id, vertical ? ImGui::GetFontSize() : space);
        const float offset = std::max(0.f, (space - last) / 2);
        // ImGui snaps subsequent lines to pixels. Snap the first line too so the
        // measured height can't vary with the previous frame's fractional offset.
        if (vertical)
            ImGui::SetCursorPosY(std::round(ImGui::GetCursorPosY() + offset));
        else
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + offset);
        ImGui::BeginGroup();
        draw();
        ImGui::EndGroup();
        const auto size = ImGui::GetItemRectSize();
        storage->SetFloat(id, vertical ? size.y : size.x);
    }

    void Panel(
        std::string_view id,
        ImVec4 background,
        bool border,
        ImVec2 padding,
        const Content& body,
        float width,
        float rounding,
        float minHeight
    ) {
        Skin skin(id);
        const auto& [t, s] = skin.style;
        skin.Color(ImGuiCol_ChildBg, background);
        skin.Color(ImGuiCol_Text, t.text);
        skin.Color(ImGuiCol_Border, t.border);
        skin.Var(ImGuiStyleVar_ChildRounding, rounding * s);
        skin.Var(ImGuiStyleVar_ChildBorderSize, s);
        skin.Var(ImGuiStyleVar_WindowPadding, {padding.x * s, padding.y * s});
        auto flags = ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysUseWindowPadding |
                     ImGuiChildFlags_NavFlattened | ImGuiChildFlags_AlwaysAutoResize;
        if (border)
            flags |= ImGuiChildFlags_Borders;
        const float available = skin.Width(width);
        ImGuiID heightKey = 0;
        ImGuiWindowFlags windowFlags = 0;
        if (minHeight > 0) {
            // Auto-resize uses the previous frame's wrapped content. When a parent
            // scrollbar disappears, don't let the narrower measurement bring it back
            // before the body has had a frame to reflow at the wider width.
            auto& state = *ImGui::GetStateStorage();
            const auto widthKey = ImGui::GetID("panel-width");
            heightKey = ImGui::GetID("panel-height");
            const bool wider = available > state.GetFloat(widthKey, available);
            state.SetFloat(widthKey, available);
            const float minimum = minHeight * s;
            const float limit = wider ? std::max(minimum, state.GetFloat(heightKey)) : FLT_MAX;
            ImGui::SetNextWindowSizeConstraints({0, minimum}, {FLT_MAX, limit});
            windowFlags |= ImGuiWindowFlags_NoScrollbar;
        }
        if (ImGui::BeginChild("##panel", {available, 0}, flags, windowFlags) && body)
            body();
        ImGui::EndChild();
        if (minHeight > 0)
            ImGui::GetStateStorage()->SetFloat(heightKey, ImGui::GetItemRectSize().y);
    }

    bool KeyboardFocusVisible() {
        return ImGui::IsItemFocused() && ImGui::GetIO().NavVisible &&
               !(ImGui::GetItemFlags() & ImGuiItemFlags_Disabled);
    }

    void JoinedFrame(
        ImVec2 a,
        ImVec2 b,
        float rounding,
        ImDrawFlags corners,
        ImVec4 fill,
        ImVec4 border,
        float thickness
    ) {
        auto* draw = ImGui::GetWindowDrawList();
        draw->AddRectFilled(a, b, ImGui::GetColorU32(fill), rounding, corners);
        if (thickness <= 0)
            return;
        // The preceding control already owns the seam, including its focused border.
        draw->PushClipRect(a, b, true);
        if (corners != ImDrawFlags_RoundCornersLeft)
            a.x -= thickness;
        draw->AddRect(a, b, ImGui::GetColorU32(border), rounding, corners, thickness);
        draw->PopClipRect();
    }

    void ValidationRing(ImVec2 min, ImVec2 max, float rounding, float scale, const Theme& theme) {
        const float thickness = 3 * scale;
        const float spread = (thickness + 1) * 0.5f;
        ImVec4 ring = theme.destructive;
        ring.w *= std::clamp(2 * theme.destructiveOpacity, 0.f, 1.f);
        ImGui::GetWindowDrawList()->AddRect(
            {min.x - spread, min.y - spread}, {max.x + spread, max.y + spread}, ImGui::GetColorU32(ring),
            rounding + thickness * 0.5f, 0, thickness
        );
    }

    void FocusBorder(ImVec2 a, ImVec2 b, float rounding, ImVec4 color, float s, ImDrawFlags corners) {
        // AddRect already places the stroke center half a pixel inside the bounds.
        const float thickness = 1.5f * s;
        const float inset = std::max(0.f, (thickness - 1.f) * .5f);
        ImGui::GetWindowDrawList()->AddRect(
            {a.x + inset, a.y + inset}, {b.x - inset, b.y - inset}, ImGui::GetColorU32(color),
            std::max(0.f, rounding - inset), corners, thickness
        );
    }

    static float LayoutShortcut(ImDrawList* draw, ImVec2 rightCenter, std::string_view text, ImVec4 color) {
        FontScope small(nullptr, ImGui::GetStyle().FontSizeBase * 12 / 14);
        float size = ImGui::GetFontSize(), x = rightCenter.x;
        const ImU32 ink = ImGui::GetColorU32(color);

        // Work back from the right edge. The width pass (draw == nullptr) must reserve
        // the same space for missing glyphs as the hand-drawn symbols below.
        while (!text.empty()) {
            auto end = text.size(), start = end - 1;
            while (start > 0 && (static_cast<unsigned char>(text[start]) & 0xc0) == 0x80)
                --start;
            auto glyph = text.substr(start);
            text = text.substr(0, start);
            x -= size * .1f; // Base shortcut tracking, including the trailing letter space.

            bool cmd = glyph == "⌘", shift = glyph == "⇧";
            if (glyph == "⌫" && !ImGui::GetFont()->IsGlyphInFont(0x232b)) {
                x -= size;
                if (draw)
                    Icons::BackspaceKey(*draw, {x + size / 2, rightCenter.y}, size, ink);
            } else if ((cmd || shift) && !ImGui::GetFont()->IsGlyphInFont(cmd ? 0x2318 : 0x21e7)) {
                x -= size;
                float cx = x + size / 2, cy = rightCenter.y, r = size * .14f;
                if (!draw)
                    continue;
                if (cmd) {
                    constexpr float pi = 3.141592654f;
                    float k = size * .135f, loop = size * .115f, offset = k + loop;
                    draw->PathArcTo({cx + offset, cy - offset}, loop, pi, 2.5f * pi, 10);
                    draw->PathArcTo({cx - offset, cy - offset}, loop, .5f * pi, 2 * pi, 10);
                    draw->PathArcTo({cx - offset, cy + offset}, loop, 0, 1.5f * pi, 10);
                    draw->PathArcTo({cx + offset, cy + offset}, loop, 1.5f * pi, 3 * pi, 10);
                    draw->PathStroke(ink, ImDrawFlags_Closed, size * .082f);
                } else {
                    ImVec2 pts[] = {{cx, cy - 3 * r},
                                    {cx + 3 * r, cy},
                                    {cx + 1.5f * r, cy},
                                    {cx + 1.5f * r, cy + 2.7f * r},
                                    {cx - 1.5f * r, cy + 2.7f * r},
                                    {cx - 1.5f * r, cy},
                                    {cx - 3 * r, cy}};
                    draw->AddPolyline(pts, 7, ink, ImDrawFlags_Closed, size * .085f);
                }
            } else {
                x -= ImGui::CalcTextSize(glyph.data(), glyph.data() + glyph.size()).x;
                if (draw)
                    draw->AddText(
                        {x, rightCenter.y - size / 2}, ink, glyph.data(), glyph.data() + glyph.size()
                    );
            }
        }
        return rightCenter.x - x;
    }

    float ShortcutWidth(std::string_view text) {
        return LayoutShortcut(nullptr, {}, text, {});
    }

    float Shortcut(ImDrawList& draw, ImVec2 rightCenter, std::string_view text, ImVec4 color) {
        return LayoutShortcut(&draw, rightCenter, text, color);
    }

    void DashedRect(ImDrawList& draw, ImVec2 a, ImVec2 b, float radius, ImU32 color, float s) {
        constexpr float halfPi = 1.570796327f;
        float r = std::clamp(radius, 0.f, std::max(0.f, std::min(b.x - a.x, b.y - a.y) / 2));
        const ImVec2 centers[] = {
            {b.x - r, a.y + r}, {b.x - r, b.y - r}, {a.x + r, b.y - r}, {a.x + r, a.y + r}};

        // Carry the unfinished dash or gap into the next segment so the pattern continues around corners.
        ImVec2 last{a.x + r, a.y};
        float remaining = 3 * s;
        bool ink = true;
        auto segment = [&](ImVec2 end) {
            ImVec2 delta{end.x - last.x, end.y - last.y};
            float length = std::hypot(delta.x, delta.y);
            float offset = 0;
            while (offset < length) {
                float step = std::min(remaining, length - offset);
                if (ink)
                    draw.AddLine(
                        {last.x + delta.x * (offset / length), last.y + delta.y * (offset / length)},
                        {last.x + delta.x * ((offset + step) / length),
                         last.y + delta.y * ((offset + step) / length)},
                        color, s
                    );
                offset += step;
                remaining -= step;
                if (remaining < .01f * s) {
                    ink = !ink;
                    remaining = 3 * s;
                }
            }
            last = end;
        };

        // The first point of each arc also ends the preceding straight edge.
        for (int corner = 0; corner < 4; ++corner) {
            for (int step = 0; step <= 8; ++step) {
                float angle = (corner - 1 + step / 8.f) * halfPi;
                segment({centers[corner].x + r * std::cos(angle), centers[corner].y + r * std::sin(angle)});
            }
        }
    }
} // namespace ImGida::Detail
