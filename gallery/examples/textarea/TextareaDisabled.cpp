#include <ImGida/Field.hpp>
#include <ImGida/Textarea.hpp>

void TextareaDisabled() {
    static std::string message;
    static float height = 64;
    ImGida::Field(
        "feedback", "Message",
        [] {
            (void)ImGida::Textarea(
                "message", message,
                {
                    .placeholder = "Type your message here.",
                    .disabled = true,
                },
                {.height = height}
            );
        },
        {.disabled = true}
    );
}
