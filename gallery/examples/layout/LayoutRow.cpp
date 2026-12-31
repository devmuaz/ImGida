#include <ImGida/Button.hpp>
#include <ImGida/Layout.hpp>
#include <ImGida/Typography.hpp>

void LayoutRow() {
    using namespace ImGida;
    static std::string_view copies = "2";
    Stack({.gap = 6}, [] {
        Caption("Print copies");
        Row({.gap = 6}, [] {
            for (std::string_view count : {"1", "2", "3"}) {
                const auto variant = count == copies ? ButtonVariant::Primary : ButtonVariant::Outline;
                if (Button(count, count, {.variant = variant}))
                    copies = count;
            }
            Spacer(10);
            if (Button("reset", "Reset", {.variant = ButtonVariant::Ghost}))
                copies = "1";
        });
    });
}
