#include <ImGida/ButtonGroup.hpp>
#include <ImGida/Input.hpp>
#include <Lucide/ImGui/ArrowRight.hpp>
#include <ImGida/Select.hpp>

bool ButtonGroupSelect() {
    using namespace ImGida;
    constexpr Option currencies[] = {
        {.id = "usd", .label = "$", .description = "US Dollar"},
        {.id = "eur", .label = "€", .description = "Euro"},
        {.id = "gbp", .label = "£", .description = "British Pound"},
    };
    static int currency = 0;
    static std::string amount;
    ButtonGroup(
        "payment", {
                       [&] {
                           (void)Select(
                               "currency", currencies, currency, "", 49,
                               {
                                   .alignSelected = false,
                                   .popupWidth = 144,
                               }
                           );
                       },
                       [&] { (void)Input("amount", amount, {.placeholder = "10.00", .width = 192}); },
                   }
    );
    ImGui::SameLine();
    return Button("continue", "", {.variant = ButtonVariant::Outline, .icon = Lucide::ImGui::ArrowRight});
}
