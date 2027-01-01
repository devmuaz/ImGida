#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Separator.hpp>

namespace ImGida::Tests {
    void SeparatorLayout(const Theme& theme, float scale) {
        Host host;
        host.Frame([&] {
            ThemeScope scope(theme, scale);
            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            int first = vertices.Size;
            auto check = [&](float width, float height) {
                const auto size = ImGui::GetItemRectSize();
                Check(size.x == width && size.y == height, "separator uses the expected layout bounds");
                Check(
                    ImGui::GetItemID() == 0 && !ImGui::IsItemFocused(), "separator has no navigation target"
                );
                // Fractional edges can add transparent anti-aliasing vertices after the fill.
                bool painted = false;
                for (; first < vertices.Size; ++first) {
                    const auto color = vertices[first].col;
                    if (color & IM_COL32_A_MASK) {
                        Check(
                            color == ImGui::GetColorU32(theme.border),
                            "separator uses the active border color"
                        );
                        painted = true;
                    }
                }
                Check(painted, "separator paints the rule");
            };
            ImGui::Indent(16 * scale);
            const float available = ImGui::GetContentRegionAvail().x;
            Separator();
            check(available, scale);
            ImGui::Unindent(16 * scale);
            Separator(Orientation::Horizontal, 120);
            check(120 * scale, scale);
            Separator(Orientation::Vertical);
            check(scale, ImGui::GetTextLineHeight());
            for (float height : {20.f, 40.f}) {
                ImGui::SameLine();
                Separator(Orientation::Vertical, height);
                check(scale, height * scale);
            }
        });
    }
} // namespace ImGida::Tests
