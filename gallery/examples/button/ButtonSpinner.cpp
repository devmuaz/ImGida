#include <ImGida/Button.hpp>
#include <ImGida/Spinner.hpp>

void ButtonSpinner() {
    using namespace ImGida;
    (void)Button(
        "generate", "Generating",
        {
            .variant = ButtonVariant::Outline,
            .state = ButtonState::Busy,
            .icon = SpinnerIcon,
        }
    );
    ImGui::SameLine();
    (void)Button(
        "download", "Downloading",
        {
            .variant = ButtonVariant::Secondary,
            .state = ButtonState::Busy,
            .icon = SpinnerIcon,
            .iconPosition = IconPosition::Trailing,
        }
    );
}
