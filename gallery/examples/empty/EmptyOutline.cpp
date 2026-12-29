#include <ImGida/Empty.hpp>
#include <Lucide/ImGui/Cloud.hpp>

bool EmptyOutline() {
    using namespace ImGida;
    bool upload = false;
    Empty(
        "storage", "Cloud Storage Empty", "Upload files to your cloud storage\nto access them anywhere.",
        [&] {
            upload =
                Button("upload", "Upload Files", {.size = Size::Compact, .variant = ButtonVariant::Outline});
        },
        [] { EmptyMedia(Lucide::ImGui::Cloud); }, {.outline = true}
    );
    return upload;
}
