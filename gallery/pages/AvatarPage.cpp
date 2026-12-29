#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::AvatarOverview},
            {"Basic", "Show an image with initials as a fallback.", Samples::AvatarBasic},
            {"Badge", "Place a status dot at the bottom right of the avatar.", Samples::AvatarBadgeDemo},
            {"Badge with Icon", "Pass an icon to AvatarBadge to draw it inside the badge.",
             Samples::AvatarBadgeWithIcon},
            {"Avatar Group", "Use AvatarGroup to overlap a row of avatars.", Samples::AvatarGroupDemo},
            {"Avatar Group Count", "Show how many more people belong to the group.",
             Samples::AvatarGroupCount},
            {"Avatar Group with Icon", "Use a plus icon in the final circle.", Samples::AvatarGroupWithIcon},
            {"Sizes", "Set the diameter in logical pixels. These avatars use 24, 32 and 40.",
             Samples::AvatarSizes},
            {"Dropdown", "Use AvatarButton to open the account menu.", Samples::AvatarDropdown},
        };

        constexpr Parameter parameters[] = {
            {"initials", "std::string_view", "Required", "Fallback text when no texture is available."},
            {"image", "ImTextureRef", "{}", "Borrowed texture owned by the host."},
            {"diameter", "float", "32", "Circle diameter in logical pixels."},
            {"uvMin, uvMax", "ImVec2", "Full image", "Texture coordinates of a square crop."},
            {"color", "ImVec4", "Required", "Badge background in RGBA."},
            {"icon", "Icon", "nullptr", "Optional glyph inside the badge."},
            {"people", "span<const AvatarSource>", "Required",
             "Images and fallback initials, in display order."},
            {"additional", "int", "0", "Positive values append a count to the group."},
            {"trailingIcon", "Icon", "nullptr", "Optional glyph that replaces the count."},
            {"overlap", "optional<float>", "{}",
             "Overlap in logical pixels. Defaults to a quarter of the diameter."},
            {"id", "std::string_view", "Required", "Stable identifier for the avatar button."},
            {"source", "const AvatarSource&", "Required",
             "Image, crop and fallback initials for the button."},
        };
    } // namespace

    void DrawAvatarPage(
        const ImGida::Theme& theme,
        ImFont* codeFont,
        float scale,
        const GalleryImages& images
    ) {
        static const ExamplePage page{
            "Avatar",
            "Represent a user with a profile image or fallback initials.",
            examples,
            "namespace ImGida {\n"
            "    void Avatar(std::string_view initials, ImTextureRef image = {}, float diameter = 32, "
            "ImVec2 uvMin = {0, 0}, ImVec2 uvMax = {1, 1});\n"
            "    void AvatarBadge(ImVec4 color, Icon icon = nullptr);\n"
            "    void AvatarGroup(std::span<const AvatarSource> people, int additional = 0, "
            "float diameter = 32, Icon trailingIcon = nullptr, "
            "std::optional<float> overlap = {});\n"
            "    bool AvatarButton(std::string_view id, const AvatarSource& source, float diameter = 32);\n"
            "}",
            "Call AvatarBadge immediately after Avatar or AvatarButton. AvatarButton returns true on "
            "mouse or keyboard activation.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale, {}, images);
    }
} // namespace Gallery
