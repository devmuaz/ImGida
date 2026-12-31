#include <ImGida/Feedback.hpp>

void FeedbackOverlay() {
    using namespace ImGida;
    static bool visible = false;
    if (Button("archive", "Archive project"))
        visible = true;
    Toast("archived", visible, "Project archived", "You can still find it in the archive.", {.action = [&] {
              if (Button("undo", "Undo", {.variant = ButtonVariant::Outline}))
                  visible = false;
          }});
}
