#pragma once

#include <ImGida/Icon.hpp>
#include <optional>
#include <span>
#include <string_view>

namespace ImGida {

    /// Borrowed avatar content. Supply a square crop to preserve the image proportions.
    struct AvatarSource {
        /// Fallback text to center when the texture is empty.
        std::string_view initials;

        /// Leave empty to show initials. Keep the texture alive until the renderer has drawn the frame.
        ImTextureRef image{};

        /// Normalized texture coordinates at the upper-left of the crop.
        ImVec2 uvMin{0, 0};

        /// Normalized texture coordinates at the lower-right of the crop.
        ImVec2 uvMax{1, 1};
    };

    /// Draw a circular image or fallback initials. Use a square crop to avoid stretching the image.
    ///
    /// @param initials Fallback text to center when the texture is empty.
    /// @param image Optional texture. Keep it alive until the renderer has drawn the frame.
    /// @param diameter Circle diameter in logical pixels.
    /// @param uvMin Normalized texture coordinates at the upper-left of the crop.
    /// @param uvMax Normalized texture coordinates at the lower-right of the crop.
    void Avatar(
        std::string_view initials,
        ImTextureRef image = {},
        float diameter = 32.0f,
        ImVec2 uvMin = {0, 0},
        ImVec2 uvMax = {1, 1}
    );

    /// Draw a focusable avatar that can trigger an action.
    ///
    /// @param id Stable ID for the avatar, unique in the current ImGui ID scope.
    /// @param source Image, crop and fallback text for this frame.
    /// @param diameter Circle diameter in logical pixels.
    /// @return True in the frame a pointer or keyboard action activates the control.
    [[nodiscard]] bool AvatarButton(std::string_view id, const AvatarSource& source, float diameter = 32);

    /// Overlay a status dot on the lower-right edge of the preceding Avatar or AvatarButton.
    ///
    /// @param color RGBA fill color for the dot.
    /// @param icon Optional symbol drawn in the primary button foreground color.
    void AvatarBadge(ImVec4 color, Icon icon = nullptr);

    /// Draw a row of overlapping avatars with an optional final circle.
    ///
    /// @param people Borrowed avatar sources in left-to-right order.
    /// @param additional Number of extra people to show as a positive count prefixed with +.
    /// @param diameter Circle diameter in logical pixels.
    /// @param trailingIcon Optional symbol to display in the final circle in place of the count.
    /// @param overlap Overlap in logical pixels, clamped between zero and the diameter. Defaults to a quarter
    ///     of the diameter.
    void AvatarGroup(
        std::span<const AvatarSource> people,
        int additional = 0,
        float diameter = 32,
        Icon trailingIcon = nullptr,
        std::optional<float> overlap = {}
    );

} // namespace ImGida
