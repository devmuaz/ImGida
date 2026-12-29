#include <ImGida/ButtonGroup.hpp>
#include <ImGida/DropdownMenu.hpp>
#include <Lucide/ImGui/Check.hpp>
#include <Lucide/ImGui/ChevronDown.hpp>
#include <Lucide/ImGui/Copy.hpp>
#include <Lucide/ImGui/Share.hpp>
#include <Lucide/ImGui/Trash2.hpp>
#include <Lucide/ImGui/TriangleAlert.hpp>
#include <Lucide/ImGui/UserRoundX.hpp>
#include <Lucide/ImGui/VolumeOff.hpp>

bool ButtonGroupDropdown() {
    using namespace ImGida;
    static bool following = false;
    bool clicked = false;
    auto menu = [&] {
        auto item = [&](const char* label, Icon icon, MenuVariant variant = MenuVariant::Default) {
            clicked |= MenuItem(label, nullptr, true, nullptr, {.icon = icon, .variant = variant});
        };
        item("Mute Conversation", Lucide::ImGui::VolumeOff);
        item("Mark as Read", Lucide::ImGui::Check);
        item("Report Conversation", Lucide::ImGui::TriangleAlert);
        item("Block User", Lucide::ImGui::UserRoundX);
        item("Share Conversation", Lucide::ImGui::Share);
        item("Copy Conversation", Lucide::ImGui::Copy);
        MenuSeparator();
        item("Delete Conversation", Lucide::ImGui::Trash2, MenuVariant::Destructive);
    };
    ButtonGroup(
        "conversation",
        {
            [&] {
                if (Button(
                        "follow", following ? "Unfollow" : "Follow", {.variant = ButtonVariant::Outline}
                    )) {
                    following = !following;
                    clicked = true;
                }
            },
            [&] { DropdownMenu("more", "", menu, Lucide::ImGui::ChevronDown); },
        }
    );
    return clicked;
}
