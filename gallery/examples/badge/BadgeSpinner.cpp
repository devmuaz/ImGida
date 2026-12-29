#include <ImGida/Badge.hpp>
#include <ImGida/Spinner.hpp>

void BadgeSpinner() {
    using namespace ImGida;
    Badge("Deleting", ButtonVariant::Destructive, SpinnerIcon);
    ImGui::SameLine();
    Badge("Generating", ButtonVariant::Secondary, SpinnerIcon, IconPosition::Trailing);
}
