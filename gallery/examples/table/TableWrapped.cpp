#include <ImGida/Table.hpp>
#include <ImGida/Theme.hpp>

void TableWrapped(const ImGida::Theme& theme, float) {
    using namespace ImGida;
    const TableColumn columns[] = {
        {.label = "Task", .minWidth = 120, .medium = true, .wrap = true},
        {.label = "Notes", .minWidth = 180, .weight = 3, .textColor = theme.mutedText, .wrap = true},
    };
    constexpr std::string_view design[] = {
        "Design review", "Check keyboard navigation and contrast in both light and dark themes."};
    constexpr std::string_view release[] = {"Release notes",
                                            "Summarize the changes.\nInclude a link to the migration guide."};
    const TableRow rows[] = {{"design", design}, {"release", release}};
    Table("tasks", columns, rows);
}
