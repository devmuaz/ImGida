#include <ImGida/Field.hpp>
#include <ImGida/Textarea.hpp>

void TextareaField() {
    static std::string message;
    static float height = 64;
    ImGida::Field(
        "feedback", "Message",
        [] {
            (void)ImGida::Textarea(
                "message", message, {.placeholder = "Type your message here."},
                {.height = height, .maxHeight = 176}
            );
        },
        {.description = "Enter your message below.", .descriptionAbove = true}
    );
}
