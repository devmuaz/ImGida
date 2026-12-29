#include <ImGida/Textarea.hpp>

void TextareaBasic() {
    static std::string message;
    static float height = 64;
    (void)ImGida::Textarea(
        "message", message, {.placeholder = "Type your message here."}, {.height = height, .maxHeight = 176}
    );
}
