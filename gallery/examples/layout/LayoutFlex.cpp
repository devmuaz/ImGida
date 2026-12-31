#include <ImGida/Button.hpp>
#include <ImGida/Input.hpp>
#include <ImGida/Layout.hpp>

#include <string>

void LayoutFlex() {
    using namespace ImGida;
    static std::string filter = "In progress";
    Flex(
        "filter",
        {
            {.content = [] { (void)Input("query", filter, {.placeholder = "Filter projects"}); }},
            {.width = 76,
             .content =
                 [] {
                     if (Button("clear", "Clear", {.variant = ButtonVariant::Outline, .width = 76}))
                         filter.clear();
                 }},
        },
        {.minWidth = 140}
    );
}
