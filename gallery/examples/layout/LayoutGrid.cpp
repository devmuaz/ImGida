#include <ImGida/Layout.hpp>
#include <ImGida/Typography.hpp>

void LayoutGrid() {
    using namespace ImGida;
    Grid("activity", {.columns = 2, .minWidth = 148, .gap = 12}, [] {
        Card("views", [] {
            Caption("Page views");
            Heading("3,740");
        });
        Card("visits", [] {
            Caption("Visitors");
            Heading("1,508");
        });
        Card("subscribers", [] {
            Caption("New subscribers");
            Heading("82");
        });
        Card("conversion", [] {
            Caption("Conversion");
            Heading("5.44%");
        });
    });
}
