#include <ImGida/ButtonGroup.hpp>
#include <ImGida/InputGroup.hpp>
#include <Lucide/ImGui/AudioLines.hpp>
#include <Lucide/ImGui/Plus.hpp>
#include <ImGida/Theme.hpp>

bool ButtonGroupNested(const ImGida::Theme& theme, float) {
    using namespace ImGida;
    static std::string message;
    constexpr Option tools[] = {{.id = "add", .label = "", .icon = Lucide::ImGui::Plus}};
    const int action = ButtonGroup("tools", tools);
    ImGui::SameLine();
    (void)InputGroup(
        "message", message, {.placeholder = "Send a message..."},
        {
            .trailing = [&] { DrawIcon(Lucide::ImGui::AudioLines, 16, theme.mutedText); },
            .trailingWidth = 16,
            .trailingInset = 8,
        }
    );
    return action == 0;
}
