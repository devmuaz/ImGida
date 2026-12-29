#include <ImGida/Button.hpp>
#include <ImGida/Command.hpp>
#include <Lucide/ImGui/Archive.hpp>
#include <Lucide/ImGui/Copy.hpp>
#include <Lucide/ImGui/CreditCard.hpp>
#include <Lucide/ImGui/FileText.hpp>
#include <Lucide/ImGui/Folder.hpp>
#include <Lucide/ImGui/FolderPlus.hpp>
#include <Lucide/ImGui/House.hpp>
#include <Lucide/ImGui/Inbox.hpp>
#include <Lucide/ImGui/Plus.hpp>
#include <Lucide/ImGui/Settings.hpp>
#include <Lucide/ImGui/Share.hpp>
#include <Lucide/ImGui/Trash2.hpp>
#include <Lucide/ImGui/User.hpp>

bool CommandScrollable() {
    using namespace ImGida;
    constexpr Option commands[] = {
        {"home", "Home", false, "Navigation", "⌘H", Lucide::ImGui::House},
        {"inbox", "Inbox", false, "Navigation", "⌘I", Lucide::ImGui::Inbox},
        {"docs", "Documents", false, "Navigation", "⌘D", Lucide::ImGui::FileText},
        {"folders", "Folders", false, "Navigation", "⌘F", Lucide::ImGui::Folder},
        {"new-file", "New File", false, "Actions", "⌘N", Lucide::ImGui::Plus},
        {"new-folder", "New Folder", false, "Actions", "⇧⌘N", Lucide::ImGui::FolderPlus},
        {"copy", "Copy", false, "Actions", "⌘C", Lucide::ImGui::Copy},
        {"share", "Share", false, "Actions", "⇧⌘S", Lucide::ImGui::Share},
        {"archive", "Archive", false, "Actions", "", Lucide::ImGui::Archive},
        {"trash", "Move to Trash", false, "Actions", "", Lucide::ImGui::Trash2},
        {"profile", "Profile", false, "Settings", "⌘P", Lucide::ImGui::User},
        {"billing", "Billing", false, "Settings", "⌘B", Lucide::ImGui::CreditCard},
        {"settings", "Settings", false, "Settings", "⌘S", Lucide::ImGui::Settings},
    };
    static std::string query;
    static bool open = false;
    if (Button("open", "Open Menu", {.variant = ButtonVariant::Outline})) {
        query.clear();
        open = true;
    }
    return CommandDialog("palette", commands, query, open) >= 0;
}
