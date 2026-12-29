#include <ImGida/Field.hpp>
#include <ImGida/Textarea.hpp>

void TextareaInvalid() {
    static std::string message;
    static float height = 64;
    const bool invalid = message.find_first_not_of(" \t\r\n") == std::string::npos;
    ImGida::Field(
        "feedback", "Message",
        [invalid] {
            (void)ImGida::Textarea(
                "message", message,
                {
                    .placeholder = "Type your message here.",
                    .invalid = invalid,
                },
                {.height = height, .maxHeight = 176}
            );
        },
        {
            .description = invalid ? "Please enter a valid message." : "Your message is ready.",
            .invalid = invalid,
        }
    );
}
