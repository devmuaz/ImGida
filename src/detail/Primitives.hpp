#pragma once

#include "Control.hpp"
#include <ImGida/Composition.hpp>
#include <ImGida/Kbd.hpp>
#include <vector>

namespace ImGida::Detail {

    // Modal requests have no item from which to read the disabled state.
    bool InDisabledGroup();

    // Resolve state-specific alpha relative to the host, preserving disabled containers.
    class StateOpacity {
      public:
        explicit StateOpacity(const StateStyle& state);
        ~StateOpacity();
        StateOpacity(const StateOpacity&) = delete;
        StateOpacity& operator=(const StateOpacity&) = delete;

      private:
        bool m_Pushed = false;
    };

    float RoleSize(TextStyle role);

    inline ImFont* HeadingFont(const Theme& theme) {
        return theme.typography.heading.font ? theme.typography.heading.font : theme.mediumFont;
    }

    // Counts each push so a component can return early without leaking host style or identity.
    class Skin {
      public:
        explicit Skin(std::string_view id);
        ~Skin();
        Skin(const Skin&) = delete;
        Skin& operator=(const Skin&) = delete;
        void Color(ImGuiCol index, ImVec4 color);
        void Var(ImGuiStyleVar index, float value);
        void Var(ImGuiStyleVar index, ImVec2 value);
        void Surface();
        float Width(float logical) const;
        ThemeSelection style;

      private:
        int m_Colors = 0;
        int m_Vars = 0;
    };

    // Scope the join to this window so controls in menus and popovers keep their own corners.
    struct JoinedRow {
        inline static thread_local JoinedRow* current = nullptr;
        JoinedRow* previous = current;
        ImDrawList* window = ImGui::GetWindowDrawList();
        ImDrawFlags corners = 0;

        JoinedRow() {
            current = this;
        }

        JoinedRow(const JoinedRow&) = delete;
        JoinedRow& operator=(const JoinedRow&) = delete;

        ~JoinedRow() {
            current = previous;
        }
    };

    inline ImDrawFlags GroupCorners() {
        const auto* row = JoinedRow::current;
        return row && row->window == ImGui::GetWindowDrawList() ? row->corners : 0;
    }

    void JoinedFrame(
        ImVec2 a,
        ImVec2 b,
        float rounding,
        ImDrawFlags corners,
        ImVec4 fill,
        ImVec4 border,
        float thickness
    );
    // Measure without drawing when draw is null. Screen-space dimensions.
    ImVec2 Keycaps(
        ImDrawList* draw,
        ImVec2 pos,
        std::span<const std::string_view> keys,
        const KbdGroupOptions& options = {}
    );
    float ShortcutWidth(std::string_view text);
    // Returns the consumed width. Text and fallback modifier glyphs share a right edge.
    float Shortcut(ImDrawList& draw, ImVec2 rightCenter, std::string_view text, ImVec4 color);
    void DashedRect(ImDrawList& draw, ImVec2 a, ImVec2 b, float radius, ImU32 color, float scale);

    class FontScope {
      public:
        explicit FontScope(ImFont* font, float size = 0) {
            ImGui::PushFont(font, size);
        }

        ~FontScope() {
            ImGui::PopFont();
        }

        FontScope(const FontScope&) = delete;
        FontScope& operator=(const FontScope&) = delete;
    };

    // Dialog titles and field legends share the heading face at their own compact size.
    [[nodiscard]] inline FontScope TitleFont(const Theme& theme, const Style& style = CurrentStyle()) {
        return FontScope(
            style.font ? style.font : HeadingFont(theme), ImGui::GetStyle().FontSizeBase * 16 / 14
        );
    }

    InteractiveColors VariantColors(const Theme& theme, ButtonVariant variant);
    bool ButtonInRegion(
        std::string_view id,
        std::string_view label,
        const ButtonOptions& options,
        float room,
        bool popupOpen = false
    );
    bool InteractiveLabel(std::string_view text, ImVec4 color, bool disabled, float paddingY = 0);

    struct TextLayout {
        bool wrap = true;
        bool medium = false;
        bool tight = false;
        float rightInset = 0;
        float paddingY = 0;
    };

    void Text(std::string_view text, ImVec4 color, TextLayout layout = {});
    // Draw at the cursor without submitting an item. The caller owns the hit target.
    ImVec2 DrawTextAtCursor(std::string_view text, ImVec4 color, TextLayout layout);

    // Record the visible part of a link on each line, excluding adjacent text.
    struct TextLink {
        std::string_view label;
        std::vector<Rect> parts{};
    };

    // Measure or draw a block. Each line uses the given fraction of its spare space as a left inset.
    ImVec2 AlignedTextBlock(
        std::string_view text,
        float available,
        float lineHeight,
        bool wrap,
        ImVec2 pos,
        ImU32 color,
        float alignment,
        float underline = 0,
        TextLink* link = nullptr
    );

    // Measure a block without submitting a layout item. Supplying ink also draws it.
    inline ImVec2 TextBlock(
        std::string_view text,
        float available,
        float lineHeight,
        bool wrap,
        ImVec2 pos = {},
        ImU32 color = 0,
        bool center = false,
        float underline = 0,
        TextLink* link = nullptr
    ) {
        return AlignedTextBlock(
            text, available, lineHeight, wrap, pos, color, center ? .5f : 0.f, underline, link
        );
    }

    // Submit actions once and return their width in screen pixels. Positive room lets a
    // right-aligned group measure against the full row, independent of its current offset.
    float ActionGroup(const char* id, const Content& actions, float room);

    // Fade only the glyph vertices emitted since start, leaving adjacent icons unchanged.
    void Shimmer(ImDrawList& draw, int start, float left, float width, float scale);
    // Keep small circles as smooth as the rounded ends of their tracks on high-DPI displays.
    inline constexpr int CircleSegments = 32;
    void Pill(ImDrawList& draw, ImVec2 a, ImVec2 b, ImU32 color, float stroke = 0);
    // Center across the available width or, given a row height, vertically within the row.
    void CenterSlot(const char* key, const Content& draw, float rowHeight = 0);
    void Panel(
        std::string_view id,
        ImVec4 background,
        bool border,
        ImVec2 padding,
        const Content& body,
        float width = 0.0f,
        float rounding = 10.0f,
        float minHeight = 0.0f
    );
    bool KeyboardFocusVisible();
    void ValidationRing(ImVec2 min, ImVec2 max, float rounding, float scale, const Theme& theme);
    void FocusBorder(
        ImVec2 min,
        ImVec2 max,
        float rounding,
        ImVec4 color,
        float scale,
        ImDrawFlags corners = 0
    );
} // namespace ImGida::Detail
