#include <ImGida/Field.hpp>
#include <ImGida/InputGroup.hpp>
#include <Lucide/ImGui/Copy.hpp>
#include <ImGida/Tooltip.hpp>
#include "AddonAction.hpp"
#include "CodeHeader.hpp"

void InputGroupBlockStart(const ImGida::Theme& theme, float scale, ImFont* codeFont) {
    using namespace ImGida;
    static std::string name, code;
    static constexpr char sample[] = "ImGui::Text(\"Hello, world!\");";
    FieldSet("headers", "", [&] {
        Field(
            "person", "Input",
            [&] {
                (void)InputGroup(
                    "name", name, {.placeholder = "Enter your name"},
                    {
                        .above = [&] { ImGui::TextColored(theme.mutedText, "Full Name"); },
                    }
                );
            },
            {.description = "Header positioned above the input."}
        );

        Field(
            "file", "Textarea",
            [&] {
                ImGui::PushFont(codeFont, 14);
                (void)InputGroup(
                    "code", code, {.placeholder = sample},
                    {
                        .above =
                            [&] {
                                CodeHeader(theme, scale, codeFont, 1);
                                if (AddonAction(theme, scale, "copy", Lucide::ImGui::Copy, 24))
                                    ImGui::SetClipboardText(code.empty() ? sample : code.c_str());
                                Tooltip("Copy code");
                            },
                        .multilineHeight = 56,
                    }
                );
                ImGui::PopFont();
            },
            {.description = "Header positioned above the textarea."}
        );
    });
}
