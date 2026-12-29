#include <ImGida/ButtonGroup.hpp>
#include <ImGida/Label.hpp>
#include <Lucide/ImGui/Bot.hpp>
#include <Lucide/ImGui/ChevronDown.hpp>
#include <ImGida/Popover.hpp>
#include <ImGida/Textarea.hpp>
#include <ImGida/Theme.hpp>

bool ButtonGroupPopover(const ImGida::Theme& theme, float) {
    using namespace ImGida;
    static std::string task;
    auto compose = [&] {
        Label("Start a new task with Copilot");
        ImGui::TextColored(theme.mutedText, "Describe your task in natural language.");
        ImGui::Spacing();
        (void)Textarea("task", task, {.placeholder = "I need to..."});
        ImGui::Spacing();
        ImGui::TextColored(theme.mutedText, "Copilot will open a pull request for review.");
    };

    bool clicked = false;
    ButtonGroup(
        "assistant", {
                         [&] {
                             clicked = Button(
                                 "start", "Copilot",
                                 {
                                     .variant = ButtonVariant::Outline,
                                     .icon = Lucide::ImGui::Bot,
                                 }
                             );
                         },
                         [&] { Popover("options", "", compose, 288, Lucide::ImGui::ChevronDown); },
                     }
    );
    return clicked;
}
