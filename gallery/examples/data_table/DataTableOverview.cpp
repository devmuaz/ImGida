#include <ImGida/DataTable.hpp>
#include <ImGida/Dialog.hpp>
#include <ImGida/DropdownMenu.hpp>

void DataTableOverview() {
    using namespace ImGida;
    static const DataTableColumn columns[] = {
        {"Status", 100, 21},
        {.label = "Email", .minWidth = 210, .weight = 70, .sortable = true},
        {"Amount", 88, 15, TableAlign::Right},
    };
    static constexpr std::string_view cells[][3] = {
        {"Success", "ken99@example.com", "$316.00"},          {"Success", "abe45@example.com", "$242.00"},
        {"Processing", "monserrat44@example.com", "$837.00"}, {"Success", "silas22@example.com", "$874.00"},
        {"Failed", "carmella@example.com", "$721.00"},
    };
    static constexpr DataTableRow rows[] = {
        {"m5gr84i9", cells[0]}, {"3u1reuv4", cells[1]}, {"derv1ws0", cells[2]},
        {"5kma53ae", cells[3]}, {"bhqecj4p", cells[4]},
    };
    static DataTableState state;
    static const DataTableRow* active = nullptr;
    static bool customer = false, open = false;
    DataTable(
        "payments", columns, rows, state,
        {
            .filterColumn = 1,
            .filterPlaceholder = "Filter emails...",
            .actions =
                [](const DataTableRow& row) {
                    MenuLabel("Actions");
                    if (MenuItem("Copy payment ID"))
                        ImGui::SetClipboardText(std::string(row.id).c_str());
                    MenuSeparator();
                    const bool viewCustomer = MenuItem("View customer");
                    if (MenuItem("View payment details") || viewCustomer) {
                        active = &row;
                        customer = viewCustomer;
                        open = true;
                    }
                },
        }
    );
    if (active)
        Dialog("details", customer ? "Customer" : "Payment details", active->cells[1], open, [] {
            if (!customer) {
                DialogParagraph("Payment ID  " + std::string(active->id));
                DialogParagraph(std::string(active->cells[2]) + "  ·  " + std::string(active->cells[0]));
            }
            DialogFooter([] {
                if (Button("close", "Close"))
                    open = false;
            });
        });
}
