#include <ImGida/RadioGroup.hpp>

void RadioGroupChoiceCard() {
    using namespace ImGida;
    constexpr Option plans[] = {
        {.id = "plus", .label = "Plus", .description = "For individuals and small teams."},
        {.id = "pro", .label = "Pro", .description = "For growing businesses."},
        {.id = "enterprise", .label = "Enterprise", .description = "For large teams and enterprises."},
    };
    static int selected = 0;
    (void)RadioCards("plan", plans, selected);
}
