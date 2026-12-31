#include <ImGida/InputOTP.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Icons.hpp"

#include "detail/Primitives.hpp"
#include <algorithm>
#include <array>
#include <cmath>

namespace ImGida {
    namespace {
        constexpr int maxLength = 32;

        // Use the same slot positions for painting and pointer selection, including
        // partial final groups and the numeric shorthand's single split.
        struct Layout {
            float width, cell, gap;
            int length, groupSize, gaps;

            Layout(const InputOTPOptions& opt, bool repeat, float available, float scale)
                : length(opt.length) {
                groupSize = opt.groupSize > 0 ? std::min(opt.groupSize, length) : length;
                gaps = (length - 1) / groupSize;
                if (!repeat)
                    gaps = std::min(1, gaps);
                const float slot = std::max(1.f, opt.slotSize.x);
                const float separator = std::max(0.f, opt.separatorWidth);
                const float natural = length * slot + gaps * separator;
                width = std::min(available, natural * scale);
                cell = width * slot / natural;
                gap = width * separator / natural;
            }

            float left(int i) const {
                return i * cell + std::min(i / groupSize, gaps) * gap;
            }

            int slotAt(float x) const {
                for (int i = 1; i < length; ++i)
                    if (x < (left(i - 1) + cell + left(i)) * .5f)
                        return i - 1;
                return length - 1;
            }
        };

        struct Edit {
            const Layout& layout;
            bool (*pattern)(char);
            int accepted = 0;
            int anchor = -1, target = -1;
            int cursor = 0, first = 0, last = 0;
        };

        int EditCallback(ImGuiInputTextCallbackData* data) {
            auto& edit = *static_cast<Edit*>(data->UserData);
            if (data->EventFlag == ImGuiInputTextFlags_CallbackCharFilter) {
                const auto c = data->EventChar;
                if (c < 32 || c > 126 || !edit.pattern(static_cast<char>(c)))
                    return 1;
                return ++edit.accepted > edit.layout.length;
            }
            // ImGui inserts clipboard text at the selection. Keep a complete incoming
            // code even when the user clicked a middle slot before pasting.
            const int length = edit.layout.length;
            if (data->BufTextLen > length) {
                if (edit.accepted >= length && data->CursorPos > length)
                    data->DeleteChars(0, data->CursorPos - length);
                if (data->BufTextLen > length)
                    data->DeleteChars(length, data->BufTextLen - length);
            }
            if (edit.anchor >= 0) {
                const int start = std::min(edit.anchor, edit.target);
                const int end = std::max(edit.anchor, edit.target) + 1;
                const int a = std::min(start, data->BufTextLen);
                const int b = std::min(end, data->BufTextLen);
                if (edit.target < edit.anchor)
                    data->SetSelection(b, a);
                else
                    data->SetSelection(a, b);
            }
            edit.first = std::min(data->SelectionStart, data->SelectionEnd);
            edit.last = std::max(data->SelectionStart, data->SelectionEnd);
            edit.cursor = edit.first != edit.last && data->CursorPos == edit.last
                              ? edit.last - 1
                              : std::min(data->CursorPos, edit.layout.length - 1);
            return 0;
        }

        void DrawSlots(
            const Detail::ThemeSelection& style,
            const InputOTPOptions& opt,
            const Edit& edit,
            std::string_view value
        ) {
            const auto& [theme, scale] = style;
            const auto& layout = edit.layout;
            auto& draw = *ImGui::GetWindowDrawList();
            const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
            const float cy = (a.y + b.y) / 2;
            const float radius = theme.metrics.radius * scale;
            const bool active = ImGui::IsItemActive();
            const bool invalid = opt.invalid && !opt.disabled;
            const ImU32 border = ImGui::GetColorU32(invalid ? theme.destructive : theme.inputBorder);
            const ImU32 ink = ImGui::GetColorU32(theme.text);
            const float stroke = theme.metrics.borderWidth * scale;
            ImVec2 focusMin{}, focusMax{};
            ImDrawFlags focusCorners = 0;
            for (int group = 0; group <= layout.gaps; ++group) {
                const int first = group * layout.groupSize;
                const int end = group == layout.gaps ? layout.length : first + layout.groupSize;
                const ImVec2 lo{a.x + layout.left(first), a.y};
                const ImVec2 hi{lo.x + (end - first) * layout.cell, b.y};
                if (first > 0)
                    Detail::Icons::DigitSeparator(
                        draw, {lo.x - layout.gap / 2, cy}, std::min(layout.gap, 24 * scale), ink
                    );
                draw.AddRectFilled(lo, hi, ImGui::GetColorU32(theme.inputFill), radius);
                for (int i = first; i < end; ++i) {
                    const float x = a.x + layout.left(i);
                    const float center = x + layout.cell / 2;
                    ImDrawFlags corners = 0;
                    if (i == first)
                        corners |= ImDrawFlags_RoundCornersLeft;
                    if (i == end - 1)
                        corners |= ImDrawFlags_RoundCornersRight;
                    if (!corners)
                        corners = ImDrawFlags_RoundCornersNone;
                    if (active && i >= edit.first && i < edit.last)
                        draw.AddRectFilled(
                            {x, a.y}, {x + layout.cell, b.y}, ImGui::GetColorU32(theme.neutral.hovered),
                            radius, corners
                        );
                    if (i != first)
                        draw.AddRectFilled({x - stroke, a.y}, {x, b.y}, border);
                    const bool cursor = active && i == edit.cursor;
                    if (cursor) {
                        focusMin = {x, a.y};
                        focusMax = {x + layout.cell, b.y};
                        focusCorners = corners;
                    }
                    if (i < static_cast<int>(value.size())) {
                        const char* ch = value.data() + i;
                        const auto size = ImGui::CalcTextSize(ch, ch + 1);
                        if (size.x <= layout.cell)
                            draw.AddText({center - size.x / 2, cy - size.y / 2}, ink, ch, ch + 1);
                    } else if (cursor && (!ImGui::GetIO().ConfigInputTextCursorBlink ||
                                          std::fmod(ImGui::GetTime(), 1.) < .5)) {
                        const float half = ImGui::GetFontSize() * .55f;
                        draw.AddLine({center, cy - half}, {center, cy + half}, ink, scale);
                    }
                }
                draw.AddRect(lo, hi, border, radius, 0, stroke);
            }
            if (active)
                Detail::FocusBorder(
                    focusMin, focusMax, radius, invalid ? theme.destructive : theme.inputFocusBorder, scale,
                    focusCorners
                );
        }

