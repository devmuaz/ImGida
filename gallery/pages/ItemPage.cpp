#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::ItemOverview, 448},
            {"Variant", "Choose a transparent, outlined or muted surface.", Samples::ItemVariants, 448, 384},
            {"Size", "Compare default, small and extra small items.", Samples::ItemSizes, 448, 384},
            {"Icon", "Place an icon beside the title and a button at the end.", Samples::ItemIcon, 512},
            {"Avatar", "Show a single avatar or an overlapping group in the media slot.", Samples::ItemAvatar,
             512},
            {"Image", "Use ItemImage to display a square thumbnail.", Samples::ItemImages, 448},
            {"Group", "Use ItemGroup to stack related items. Toggle each person with the plus button.",
             Samples::ItemGroupDemo, 384, 384},
            {"Header", "Place a square image above the title and description.", Samples::ItemHeader, 558,
             384},
            {"Link", "Use ItemButton to make the entire row a link. These examples count clicks locally.",
             Samples::ItemLink, 448},
            {"Dropdown", "", Samples::ItemDropdown},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable identifier for the row or group."},
            {"title", "std::string_view", "Required", "Medium-weight heading."},
            {"description", "std::string_view", "{}", "Muted text that wraps beneath the title."},
            {"variant", "ItemVariant", "Default", "Default, Outline or Muted."},
            {"media", "Content", "{}", "Leading icon, avatar, image or custom content."},
            {"actions", "Content", "{}", "Independent controls at the end of an Item."},
            {"trailing", "Content", "{}", "Decorative content at the end of an ItemButton."},
            {"size", "ItemSize", "Default", "Default, Small, ExtraSmall or Menu."},
            {"width", "float", "0", "Logical pixels. Zero fills the available space."},
            {"header", "ImTextureRef", "{}", "Optional square texture above the row."},
            {"titleSuffix", "std::string_view", "{}", "Muted text on a single-line title."},
            {"wrapTitle", "bool", "false", "Wrap long headings and grow the row to fit."},
            {"items", "Content", "Required", "Rows in the group."},
            {"gap", "float", "16", "Logical pixels between rows."},
            {"image", "ImTextureRef", "Required", "Borrowed texture for ItemImage."},
            {"side", "float", "40", "Thumbnail size in logical pixels."},
            {"selected", "bool", "false", "Highlight the selected row in an ItemButton list."},
            {"trailingWidth", "float", "0", "Reserve a known width for trailing content on the first frame."},
            {"minTextWidth", "float", "0",
             "Move trailing content below the text when its column gets too narrow."},
        };
    } // namespace

    void DrawItemPage(
        const ImGida::Theme& theme,
        ImFont* codeFont,
        float scale,
        const GalleryImages& images
    ) {
        static const ExamplePage page{
            "Item",
            "Display content with media, a title, a description and actions.",
            examples,
            "namespace ImGida {\n"
            "    void Item(std::string_view id, std::string_view title, std::string_view description = {}, "
            "ItemVariant variant = ItemVariant::Default, const Content& media = {}, "
            "const Content& actions = {}, const ItemOptions& options = {});\n"
            "    bool ItemButton(std::string_view id, std::string_view title, "
            "std::string_view description = {}, ItemVariant variant = ItemVariant::Default, "
            "const Content& media = {}, "
            "const Content& trailing = {}, const ItemOptions& options = {});\n"
            "    void ItemGroup(std::string_view id, const Content& items, float gap = 16);\n"
            "    void ItemImage(ImTextureRef image, float side = 40);\n"
            "}",
            "ItemButton returns true on activation. Give it decorative slots only. "
            "Use Item for rows with independent buttons.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale, {}, images);
    }
} // namespace Gallery
