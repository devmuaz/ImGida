#include <ImGida/AlertDialog.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Modal.hpp"
#include "detail/Primitives.hpp"
#include <algorithm>

namespace ImGida {
    namespace {
        void AlertHeader(
            std::string_view title,
            std::string_view description,
            const AlertDialogOptions& options
        ) {
            const auto [t, s] = Detail::ThemeSelection::Current();
            const auto origin = ImGui::GetCursorScreenPos();
            const float room = ImGui::GetContentRegionAvail().x;
            const bool media = options.icon || options.image.GetTexID();
            const bool centered = options.size == AlertDialogSize::Small || (media && room < 200 * s);
            const float side = media ? std::min(40 * s, std::max(1.f, room)) : 0;
            auto& draw = *ImGui::GetWindowDrawList();
            if (media) {
                const ImVec2 a{origin.x + (centered ? (room - side) / 2 : 0), origin.y};
                const ImVec2 b{a.x + side, a.y + side};
                if (options.image.GetTexID()) {
                    draw.AddImageRounded(
                        options.image, a, b, {0, 0}, {1, 1}, ImGui::GetColorU32(IM_COL32_WHITE), 8 * s
                    );
                } else {
                    const auto colors = Detail::VariantColors(
                        t, options.destructive ? ButtonVariant::Destructive : ButtonVariant::Secondary
                    );
                    draw.AddRectFilled(a, b, ImGui::GetColorU32(colors.resting.background), 8 * s);
                    options.icon(
                        draw, {a.x + side / 2, a.y + side / 2}, std::min(24 * s, side),
                        ImGui::GetColorU32(colors.resting.foreground)
                    );
                }
            }

            const float inset = media ? side + 16 * s : 0;
            const float left = centered ? 0 : inset;
            const float width = std::max(1.f, room - left);
            ImVec2 pos{origin.x + left, origin.y + (centered ? inset : 0)};
            if (!title.empty()) {
                Detail::FontScope face(t.mediumFont, ImGui::GetStyle().FontSizeBase * 16 / 14);
                const float line = std::max(22 * s, ImGui::GetFontSize());
                pos.y +=
                    Detail::TextBlock(title, width, line, true, pos, ImGui::GetColorU32(t.text), centered).y;
                if (!description.empty())
                    pos.y += 8 * s;
            }
            Detail::TextLink link{options.link};
            const float line = std::max(20 * s, ImGui::GetFontSize());
            pos.y += Detail::TextBlock(
                         description, width, line, true, pos, ImGui::GetColorU32(t.mutedText), centered, 0,
                         options.onLink ? &link : nullptr
            )
                         .y;
            if (link.size.x > 0) {
                ImGui::SetCursorScreenPos(link.pos);
                const bool activated =
                    ImGui::InvisibleButton("##description-link", link.size, ImGuiButtonFlags_EnableNav);
                const bool hover = ImGui::IsItemHovered();
                if (hover)
                    ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
                const float y = link.pos.y + link.size.y - s;
                draw.AddRectFilled(
                    {link.pos.x, y - s}, {link.pos.x + link.size.x, y},
                    ImGui::GetColorU32(hover ? t.text : t.mutedText)
                );
                if (activated)
                    options.onLink();
                ImGui::SetCursorScreenPos(origin);
            }
            ImGui::Dummy({room, std::max(side, pos.y - origin.y)});
        }
    } // namespace

    DialogResult AlertDialog(
        std::string_view id,
        std::string_view title,
        std::string_view description,
        bool& open,
        const char* confirm,
        const char* cancel
    ) {
        return AlertDialog(id, title, description, open, {.confirm = confirm, .cancel = cancel});
    }

    DialogResult AlertDialog(
        std::string_view id,
        std::string_view title,
        std::string_view description,
        bool& open,
        const AlertDialogOptions& options
    ) {
        ComponentScope componentScope(Component::AlertDialog, options.style, false);
        const bool wasOpen = open;
        const bool small = options.size == AlertDialogSize::Small;
        DialogResult result = DialogResult::None;
        Detail::Modal(
            id, title, description, open,
            [&] {
                AlertHeader(title, description, options);
                const auto [t, s] = Detail::ThemeSelection::Current();
                const float room = ImGui::GetContentRegionAvail().x;
                const float gap = ImGui::GetStyle().ItemSpacing.x;
                Detail::FontScope face(t.mediumFont);
                const float natural = Detail::Label(options.cancel).Width() +
                                      Detail::Label(options.confirm).Width() +
                                      4 * t.metrics.standard.paddingX * s + gap;
                const bool split = small || natural > room;
                const float width = split ? std::max(1.f, (room - gap) / (2 * s)) : 0;
                Detail::ModalFooter(
                    [&] {
                        if (ImGui::IsWindowAppearing() &&
                            (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_NavEnableKeyboard)) {
                            ImGui::SetKeyboardFocusHere();
                            ImGui::SetNavCursorVisible(true);
                        }
                        if (Button(
                                "cancel", options.cancel, {.variant = ButtonVariant::Outline, .width = width}
                            ))
                            open = false;
                        ImGui::SameLine();
                        const auto variant =
                            options.destructive ? ButtonVariant::Destructive : ButtonVariant::Primary;
                        if (Button("confirm", options.confirm, {.variant = variant, .width = width})) {
                            result = DialogResult::Confirm;
                            open = false;
                        }
                    },
                    split ? room : natural
                );
            },
            {.width = small ? 320.f : 384.f}, Detail::ModalKind::Alert
        );
        return wasOpen && !open && result == DialogResult::None ? DialogResult::Cancel : result;
    }
} // namespace ImGida
