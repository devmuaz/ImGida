#include <ImGida/Navigation.hpp>
#include <Lucide/ImGui/Bell.hpp>
#include <Lucide/ImGui/ShieldCheck.hpp>
#include <Lucide/ImGui/UserRound.hpp>

void NavigationSidebar() {
    using namespace ImGida;
    static int page = 0;
    Sidebar(
        "account",
        [&] {
            NavigationGroup("Account", [&] {
                if (NavigationItem("profile", "Profile", page == 0, {.icon = Lucide::ImGui::UserRound}))
                    page = 0;
                if (NavigationItem("security", "Security", page == 1, {.icon = Lucide::ImGui::ShieldCheck}))
                    page = 1;
                if (NavigationItem("alerts", "Notifications", page == 2, {.icon = Lucide::ImGui::Bell}))
                    page = 2;
            });
        },
        {.width = 240, .height = 156, .style = {.radius = 12, .borderWidth = 1}}
    );
}
