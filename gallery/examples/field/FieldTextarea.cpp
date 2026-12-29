#include <ImGida/Field.hpp>
#include <ImGida/Textarea.hpp>

void FieldTextarea() {
    static std::string feedback;
    static float height = 64;
    ImGida::Field(
        "feedback", "Feedback",
        [] {
            (void)ImGida::Textarea(
                "value", feedback, {.placeholder = "Your feedback helps us improve..."},
                {.height = height, .maxHeight = 192}
            );
        },
        {.description = "Share your thoughts about our service."}
    );
}
