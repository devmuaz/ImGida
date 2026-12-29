#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::AttachmentOverview, 384, 488},
            {"Image", "Use vertical cards to stack square previews above filenames and metadata.",
             Samples::AttachmentImage, 384, 348},
            {"States", "Set shimmer to animate a filename. Retry the failed upload or remove a file.",
             Samples::AttachmentStates, 384, 500},
            {"Sizes", "Choose Standard, Compact or ExtraSmall for horizontal attachments.",
             Samples::AttachmentSizes, 384, 344},
            {"Group",
             "Scroll horizontally through the attachments. The row snaps to a card when scrolling stops.",
             Samples::AttachmentGroup, 384, 244},
            {"Trigger", "Click the card to open a preview. Copy and Remove work independently.",
             Samples::AttachmentTrigger, 384, 236},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable ID for the card or group."},
            {"filename", "std::string_view", "Required", "Single-line name, shortened to fit."},
            {"description", "std::string_view", "{}", "Optional file metadata or status."},
            {"state", "AttachmentState", "Done", "Idle, Uploading, Processing, Error or Done."},
            {"orientation", "Orientation", "Horizontal", "Place the media beside or above the label."},
            {"image", "ImTextureRef", "{}", "Borrowed square texture supplied by the host."},
            {"removable", "bool", "false", "Show the remove button."},
            {"width", "float", "0", "Logical width. Defaults to 384 horizontally and 120 vertically."},
            {"size", "Size", "Standard", "Standard, Compact or ExtraSmall for horizontal cards."},
            {"icon", "Icon", "nullptr", "Override the file glyph or spinner."},
            {"trigger", "bool", "true", "Allow opening the card while keeping actions independent."},
            {"copyable", "bool", "false", "Show the copy button."},
            {"retryable", "bool", "false", "Show a retry button in the error state."},
            {"shimmer", "bool", "false", "Sweep a highlight across the filename."},
            {"entries", "span<const AttachmentEntry>", "Required", "Cards in the horizontal strip."},
        };
    } // namespace

    void DrawAttachmentPage(
        const ImGida::Theme& theme,
        ImFont* codeFont,
        float scale,
        const GalleryImages& images
    ) {
        static const ExamplePage page{
            "Attachment",
            "Show file and image previews, upload progress, and actions.",
            examples,
            "namespace ImGida {\n"
            "    AttachmentAction Attachment(std::string_view id, std::string_view filename, "
            "std::string_view description = {}, "
            "const AttachmentOptions& options = {});\n"
            "    AttachmentEvent AttachmentGroup(std::string_view id, "
            "std::span<const AttachmentEntry> entries);\n"
            "}",
            "Handle Open, Copy, Retry or Remove in the calling application. A group also returns the "
            "entry index. With no activation the action is None and the index is -1.",
            parameters,
            288,
            true};
        auto preview = theme;
        preview.canvas = theme.canvas.x < .5f ? theme.canvas
                                              : ImGui::ColorConvertU32ToFloat4(IM_COL32(247, 247, 247, 255));
        ImGida::ThemeScope scope(preview, scale);
        page.Draw(preview, codeFont, scale, {}, images);
    }
} // namespace Gallery
