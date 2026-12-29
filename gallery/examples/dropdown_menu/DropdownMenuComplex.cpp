#include <ImGida/DropdownMenu.hpp>
#include <Lucide/ImGui/Bell.hpp>
#include <Lucide/ImGui/CircleHelp.hpp>
#include <Lucide/ImGui/CreditCard.hpp>
#include <Lucide/ImGui/Download.hpp>
#include <Lucide/ImGui/Ellipsis.hpp>
#include <Lucide/ImGui/Eye.hpp>
#include <Lucide/ImGui/File.hpp>
#include <Lucide/ImGui/FileCode2.hpp>
#include <Lucide/ImGui/FileText.hpp>
#include <Lucide/ImGui/Folder.hpp>
#include <Lucide/ImGui/FolderOpen.hpp>
#include <Lucide/ImGui/FolderSearch.hpp>
#include <Lucide/ImGui/Keyboard.hpp>
#include <Lucide/ImGui/Languages.hpp>
#include <Lucide/ImGui/LogOut.hpp>
#include <Lucide/ImGui/Mail.hpp>
#include <Lucide/ImGui/Monitor.hpp>
#include <Lucide/ImGui/Moon.hpp>
#include <Lucide/ImGui/Palette.hpp>
#include <Lucide/ImGui/PanelTop.hpp>
#include <Lucide/ImGui/Save.hpp>
#include <Lucide/ImGui/Settings.hpp>
#include <Lucide/ImGui/Shield.hpp>
#include <Lucide/ImGui/Sun.hpp>
#include <Lucide/ImGui/User.hpp>

bool DropdownMenuComplex() {
    using namespace ImGida;
    static bool sidebar = true, status = false, push = true, email = true;
    static int theme = 0;
    bool activated = false;
    const auto action = [&](const char* label, Icon icon, const char* shortcut = nullptr) {
        activated |= MenuItem(label, shortcut, true, nullptr, {.icon = icon});
    };
    DropdownMenu(
        "workspace", "Complex Menu",
        [&] {
            MenuLabel("File");
            action("New File", Lucide::ImGui::File, "⌘N");
            action("New Folder", Lucide::ImGui::Folder, "⇧⌘N");
            Submenu(
                "Open Recent",
                [&] {
                    MenuLabel("Recent Projects");
                    action("Project Alpha", Lucide::ImGui::FileCode2);
                    action("Project Beta", Lucide::ImGui::FileCode2);
                    Submenu(
                        "More Projects",
                        [&] {
                            action("Project Gamma", Lucide::ImGui::FileCode2);
                            action("Project Delta", Lucide::ImGui::FileCode2);
                        },
                        true, Lucide::ImGui::Ellipsis
                    );
                    MenuSeparator();
                    action("Browse…", Lucide::ImGui::FolderSearch);
                },
                true, Lucide::ImGui::FolderOpen
            );
            MenuSeparator();
            action("Save", Lucide::ImGui::Save, "⌘S");
            action("Export", Lucide::ImGui::Download, "⇧⌘E");
            MenuSeparator();

            MenuLabel("View");
            (void)MenuItem("Show Sidebar", nullptr, true, &sidebar, {.icon = Lucide::ImGui::Eye});
            (void)MenuItem("Show Status Bar", nullptr, true, &status, {.icon = Lucide::ImGui::PanelTop});
            Submenu(
                "Theme",
                [&] {
                    MenuLabel("Appearance");
                    (void)MenuRadioItem("Light", theme, 0, true, {.icon = Lucide::ImGui::Sun});
                    (void)MenuRadioItem("Dark", theme, 1, true, {.icon = Lucide::ImGui::Moon});
                    (void)MenuRadioItem("System", theme, 2, true, {.icon = Lucide::ImGui::Monitor});
                },
                true, Lucide::ImGui::Palette
            );
            MenuSeparator();

            MenuLabel("Account");
            action("Profile", Lucide::ImGui::User, "⇧⌘P");
            action("Billing", Lucide::ImGui::CreditCard);
            Submenu(
                "Settings",
                [&] {
                    MenuLabel("Preferences");
                    action("Keyboard Shortcuts", Lucide::ImGui::Keyboard);
                    action("Language", Lucide::ImGui::Languages);
                    Submenu(
                        "Notifications",
                        [&] {
                            MenuLabel("Notification Types");
                            (void)MenuItem(
                                "Push Notifications", nullptr, true, &push, {.icon = Lucide::ImGui::Bell}
                            );
                            (void)MenuItem(
                                "Email Notifications", nullptr, true, &email, {.icon = Lucide::ImGui::Mail}
                            );
                        },
                        true, Lucide::ImGui::Bell
                    );
                    MenuSeparator();
                    action("Privacy & Security", Lucide::ImGui::Shield);
                },
                true, Lucide::ImGui::Settings
            );
            MenuSeparator();
            action("Help & Support", Lucide::ImGui::CircleHelp);
            action("Documentation", Lucide::ImGui::FileText);
            MenuSeparator();
            activated |= MenuItem(
                "Sign Out", "⇧⌘Q", true, nullptr,
                {.icon = Lucide::ImGui::LogOut, .variant = MenuVariant::Destructive}
            );
        },
        176
    );
    return activated;
}
