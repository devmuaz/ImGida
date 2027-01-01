#include <ImGida/Table.hpp>
#include <Lucide/ImGui/FileImage.hpp>
#include <Lucide/ImGui/Folder.hpp>
#include <Lucide/ImGui/FolderOpen.hpp>
#include <array>

void TableTree() {
    using namespace ImGida;
    constexpr TableColumn columns[] = {
        {"Name", 190, 2},
        {"Size", 80, 1, TableAlign::Right},
        {"Share", 144, 2, TableAlign::Right},
    };

    struct Asset {
        const char* name;
        int megabytes;
    };

    constexpr std::array assets = {Asset{"Artwork", 20}, Asset{"Posters.png", 11}, Asset{"Cover.png", 6},
                                   Asset{"Logo.png", 3}};
    static bool open = true;
    static int selected = 1;
    const auto provide = [&](std::size_t index, std::span<TableCell> cells) {
        const auto& asset = assets[index];
        const int percent = asset.megabytes * 100 / assets.front().megabytes;
        cells[0].text = asset.name;
        cells[1].text = std::to_string(asset.megabytes) + " MB";
        cells[2] = {.text = std::to_string(percent) + "%",
                    .fraction = percent / 100.f,
                    .barColor = Color::FromRGB(0x0D9488)};
        const auto folder = open ? Lucide::ImGui::FolderOpen : Lucide::ImGui::Folder;
        return TreeTableRow{.id = asset.name,
                            .depth = index == 0 ? 0 : 1,
                            .expandable = index == 0,
                            .expanded = index == 0 && open,
                            .selected = static_cast<int>(index) == selected,
                            .icon = index == 0 ? folder : Lucide::ImGui::FileImage};
    };
    const auto event = TreeTable("artwork", columns, open ? assets.size() : 1, provide, {.height = 192});
    if (event.activated)
        selected = event.index;
    if (event.toggled)
        open = !open;
}
