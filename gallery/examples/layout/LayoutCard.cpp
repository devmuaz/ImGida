#include <ImGida/Layout.hpp>
#include <ImGida/Progress.hpp>
#include <ImGida/Typography.hpp>

void LayoutCard() {
    using namespace ImGida;
    Card("storage", [] {
        Heading("Team storage");
        Container(
            "meter",
            [] {
                Progress(.68f);
                Caption("68 GB of 100 GB used");
            },
            {.padding = {0, 4}}
        );
        Panel(
            "retention", [] { Text("Deleted files stay in the trash for 30 days."); },
            {.padding = {10, 6}, .style = {.background = CurrentTheme().neutral.resting.background}}
        );
    });
}
