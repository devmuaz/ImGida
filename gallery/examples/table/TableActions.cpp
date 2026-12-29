#include <ImGida/Dialog.hpp>
#include <ImGida/DropdownMenu.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>
#include <Lucide/ImGui/Ellipsis.hpp>
#include <ImGida/Table.hpp>
#include <array>
#include <string>
#include <vector>

void TableActions() {
    using namespace ImGida;
    constexpr TableColumn columns[] = {
        {"Product", 164, 139, TableAlign::Left, true},
        {"Price", 72, 93},
        {"Actions", 70, 20, TableAlign::Right},
    };

    struct Product {
        std::string id, name, price;
    };

    static const std::vector<Product> original = {
        {"1", "Wireless Mouse", "$29.99"},
        {"2", "Mechanical Keyboard", "$129.99"},
        {"3", "USB-C Hub", "$49.99"},
    };
    static auto products = original;
    static int nextId = 4;
    static std::string openMenu;
    static bool editing = false;
    static Product draft;
    if (products.empty()) {
        if (Button("restore", "Restore products", {.variant = ButtonVariant::Outline}))
            products = original;
        return;
    }

    std::vector<std::array<std::string_view, 2>> cells(products.size());
    std::vector<TableRow> rows;
    rows.reserve(products.size());
    int duplicate = -1, remove = -1;
    for (int i = 0; i < static_cast<int>(products.size()); ++i) {
        const auto& product = products[i];
        cells[i] = {product.name, product.price};
        rows.push_back(
            {product.id, cells[i],
             [&, i] {
                 DropdownMenu(
                     "actions",
                     [&](bool open) {
                         if (open)
                             openMenu = products[i].id;
                         else if (openMenu == products[i].id)
                             openMenu.clear();
                         return Button(
                             "more", "",
                             {.variant = open ? ButtonVariant::Secondary : ButtonVariant::Ghost,
                              .icon = Lucide::ImGui::Ellipsis}
                         );
                     },
                     [&] {
                         if (MenuItem("Edit")) {
                             draft = products[i];
                             editing = true;
                         }
                         if (MenuItem("Duplicate"))
                             duplicate = i;
                         MenuSeparator();
                         if (MenuItem(
                                 "Delete", nullptr, true, nullptr, {.variant = MenuVariant::Destructive}
                             ))
                             remove = i;
                     },
                     {.width = 128, .align = PopoverAlign::End}
                 );
             },
             openMenu == product.id}
        );
    }
    Table("products", columns, rows, {.maxHeight = 240});

    // Change the local data only after the table has finished using the row views.
    if (duplicate >= 0) {
        auto copy = products[duplicate];
        copy.id = std::to_string(nextId++);
        copy.name += " (copy)";
        products.insert(products.begin() + duplicate + 1, copy);
    }
    if (remove >= 0)
        products.erase(products.begin() + remove);

    Dialog("edit", "Edit product", "", editing, [&] {
        Field("name", "Product", [&] { (void)Input("value", draft.name); });
        Field("price", "Price", [&] { (void)Input("value", draft.price); });
        DialogFooter([&] {
            if (Button("cancel", "Cancel", {.variant = ButtonVariant::Outline}))
                editing = false;
            ImGui::SameLine();
            if (Button("save", "Save")) {
                for (auto& product : products)
                    if (product.id == draft.id)
                        product = draft;
                editing = false;
            }
        });
    });
}