        bool CodeEditor(std::string_view id, std::string& value, const InputOTPOptions& opt, bool repeat) {
            if (opt.length < 1 || opt.length > maxLength)
                return false;
            Detail::Skin skin(id);
            skin.Surface();
            const float scale = skin.style.scale;
            const Layout layout(opt, repeat, skin.Width(0), scale);
            const float height = std::max(opt.slotSize.y * scale, ImGui::GetFontSize() + 6 * scale);
            const auto origin = ImGui::GetCursorScreenPos();
            Edit edit{layout, opt.pattern ? opt.pattern : OTPPattern::Digits};
            const auto& io = ImGui::GetIO();
            // InputText uses glyph positions on every click and even tiny mouse moves.
            // Override those selections in slot coordinates, including multi-clicks.
            constexpr auto button = ImGuiMouseButton_Left;
            const auto down = io.MouseClickedPos[button];
            const bool moved = io.MouseDelta.x != 0 || io.MouseDelta.y != 0;
            if ((ImGui::IsMouseClicked(button) || (ImGui::IsMouseDown(button) && moved)) &&
                down.x >= origin.x && down.x < origin.x + layout.width && down.y >= origin.y &&
                down.y < origin.y + height) {
                edit.anchor = layout.slotAt(down.x - origin.x);
                edit.target =
                    ImGui::IsMouseDragging(button) ? layout.slotAt(io.MousePos.x - origin.x) : edit.anchor;
            }

            // Allow room for one full paste before EditCallback enforces the length.
            std::array<char, 2 * maxLength + 1> buffer{};
            value.copy(buffer.data(), opt.length);
            skin.Color(ImGuiCol_Text, {});
            skin.Color(ImGuiCol_TextSelectedBg, {});
            skin.Color(ImGuiCol_InputTextCursor, {});
            skin.Color(ImGuiCol_NavCursor, {});
            skin.Color(ImGuiCol_FrameBg, {});
            skin.Var(ImGuiStyleVar_FrameBorderSize, 0);
            skin.Var(ImGuiStyleVar_FramePadding, {0, (height - ImGui::GetFontSize()) / 2});
            skin.Var(ImGuiStyleVar_DisabledAlpha, .5f);
            ImGui::SetNextItemWidth(layout.width);
            ImGui::BeginDisabled(opt.disabled);
            const bool changed = ImGui::InputText(
                "##code", buffer.data(), 2 * opt.length + 1,
                ImGuiInputTextFlags_CallbackAlways | ImGuiInputTextFlags_CallbackCharFilter |
                    ImGuiInputTextFlags_AlwaysOverwrite,
                EditCallback, &edit
            );
            if (changed)
                value = buffer.data();
            if (ImGui::IsItemVisible())
                DrawSlots(skin.style, opt, edit, value);
            ImGui::EndDisabled();
            return changed;
        }
    } // namespace

    bool InputOTP(std::string_view id, std::string& value, const InputOTPOptions& options) {
        ComponentScope componentScope(Component::InputOTP, options.style);
        return CodeEditor(id, value, options, true);
    }

    bool InputOTP(std::string_view id, std::string& value, int digits, int split, bool disabled) {
        ComponentScope componentScope(Component::InputOTP);
        return CodeEditor(id, value, {.length = digits, .groupSize = split, .disabled = disabled}, false);
    }
} // namespace ImGida
