#include <ImGida/Typography.hpp>

void TypographyAlignment() {
    using namespace ImGida;
    Caption("Friday");
    Heading("Studio opening", {.align = Alignment::Center});
    Paragraph("Join us for coffee and conversation.", {.align = Alignment::Center, .lineHeight = 24});
    Caption("10 AM, Baghdad", {.align = Alignment::End});
}
