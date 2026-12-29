#include <Lucide/ImGui/Bold.hpp>
#include <Lucide/ImGui/Italic.hpp>
#include <Lucide/ImGui/Underline.hpp>
#include <ImGida/ToggleGroup.hpp>

constexpr ImGida::Option formatting[] = {
    {.id = "bold", .label = "", .icon = Lucide::ImGui::Bold},
    {.id = "italic", .label = "", .icon = Lucide::ImGui::Italic},
    {.id = "underline", .label = "", .icon = Lucide::ImGui::Underline},
};
