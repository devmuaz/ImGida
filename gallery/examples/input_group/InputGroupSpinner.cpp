#include <ImGida/InputGroup.hpp>
#include <Lucide/ImGui/Loader.hpp>
#include <ImGida/Spinner.hpp>
#include "AddonText.hpp"

void InputGroupSpinner(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    static std::string query, task, draft, data;
    auto spinner = [&] {
        DrawIcon(SpinnerIcon, 16, theme.mutedText);
    };
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 16 * scale);
    (void)InputGroup(
        "search", query, {.placeholder = "Searching..."},
        {
            .trailing = spinner,
            .trailingWidth = 16,
            .trailingInset = 8,
        }
    );
    (void)InputGroup(
        "process", task, {.placeholder = "Processing..."},
        {
            .leading = spinner,
        }
    );
    (void)InputGroup(
        "save", draft, {.placeholder = "Saving changes..."},
        {
            .trailing =
                [&] {
                    AddonText(theme, "Saving...");
                    ImGui::SameLine();
                    spinner();
                },
            .trailingWidth = AddonTextWidth(theme, scale, "Saving...") + 24,
            .trailingInset = 8,
        }
    );
    (void)InputGroup(
        "refresh", data, {.placeholder = "Refreshing data..."},
        {
            .leading =
                [&] {
                    auto muted = theme;
                    muted.text = theme.mutedText;
                    ThemeScope scope(muted, scale);
                    Spinner(16, Lucide::ImGui::Loader);
                },
            .trailing = [&] { AddonText(theme, "Please wait..."); },
            .trailingWidth = AddonTextWidth(theme, scale, "Please wait..."),
        }
    );
    ImGui::PopStyleVar();
}
