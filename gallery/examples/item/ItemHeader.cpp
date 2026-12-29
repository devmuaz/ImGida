#include <ImGida/Item.hpp>
#include <ImGida/Theme.hpp>
#include <array>
#include <cmath>

void ItemHeader(const ImGida::Theme&, float scale, const std::array<ImTextureRef, 3>& photos) {
    using namespace ImGida;
    constexpr const char* names[] = {"v0-1.5-sm", "v0-1.5-lg", "v0-2.0-mini"};
    constexpr const char* details[] = {"Everyday tasks and UI generation.", "Advanced thinking or reasoning.",
                                       "Open Source model for everyone."};
    const float available = ImGui::GetContentRegionAvail().x;
    const bool narrow = available < 448 * scale;
    const auto size = narrow ? ItemSize::ExtraSmall : ItemSize::Default;
    const float gap = (narrow ? 8 : 16) * scale;
    const float width = std::floor((available - 2 * gap) / 3);
    for (int i = 0; i < 3; ++i) {
        if (i)
            ImGui::SameLine(0, gap);
        Item(
            names[i], names[i], details[i], ItemVariant::Outline, {}, {},
            {.size = size, .width = width / scale, .header = photos[i]}
        );
    }
}
