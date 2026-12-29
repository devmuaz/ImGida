#include <ImGida/Badge.hpp>
#include <ImGida/Spinner.hpp>
#include <ImGida/Theme.hpp>

void SpinnerBadge(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    Badge("Syncing", ButtonVariant::Primary, SpinnerIcon);
    ImGui::SameLine(0, 16 * scale);
    Badge("Updating", ButtonVariant::Secondary, SpinnerIcon);
    ImGui::SameLine(0, 16 * scale);
    Badge("Processing", ButtonVariant::Outline, SpinnerIcon);
}
