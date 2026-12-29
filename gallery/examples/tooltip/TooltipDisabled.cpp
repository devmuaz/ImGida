#include <ImGida/Button.hpp>
#include <ImGida/Tooltip.hpp>

void TooltipDisabled() {
    using namespace ImGida;
    (void)Button(
        "invite", "Invite", {.variant = ButtonVariant::Outline, .state = ButtonState::Disabled, .width = 96}
    );
    Tooltip("Only team owners can send invitations.", {.maxWidth = 192});
}
