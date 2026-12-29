#include <Lucide/ImGui/Bookmark.hpp>
#include <ImGida/Toggle.hpp>

void ToggleBasic() {
    using namespace ImGida;
    static bool bookmarked = false;
    (void)Toggle(
        "bookmark", "Bookmark", bookmarked, ToggleVariant::Outline, {.size = Size::Compact},
        Lucide::ImGui::Bookmark
    );
}
