#include <ImGida/Spinner.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Icons.hpp"
#include "detail/Icon.hpp"

namespace ImGida {
    void Spinner(float diameter) {
        Spinner(diameter, Detail::Icons::Loading);
    }

    void Spinner(float diameter, Icon icon) {
        ComponentScope componentScope(Component::Spinner);
        Detail::SubmitIcon(icon, diameter, {}, true);
    }

    void SpinnerIcon(ImDrawList& draw, ImVec2 center, float diameter, ImU32 color) {
        Detail::Spin(Detail::Icons::Loading, draw, center, diameter, color);
    }
} // namespace ImGida
