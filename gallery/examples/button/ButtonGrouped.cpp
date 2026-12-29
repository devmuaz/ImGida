#include <ImGida/ButtonGroup.hpp>
#include <ImGida/Menu.hpp>
#include <Lucide/ImGui/Archive.hpp>
#include <Lucide/ImGui/ArrowLeft.hpp>
#include <Lucide/ImGui/CalendarPlus.hpp>
#include <Lucide/ImGui/Clock.hpp>
#include <Lucide/ImGui/ListFilterPlus.hpp>
#include <Lucide/ImGui/MailCheck.hpp>
#include <Lucide/ImGui/Tag.hpp>
#include <Lucide/ImGui/Trash2.hpp>

bool ButtonGrouped() {
    using namespace ImGida;
    constexpr Option actions[] = {{"archive", "Archive"}, {"report", "Report"}};
    constexpr Option snooze[] = {{"snooze", "Snooze"}};
    static int label = 0;

    bool clicked = Button(
        "back", "",
        {
            .variant = ButtonVariant::Outline,
            .icon = Lucide::ImGui::ArrowLeft,
        }
    );
    ImGui::SameLine();
    clicked |= ButtonGroup("actions", actions) >= 0;
    ImGui::SameLine();
    const int index = ButtonGroup("later", snooze, [&] {
        auto action = [&](const char* title, Icon icon, MenuVariant variant = MenuVariant::Default) {
            clicked |= MenuItem(title, nullptr, true, nullptr, {.icon = icon, .variant = variant});
        };
        action("Mark as Read", Lucide::ImGui::MailCheck);
        action("Archive", Lucide::ImGui::Archive);
        MenuSeparator();
        action("Snooze", Lucide::ImGui::Clock);
        action("Add to Calendar", Lucide::ImGui::CalendarPlus);
        action("Add to List", Lucide::ImGui::ListFilterPlus);
        Submenu(
            "Label As...",
            [&] {
                clicked |= MenuRadioItem("Personal", label, 0);
                clicked |= MenuRadioItem("Work", label, 1);
                clicked |= MenuRadioItem("Other", label, 2);
            },
            true, Lucide::ImGui::Tag
        );
        MenuSeparator();
        action("Trash", Lucide::ImGui::Trash2, MenuVariant::Destructive);
    });
    return clicked || index >= 0;
}
