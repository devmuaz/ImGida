#include <ImGida/ImGida.hpp>

void CustomStyles() {
    using namespace ImGida;
    auto theme = CurrentTheme();
    theme.components[Component::Button] = {.radius = 16,
                                           .background = Color::Hex("#105B57"),
                                           .foreground = Color::Hex("#fff"),
                                           .animated = true,
                                           .hovered = {.background = Color::Hex("#0C7770")},
                                           .pressed = {.background = Color::Hex("#083D3A")}};
    ThemeScope scope(theme, CurrentScale());
    Row([&] {
        (void)Button("save", "Save");
        Styled(Component::Button, {.radius = 5}, [&] {
            (void)Button("draft", "Save draft");
            (void)Button(
                "publish", "Publish",
                {.style = {.background = Color::Hex("#5A40AB"),
                           .hovered = {.background = Color::Hex("#785ACC")}}}
            );
        });
    });
}
