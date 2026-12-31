#include <ImGida/Layout.hpp>
#include <ImGida/Typography.hpp>

void LayoutScrollArea() {
    using namespace ImGida;
    Card("languages", [] {
        Heading("Languages");
        ScrollArea(
            "list",
            [] {
                for (const auto language : {"Arabic", "English", "French", "German", "Hindi", "Italian",
                                            "Japanese", "Korean", "Mandarin", "Spanish", "Turkish"})
                    Text(language);
            },
            {.height = 130}
        );
    });
}
