#include <ImGida/Feedback.hpp>

void FeedbackToast() {
    using namespace ImGida;
    static bool visible = true;
    if (Button("save", "Save preferences"))
        visible = true;
    Toast(
        "saved", visible, "Preferences saved", "Your shortcuts are up to date.",
        {.duration = std::chrono::seconds{5}, .inlineNotice = true}
    );
}
