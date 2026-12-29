#include <ImGida/Table.hpp>
#include <array>

static void Invoices(std::size_t count) {
    using namespace ImGida;
    constexpr TableColumn columns[] = {
        {"Invoice", 69, 31, TableAlign::Left, true},
        {"Status", 71, 49},
        {"Method", 107, 93},
        {"Amount", 86, 52, TableAlign::Right},
    };
    constexpr std::string_view invoices[][4] = {
        {"INV001", "Paid", "Credit Card", "$250.00"},     {"INV002", "Pending", "PayPal", "$150.00"},
        {"INV003", "Unpaid", "Bank Transfer", "$350.00"}, {"INV004", "Paid", "Credit Card", "$450.00"},
        {"INV005", "Paid", "PayPal", "$550.00"},          {"INV006", "Pending", "Bank Transfer", "$200.00"},
        {"INV007", "Unpaid", "Credit Card", "$300.00"},
    };
    std::array<TableRow, std::size(invoices)> rows;
    for (std::size_t i = 0; i < rows.size(); ++i)
        rows[i] = {invoices[i][0], invoices[i]};

    // The sample footer stays the same for both subsets.
    constexpr std::string_view footer[] = {"Total", "", "", "$2,500.00"};
    Table(
        "invoices", columns, std::span(rows).first(count),
        {.footer = footer, .caption = "A list of your recent invoices."}
    );
}
