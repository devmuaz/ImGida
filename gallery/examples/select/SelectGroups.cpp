#include <ImGida/Select.hpp>

void SelectGroups() {
    constexpr ImGida::Option produce[] = {
        {"apple", "Apple", false, "Fruits"},           {"banana", "Banana", false, "Fruits"},
        {"berry", "Blueberry", false, "Fruits"},       {"carrot", "Carrot", false, "Vegetables"},
        {"broccoli", "Broccoli", false, "Vegetables"}, {"spinach", "Spinach", false, "Vegetables"},
    };
    static int selection = -1;
    (void)ImGida::Select("produce", produce, selection, "Select a fruit", 192, {.groupSeparators = true});
}
