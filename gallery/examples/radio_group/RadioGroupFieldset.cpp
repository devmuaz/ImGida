#include <ImGida/Field.hpp>
#include <ImGida/RadioGroup.hpp>

void RadioGroupFieldset() {
    using namespace ImGida;
    static int plan = 0;
    FieldSet(
        "subscription", "Subscription Plan",
        [] {
            constexpr Option plans[] = {
                {"month", "Monthly ($9.99/month)"},
                {"year", "Yearly ($99.99/year)"},
                {"life", "Lifetime ($299.99)"},
            };
            (void)RadioGroup("plan", plans, plan);
        },
        "Yearly and lifetime plans offer significant savings."
    );
}
