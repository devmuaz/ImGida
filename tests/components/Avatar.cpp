#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Avatar.hpp>

#include <cmath>

namespace ImGida::Tests {
    void AvatarInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {380 * scale, 360 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        const auto& theme = scale == 1.5f ? DarkTheme() : LightTheme();
        const ImTextureRef image(static_cast<ImTextureID>(42));
        const AvatarSource people[] = {{"CN", image}, {"ML"}, {"ER"}};
        ImVec2 center{};
        int presses = 0;
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const int first = vertices.Size;
            Avatar("CN", image, 24, {.25f, .125f}, {.75f, .625f});
            const auto size = ImGui::GetItemRectSize();
            Check(size.x == 24 * scale && size.x == size.y, "avatar has a square footprint");
            Check(vertices.Size > first, "image avatar submits geometry");
            for (int i = first; i < vertices.Size; ++i) {
                const auto uv = vertices[i].uv;
                Check(
                    uv.x >= .25f && uv.x <= .75f && uv.y >= .125f && uv.y <= .625f,
                    "avatar texture stays inside the supplied crop"
                );
            }
            const int blankStart = vertices.Size;
            Avatar("", {}, 32);
            const int blankEnd = vertices.Size;
            Avatar("ML", {}, 32);
            Check(
                vertices.Size - blankEnd > blankEnd - blankStart, "missing texture draws fallback initials"
            );
            const auto bottom = ImGui::GetItemRectMax();
            const int badgeStart = vertices.Size;
            AvatarBadge(theme.accent.resting.background, TestIcon);
            Check(
                vertices.Size > badgeStart && ImGui::GetItemRectMax().x == bottom.x &&
                    ImGui::GetItemRectMax().y == bottom.y,
                "badge preserves the avatar rectangle"
            );
            for (int i = badgeStart; i < vertices.Size; ++i) {
                const auto p = vertices[i].pos;
                Check(
                    std::hypot(p.x - bottom.x + 5 * scale, p.y - bottom.y + 5 * scale) <= 7 * scale + 1,
                    "badge stays centered on the lower right"
                );
            }
            AvatarGroup(people);
            Check(ImGui::GetItemRectSize().x == 80 * scale, "group overlaps by one quarter of each avatar");
            AvatarGroup(people, 3);
            Check(ImGui::GetItemRectSize().x == 104 * scale, "overflow count adds one circle");
            AvatarGroup(people, 3, 40, TestIcon);
            Check(
                ImGui::GetItemRectSize().x == 130 * scale && ImGui::GetItemRectSize().y == 40 * scale,
                "trailing icon replaces the count and scales with the group"
            );
            AvatarGroup(people, 0, 48, nullptr, 8);
            Check(ImGui::GetItemRectSize().x == 128 * scale, "explicit avatar overlap uses logical pixels");
            if (AvatarButton("account", people[0]))
                ++presses;
            const auto start = ImGui::GetItemRectMin();
            center = {start.x + 16 * scale, start.y + 16 * scale};
        };
        host.Frame(body);
        host.Frame(body);
        host.Click(center, body);
        Check(presses == 1, "avatar button activates once on click");
        host.Key(ImGuiKey_Tab, body);
        host.Key(ImGuiKey_Space, body);
        Check(presses == 2, "avatar trigger accepts keyboard activation");
    }
} // namespace ImGida::Tests
