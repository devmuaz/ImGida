#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/Icon.hpp>

#include <algorithm>
#include <cmath>
#include <variant>

namespace ImGida::Tests {
    void ButtonExamples(float scale) {
        Host host;
        static float diameter;
        static constexpr Icon probe = [](ImDrawList&, ImVec2, float size, ImU32) {
            diameter = size;
        };
        const Content sizes = [&] {
            ThemeScope theme(LightTheme(), scale);
            for (const auto size : {Size::ExtraSmall, Size::Compact, Size::Standard, Size::Large}) {
                ImGui::PushID(static_cast<int>(size));
                (void)Button("icon", "", {.size = size, .variant = ButtonVariant::Outline, .icon = probe});
                const auto bounds = ImGui::GetItemRectSize();
                const float side = size == Size::ExtraSmall ? 24
                                   : size == Size::Compact  ? 28
                                   : size == Size::Standard ? 32
                                                            : 36;
                Check(bounds.x == side * scale && bounds.y == bounds.x, "square button follows size");
                Check(diameter == (size == Size::ExtraSmall ? 12 : 16) * scale, "icon follows button size");
                ImGui::PopID();
            }
        };
        host.Frame(sizes);
        host.Frame(sizes);

        host.Frame([&] {
            ThemeScope theme(LightTheme(), scale);
            static float leadX, endX;
            const ButtonOptions pair{
                .icon = [](ImDrawList&, ImVec2 center, float, ImU32) { leadX = center.x; },
                .trailingIcon = [](ImDrawList&, ImVec2 center, float, ImU32) { endX = center.x; },
            };
            leadX = endX = 0;
            const float width = ButtonWidth("Sort", pair);
            Check(!leadX && !endX, "measuring a button does not paint either glyph");
            (void)Button("sort", "Sort", pair);
            Check(
                leadX > ImGui::GetItemRectMin().x && endX > leadX && endX < ImGui::GetItemRectMax().x &&
                    std::abs(width * scale - ImGui::GetItemRectSize().x) < .01f,
                "glyphs flank the label within the measured width"
            );
            leadX = endX = 0;
            auto narrow = pair;
            narrow.width = 32;
            (void)Button("compact", "Sort", narrow);
            Check(leadX > 0 && !endX, "narrow buttons drop the extra glyph first");
        });

        const Content inactive = [&] {
            ThemeScope theme(LightTheme(), scale);
            diameter = 0;
            Check(
                !Button(
                    "previous", "", {.state = ButtonState::Disabled, .icon = probe, .showDisabledIcon = false}
                ),
                "an identifiable disabled action ignores clicks"
            );
            Check(diameter == 16 * scale, "an icon button can keep its glyph when disabled");
            diameter = 0;
            (void)Button("next", "", {.state = ButtonState::Disabled, .icon = probe});
            Check(diameter == 0, "disabled buttons show the standard indicator by default");
        };
        host.Click({16 * scale, 16 * scale}, inactive);

        bool busy = false;
        ImVec2 center{}, readySize{};
        int clicks = 0;
        const Content spinner = [&] {
            ThemeScope theme(LightTheme(), scale);
            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const auto start = vertices.Size;
            clicks += Button(
                "download", "Downloading",
                {.variant = ButtonVariant::Outline,
                 .state = busy ? ButtonState::Busy : ButtonState::Ready,
                 .icon = TestIcon,
                 .iconPosition = IconPosition::Trailing}
            );
            const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
            center = {(a.x + b.x) / 2, (a.y + b.y) / 2};
            const auto size = ImGui::GetItemRectSize();
            const float width =
                ButtonWidth("Downloading", {.variant = ButtonVariant::Outline, .icon = TestIcon});
            Check(std::abs(size.x - width * scale) < .01f, "measured width includes icon and label");
            Check(ButtonWidth("Title", {.width = 150}) == 150, "measurement respects explicit width");
            if (!busy) {
                readySize = size;
                return;
            }
            Check(size.x == readySize.x && size.y == readySize.y, "busy state preserves button size");
            // The animated icon is drawn after the label, in the trailing slot.
            Check(
                vertices.Size > start && vertices.back().pos.x > center.x, "spinner stays on trailing side"
            );
        };
        host.Frame(spinner);
        busy = true;
        host.Click(center, spinner);
        Check(clicks == 0, "busy action suppresses clicks");
        busy = false;
        host.Click(center, spinner);
        Check(clicks == 1, "ready action activates once");
    }

    void ButtonCorners(const Theme& theme, float scale) {
        Host host;
        host.io.DisplaySize = {420 * scale, 460 * scale};
        host.Frame([&] {
            ThemeScope scope(theme, scale);
            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            // Compare the nearest fill point to the top left corner. This is independent of tessellation.
            const auto corner = [&](const char* id, std::variant<Radius, float> radius) {
                const int start = vertices.Size;
                (void)Button(id, "Apply", {.size = Size::Comfortable, .width = 132, .radius = radius});
                const auto size = ImGui::GetItemRectSize();
                const auto a = ImGui::GetItemRectMin();
                Check(size.x == 132 * scale && size.y == 40 * scale, "rounding preserves comfortable size");
                const auto fill = ImGui::GetColorU32(theme.accent.resting.background);
                float nearest = size.x;
                for (int i = start; i < vertices.Size; ++i) {
                    const auto& v = vertices[i];
                    if (v.col == fill)
                        nearest = std::min(nearest, (v.pos.x - a.x) + (v.pos.y - a.y));
                }
                Check(nearest < size.x, "button paints the primary surface");
                return nearest;
            };
            const float square = corner("square", Radius::None);
            const float small = corner("small", Radius::Small);
            const float normal = corner("normal", Radius::Default);
            const float large = corner("large", Radius::Large);
            const float pill = corner("pill", Radius::Full);
            Check(
                square < small && small < normal && normal < large && large < pill,
                "named radii progressively round the corners"
            );
            Check(
                std::abs(corner("negative", -5.f) - square) < .01f &&
                    std::abs(corner("oversized", 100.f) - pill) < .01f,
                "explicit radii clamp to square and pill limits"
            );
            (void)Button(
                "round", "", {.variant = ButtonVariant::Outline, .radius = Radius::Full, .icon = TestIcon}
            );
            const auto size = ImGui::GetItemRectSize();
            Check(size.x == size.y && size.y == 32 * scale, "round icon button retains a square hit target");
        });
    }
} // namespace ImGida::Tests
