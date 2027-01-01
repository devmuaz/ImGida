#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::EmptyOverview, 384},
            {"Error", "Highlight a failed request and offer a retry.", Samples::EmptyError, 384},
            {"Outline", "Use a dashed outline to mark the empty area.", Samples::EmptyOutline, 558},
            {"Background", "Give the panel a muted background and a minimum height.",
             Samples::EmptyBackground, 0, 408},
            {"Avatar", "Use an avatar in the media slot.", Samples::EmptyAvatar, 384},
            {"Avatar Group", "Show a group of avatars above the invitation.", Samples::EmptyAvatarGroup, 384},
            {"InputGroup", "Press / to focus the search field, then Enter to search.",
             Samples::EmptyInputGroup, 384},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable identifier for the panel and its controls."},
            {"title", "std::string_view", "Required", "Centered heading in the medium font."},
            {"description", "std::string_view", "Required",
             "Muted, wrapping text. Pass an empty string to omit it."},
            {"actions", "Content", "{}", "Buttons, an editor or other controls below the description."},
            {"media", "Content", "{}", "An icon tile, avatar or other content above the title."},
            {"outline", "bool", "false", "Draw a dashed border with rounded corners."},
            {"background", "ImVec4", "{}", "Panel fill in RGBA. Transparent by default."},
            {"minHeight", "float", "0", "Minimum panel height including padding, in logical pixels."},
            {"footer", "Content", "{}", "A separately centered row below the actions."},
            {"icon", "Icon", "Required", "A 16 px glyph inside a 32 px rounded tile."},
            {"variant", "EmptyMediaVariant", "Default", "Use Destructive for an error icon and tinted tile."},
            {"fillHeight", "bool", "false",
             "Center the content in the space remaining below previous controls."},
        };
    } // namespace

    void DrawEmptyPage(
        const ImGida::Theme& theme,
        ImFont* codeFont,
        float scale,
        const GalleryImages& images
    ) {
        static const ExamplePage page{
            "Empty",
            "Explain why there is no content and offer a next step.",
            examples,
            "namespace ImGida {\n"
            "    void Empty(std::string_view id, std::string_view title, std::string_view description, "
            "const Content& actions = {}, const Content& media = {}, "
            "const EmptyOptions& options = {});\n"
            "    void EmptyMedia(Icon icon, EmptyMediaVariant variant = EmptyMediaVariant::Default);\n"
            "}",
            "Empty fills the available width. Handle button presses and edits inside the callbacks.",
            parameters,
            384};
        page.Draw(theme, codeFont, scale, {}, images);
    }
} // namespace Gallery
