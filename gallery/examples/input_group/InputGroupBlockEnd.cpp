#include <ImGida/Field.hpp>
#include <ImGida/InputGroup.hpp>
#include "FooterAction.hpp"
#include "CharacterCount.hpp"

bool InputGroupBlockEnd(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    static std::string amount, comment;
    bool post = false;
    FieldSet("footers", "", [&] {
        Field(
            "price", "Input",
            [&] {
                (void)InputGroup(
                    "amount", amount, {.placeholder = "Enter amount"},
                    {
                        .below = [&] { ImGui::TextColored(theme.mutedText, "USD"); },
                    }
                );
            },
            {.description = "Footer positioned below the input."}
        );

        Field(
            "reply", "Textarea",
            [&] {
                (void)InputGroup(
                    "comment", comment, {.placeholder = "Write a comment..."},
                    {
                        .below =
                            [&] {
                                const int count = CharacterCount(comment);
                                const auto color = count > 280 ? theme.destructive : theme.mutedText;
                                ImGui::AlignTextToFramePadding();
                                ImGui::TextColored(color, "%d/280", count);
                                ImGui::SameLine();
                                ImGui::BeginDisabled(count > 280);
                                post = FooterAction(theme, scale, "post", "Post", 50);
                                ImGui::EndDisabled();
                            },
                        .multilineHeight = 56,
                    }
                );
            },
            {.description = "Footer positioned below the textarea."}
        );
    });
    return post;
}
