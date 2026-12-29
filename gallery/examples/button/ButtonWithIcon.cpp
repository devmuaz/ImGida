#include <ImGida/Button.hpp>
#include <Lucide/ImGui/GitBranch.hpp>
#include <Lucide/ImGui/GitFork.hpp>

bool ButtonWithIcon() {
    using namespace ImGida;
    bool branch = Button(
        "branch", "New Branch",
        {
            .variant = ButtonVariant::Outline,
            .icon = Lucide::ImGui::GitBranch,
        }
    );
    ImGui::SameLine();
    bool fork = Button(
        "fork", "Fork",
        {
            .variant = ButtonVariant::Outline,
            .icon = Lucide::ImGui::GitFork,
            .iconPosition = IconPosition::Trailing,
        }
    );
    return branch || fork;
}
