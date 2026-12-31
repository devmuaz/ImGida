#include <ImGida/Separator.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Primitives.hpp"
#include <algorithm>

namespace ImGida {
    void Separator(Orientation orientation, float length) {
        ComponentScope componentScope(Component::Separator);
        const auto [t, s] = Detail::ThemeSelection::Current();
        bool horizontal = orientation == Orientation::Horizontal;
        float extent = length > 0   ? length * s
                       : horizontal ? ImGui::GetContentRegionAvail().x
                                    : ImGui::GetTextLineHeight();
        extent = std::max(1.0f, extent);
        ImGui::Dummy(horizontal ? ImVec2{extent, s} : ImVec2{s, extent});
        if (ImGui::IsItemVisible())
            ImGui::GetWindowDrawList()->AddRectFilled(
                ImGui::GetItemRectMin(), ImGui::GetItemRectMax(), ImGui::GetColorU32(t.border)
            );
    }
} // namespace ImGida
