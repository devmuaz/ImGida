#include <ImGida/Field.hpp>
#include <ImGida/Tabs.hpp>
#include <ImGida/Theme.hpp>

void TabsOverview(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    constexpr Option tabs[] = {
        {"overview", "Overview"},
        {"analytics", "Analytics"},
        {"reports", "Reports"},
        {"settings", "Settings"},
    };

    struct Panel {
        const char* description;
        const char* detail;
    };

    constexpr Panel panels[] = {
        {"View your key metrics and recent project activity. Track progress across all your active projects.",
         "You have 12 active projects and 3 pending tasks."},
        {"Track performance and user engagement metrics. Monitor trends and identify growth opportunities.",
         "Page views are up 25% compared to last month."},
        {"Generate and download your detailed reports. Export data in multiple formats for analysis.",
         "You have 5 reports ready and available to export."},
        {"Manage your account preferences and options. Customize your experience to fit your needs.",
         "Configure notifications, security, and themes."},
    };
    static int selected = 0;
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 8 * scale);
    (void)Tabs("dashboard", tabs, selected);
    ImGui::PopStyleVar();

    const float pad = 16 * scale;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {pad, pad + scale});
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 14 * scale);
    ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, scale);
    ImGui::PushStyleColor(ImGuiCol_ChildBg, theme.surface);
    ImGui::PushStyleColor(ImGuiCol_Border, theme.border);
    if (ImGui::BeginChild(
            "panel", {0, 0},
            ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysAutoResize,
            ImGuiWindowFlags_NoScrollbar
        )) {
        ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 8 * scale);
        ImGui::PushFont(theme.mediumFont, 16);
        ImGui::TextUnformatted(tabs[selected].label);
        ImGui::PopFont();
        ImGui::PopStyleVar();
        ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, pad);
        FieldDescription(panels[selected].description);
        FieldDescription(panels[selected].detail);
        ImGui::PopStyleVar();
    }
    ImGui::EndChild();
    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar(3);
}
