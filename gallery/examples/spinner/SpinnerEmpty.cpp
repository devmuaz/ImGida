#include <ImGida/Empty.hpp>
#include <Lucide/ImGui/CircleCheck.hpp>
#include <ImGida/Spinner.hpp>

void SpinnerEmpty() {
    using namespace ImGida;
    static bool pending = true;
    Empty(
        "request", pending ? "Processing your request" : "Request canceled",
        pending ? "Please wait while we process your request. Do not refresh the page."
                : "You can start a new request at any time.",
        [] {
            if (Button(
                    "action", pending ? "Cancel" : "Try again",
                    {.size = Size::Compact, .variant = ButtonVariant::Outline}
                ))
                pending = !pending;
        },
        [] { EmptyMedia(pending ? SpinnerIcon : Lucide::ImGui::CircleCheck); }
    );
}
