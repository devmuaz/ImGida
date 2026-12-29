#include <ImGida/InputGroup.hpp>
#include <Lucide/ImGui/ArrowUp.hpp>
#include <ImGida/Spinner.hpp>
#include <ImGida/Theme.hpp>

void SpinnerInputGroup(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    static std::string message, draft;
    const InputOptions pending{.placeholder = "Send a message...", .disabled = true};
    (void)InputGroup(
        "message", message, pending,
        {
            .trailing = [&] { DrawIcon(SpinnerIcon, 16, theme.mutedText); },
            .trailingWidth = 16,
            .trailingInset = 8,
        }
    );

    ImGui::Spacing();
    (void)InputGroup(
        "draft", draft, pending,
        {
            .below =
                [&] {
                    const float right = ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x;
                    ImGui::BeginGroup();
                    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 4 * scale);
                    DrawIcon(SpinnerIcon, 16, theme.mutedText);
                    ImGui::SameLine();
                    ImGui::TextColored(theme.mutedText, "Validating...");
                    ImGui::EndGroup();
                    ImGui::SameLine(right - theme.metrics.extraSmall.height * scale);
                    (void)Button(
                        "send", "",
                        {
                            .size = Size::ExtraSmall,
                            .radius = Radius::Small,
                            .icon = Lucide::ImGui::ArrowUp,
                        }
                    );
                },
            .multilineHeight = 56,
        }
    );
}
