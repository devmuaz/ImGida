#include <ImGida/DropdownMenu.hpp>
#include <ImGida/InputGroup.hpp>
#include <Lucide/ImGui/ChevronDown.hpp>
#include <Lucide/ImGui/Ellipsis.hpp>
#include "AddonAction.hpp"

bool InputGroupDropdown(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    static std::string filename, query;
    static const char* scope = nullptr;
    bool activated = false;

    auto menu = [&](Icon icon, std::string_view label, const Content& items) {
        DropdownMenu(
            "menu",
            [&](bool open) {
                return AddonAction(theme, scale, "trigger", icon, inlineActionSize, label, open);
            },
            items,
            {
                .width = 128,
                .align = PopoverAlign::End,
                .alignOffset = inlineActionInset,
                .sideOffset = inlineActionInset + 4,
            }
        );
    };

    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 16 * scale);
    (void)InputGroup(
        "file", filename, {.placeholder = "Enter file name"},
        {
            .trailing =
                [&] {
                    menu(Lucide::ImGui::Ellipsis, "", [&] {
                        if (MenuItem("Settings"))
                            activated = true;
                        if (MenuItem("Copy path")) {
                            const auto path = "Documents/" + (filename.empty() ? "example.txt" : filename);
                            ImGui::SetClipboardText(path.c_str());
                        }
                        if (MenuItem("Open location"))
                            activated = true;
                    });
                },
            .trailingWidth = inlineActionSize,
            .addonInset = inlineActionInset,
        }
    );
    (void)InputGroup(
        "query", query, {.placeholder = "Enter search query"},
        {
            .trailing =
                [&] {
                    menu(Lucide::ImGui::ChevronDown, scope ? scope : "Search In...", [&] {
                        for (const char* place : {"Documentation", "Blog Posts", "Changelog"})
                            if (MenuItem(place))
                                scope = place;
                    });
                },
            .trailingWidth = scope ? 128.f : 88.f,
            .addonInset = inlineActionInset,
        }
    );
    ImGui::PopStyleVar();
    return activated;
}
