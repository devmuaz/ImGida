#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Attachment.hpp>
#include <ImGida/Marker.hpp>

#include <cmath>

namespace ImGida::Tests {
    void ShimmerText(float scale) {
        Host host;
        host.io.DisplaySize = {432 * scale, 400 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        const auto& theme = scale == 1.5f ? DarkTheme() : LightTheme();
        constexpr auto text = "report.pdf";
        // Sample the middle of the sweep with the same font and text in both components.
        host.io.DeltaTime = .9f;
        host.Frame([&] {
            ThemeScope scope(theme, scale);
            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const int first = vertices.Size;
            Marker(text, {.shimmer = true});
            const int count = vertices.Size - first;
            Check(count > 0, "marker emits a reference label");
            auto checkName = [&](AttachmentOptions options) {
                (void)Attachment("sample", text, {}, options);
                const int name = vertices.Size - count;
                for (int i = 0; i < count; ++i) {
                    const auto actual = vertices[name + i].col;
                    const auto expected = vertices[first + i].col;
                    if (options.shimmer) {
                        // At fractional scales the two text origins may snap half a pixel apart.
                        Check(
                            (actual & ~IM_COL32_A_MASK) == (expected & ~IM_COL32_A_MASK) &&
                                std::abs(
                                    int(actual >> IM_COL32_A_SHIFT) - int(expected >> IM_COL32_A_SHIFT)
                                ) <= 3,
                            "attachment shimmer follows the marker tint and sweep"
                        );
                    } else {
                        Check(
                            actual == ImGui::GetColorU32(theme.text),
                            "transfer state alone leaves the name static"
                        );
                    }
                }
            };
            checkName({.state = AttachmentState::Uploading, .trigger = false});
            checkName({.state = AttachmentState::Processing, .trigger = false});
            checkName({.state = AttachmentState::Uploading, .trigger = false, .shimmer = true});
            checkName({.trigger = false, .shimmer = true});
        });
    }
} // namespace ImGida::Tests
