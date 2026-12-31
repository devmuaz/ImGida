#include <ImGida/InputGroup.hpp>
#include <Lucide/ImGui/Check.hpp>
#include <Lucide/ImGui/Copy.hpp>
#include <Lucide/ImGui/Info.hpp>
#include <Lucide/ImGui/Star.hpp>
#include <ImGida/Popover.hpp>
#include <ImGida/Tooltip.hpp>
#include <algorithm>
#include "AddonAction.hpp"

// Fill inside the Lucide outline so toggling keeps the same silhouette.
static void FilledStar(ImDrawList& draw, ImVec2 center, float diameter, ImU32 ink) {
    constexpr ImVec2 points[] = {
        {0, -10}, {3, -4}, {10, -3}, {5.5f, 2}, {6, 9}, {0, 6}, {-6, 9}, {-5.5f, 2}, {-10, -3}, {-3, -4},
    };
    const float unit = diameter / 24;
    for (auto p : points)
        draw.PathLineTo({center.x + p.x * unit, center.y + p.y * unit});
    draw.PathFillConcave(ink);
    Lucide::ImGui::Star(draw, center, diameter, ink);
}

bool InputGroupButton(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    static std::string link = "https://www.glfw.org/", domain, query;
    static double copiedUntil = 0;
    static bool favorite = false;
    constexpr float searchWidth = 58;
    const float available = ImGui::GetContentRegionAvail().x / scale;
    const float hintWidth = std::clamp(available - searchWidth - 12, 160.f, 288.f);
    bool search = false;
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 24 * scale);
    auto muted = theme;
    muted.text = theme.mutedText;
    {
        ThemeScope scope(muted, scale);
        (void)InputGroup(
            "link", link, {.readOnly = true},
            {
                .trailing =
                    [&] {
                        const bool copied = ImGui::GetTime() < copiedUntil;
                        if (AddonAction(
                                theme, scale, "copy", copied ? Lucide::ImGui::Check : Lucide::ImGui::Copy
                            )) {
                            ImGui::SetClipboardText(link.c_str());
                            copiedUntil = ImGui::GetTime() + 1.5;
                        }
                        Tooltip(copied ? "Copied" : "Copy link");
                    },
                .trailingWidth = inlineActionSize,
                .addonInset = inlineActionInset,
            }
        );
    }

    auto compact = theme;
    compact.components[Component::Button] = {.height = inlineActionSize, .padding = Padding{4, 3}};
    auto pill = compact;
    pill.metrics.radius = 16;
    pill.neutral.hovered = theme.neutral.pressed;
    {
        ThemeScope rounded(pill, scale);
        auto circle = [](const char* id, Icon icon, bool selected) {
            return Button(
                id, "",
                {
                    .variant = selected ? ButtonVariant::Secondary : ButtonVariant::Ghost,
                    .radius = Radius::Full,
                    .icon = icon,
                }
            );
        };
        (void)InputGroup(
            "site", domain, {},
            {
                .leading =
                    [&] {
                        const bool info = circle("info", Lucide::ImGui::Info, true);
                        PopoverAtLastItem(
                            "hint", info,
                            [] {
                                PopoverHeader(
                                    "Your connection is not secure.",
                                    "You should not enter any sensitive information on this site."
                                );
                            },
                            {
                                .width = hintWidth,
                                .align = PopoverAlign::Start,
                                .alignOffset = -9,
                                .sideOffset = 11,
                                .radius = 14,
                            }
                        );
                        ImGui::SameLine(0, 7 * scale);
                        ImGui::PushFont(theme.mediumFont, 0);
                        ImGui::TextColored(theme.mutedText, "https://");
                        ImGui::PopFont();
                    },
                .trailing =
                    [&] {
                        auto star = compact;
                        star.text = theme.mutedText;
                        star.neutral.resting.foreground = ImGui::ColorConvertU32ToFloat4(
                            theme.canvas.x < .5f ? IM_COL32(81, 162, 255, 255) : IM_COL32(21, 93, 252, 255)
                        );
                        ThemeScope tint(star, scale);
                        if (circle("favorite", favorite ? FilledStar : Lucide::ImGui::Star, favorite))
                            favorite = !favorite;
                        Tooltip(favorite ? "Remove favorite" : "Add favorite");
                    },
                .trailingWidth = inlineActionSize,
                .addonInset = inlineActionInset,
            }
        );
    }
    ThemeScope small(compact, scale);
    (void)InputGroup(
        "search", query, {.placeholder = "Type to search..."},
        {
            .trailing =
                [&] {
                    search = Button(
                        "submit", "Search",
                        {
                            .variant = ButtonVariant::Secondary,
                            .width = searchWidth,
                            .radius = 6.f,
                        }
                    );
                },
            .trailingWidth = searchWidth,
            .addonInset = inlineActionInset,
        }
    );
    ImGui::PopStyleVar();
    return search;
}
