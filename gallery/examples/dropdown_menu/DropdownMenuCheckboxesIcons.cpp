#include <ImGida/DropdownMenu.hpp>
#include <Lucide/ImGui/Bell.hpp>
#include <Lucide/ImGui/Mail.hpp>
#include <Lucide/ImGui/MessageSquare.hpp>

void DropdownMenuCheckboxesIcons() {
    using namespace ImGida;
    static bool email = true, sms = true, push = true;
    DropdownMenu(
        "preferences", "Notifications",
        [&] {
            MenuLabel("Notification Preferences");
            (void)MenuItem("Email notifications", nullptr, true, &email, {.icon = Lucide::ImGui::Mail});
            (void)MenuItem("SMS notifications", nullptr, true, &sms, {.icon = Lucide::ImGui::MessageSquare});
            (void)MenuItem("Push notifications", nullptr, true, &push, {.icon = Lucide::ImGui::Bell});
        },
        192
    );
}
