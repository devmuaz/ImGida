#include <ImGida/Item.hpp>
#include <ImGida/Theme.hpp>
#include <array>

void ItemImages(const ImGida::Theme& theme, float, const std::array<ImTextureRef, 3>& photos) {
    using namespace ImGida;

    struct Song {
        const char *title, *album, *artist, *duration;
    };

    constexpr Song songs[] = {
        {"Midnight City Lights -", "Electric Nights", "Neon Dreams", "3:45"},
        {"Coffee Shop Conversations -", "Urban Stories", "The Morning Brew", "4:05"},
        {"Digital Rain -", "Binary Beats", "Cyber Symphony", "3:30"},
    };
    ItemGroup("songs", [&] {
        for (int i = 0; i < 3; ++i) {
            const auto& song = songs[i];
            Item(
                song.title, song.title, song.artist, ItemVariant::Outline, [&] { ItemImage(photos[i]); },
                [&] { ImGui::TextColored(theme.mutedText, "%s", song.duration); }, {.titleSuffix = song.album}
            );
        }
    });
}
