#include <ImGida/Field.hpp>
#include <ImGida/InputGroup.hpp>
#include <Lucide/ImGui/Eye.hpp>
#include <Lucide/ImGui/EyeOff.hpp>
#include <ImGida/Tooltip.hpp>
#include "AddonAction.hpp"

void InputGroupInlineEnd(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    static std::string password;
    static bool visible = false;
    Field(
        "password", "Input",
        [&] {
            (void)InputGroup(
                "value", password,
                {
                    .placeholder = "Enter password",
                    .password = !visible,
                },
                {
                    .trailing =
                        [&] {
                            if (AddonAction(
                                    theme, scale, "reveal",
                                    visible ? Lucide::ImGui::Eye : Lucide::ImGui::EyeOff
                                ))
                                visible = !visible;
                            Tooltip(visible ? "Hide password" : "Show password");
                        },
                    .trailingWidth = inlineActionSize,
                    .addonInset = inlineActionInset,
                }
            );
        },
        {.description = "Icon positioned at the end."}
    );
}
