#include <ImGida/Typography.hpp>

void TypographyCode(const ImGida::Theme&, float, ImFont* codeFont) {
    using namespace ImGida;
    Text("Build the project");
    Code(
        "cmake --preset dev\ncmake --build --preset dev",
        {
            .align = Alignment::Stretch,
            .style = {.padding = Padding{12, 10}, .font = codeFont},
        }
    );
}
