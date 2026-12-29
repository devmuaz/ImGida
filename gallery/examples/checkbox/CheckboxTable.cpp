#include <ImGida/Checkbox.hpp>
#include <ImGida/Theme.hpp>
#include <algorithm>

void CheckboxTable(const ImGida::Theme& theme, float scale) {
    struct User {
        const char* name;
        const char* email;
        const char* role;
        bool selected;
    };

    static User users[] = {
        {"Sarah Chen", "sarah.chen@example.com", "Admin", true},
        {"Marcus Rodriguez", "marcus.rodriguez@example.com", "User", false},
        {"Priya Patel", "priya.patel@example.com", "User", false},
        {"David Kim", "david.kim@example.com", "Editor", false},
    };

    const float width = 574 * scale;
    const float room = std::max(1.f, ImGui::GetContentRegionAvail().x - 16 * scale);
    const float height = room < width ? 206 * scale : 0;
    ImGuiTableFlags flags = ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_PadOuterX;
    if (room < width)
        flags |= ImGuiTableFlags_ScrollX;

    ImGui::PushStyleColor(ImGuiCol_TableBorderLight, theme.border);
    ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, {8 * scale, 2 * scale});
    ImGui::PushStyleVarY(ImGuiStyleVar_FramePadding, 9 * scale);
    if (ImGui::BeginTable("users", 4, flags, {std::min(width, room), height}, width)) {
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 16 * scale);
        ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthFixed, 159 * scale);
        ImGui::TableSetupColumn("Email", ImGuiTableColumnFlags_WidthFixed, 276 * scale);
        ImGui::TableSetupColumn("Role", ImGuiTableColumnFlags_WidthStretch);

        auto cell = [](const char* text = nullptr) {
            ImGui::TableNextColumn();
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted(text ? text : ImGui::TableGetColumnName());
        };

        ImGui::TableNextColumn();
        bool all = std::ranges::all_of(users, &User::selected);
        if (ImGida::Checkbox("all", "", all)) {
            for (auto& user : users)
                user.selected = all;
        }
        ImGui::PushFont(theme.mediumFont, 0);
        for (int i = 1; i < ImGui::TableGetColumnCount(); ++i)
            cell();
        ImGui::PopFont();

        for (auto& user : users) {
            ImGui::TableNextColumn();
            (void)ImGida::Checkbox(user.email, "", user.selected);
            if (user.selected) {
                ImGui::TableSetBgColor(
                    ImGuiTableBgTarget_RowBg0, ImGui::GetColorU32(theme.neutral.resting.background)
                );
            }
            ImGui::PushFont(theme.mediumFont, 0);
            cell(user.name);
            ImGui::PopFont();
            cell(user.email);
            cell(user.role);
        }
        ImGui::EndTable();
    }
    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor();
}
