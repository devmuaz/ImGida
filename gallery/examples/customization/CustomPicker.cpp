#include <ImGida/ImGida.hpp>

void CustomPicker() {
    using namespace ImGida;
    constexpr Option choices[] = {{"low", "Low"}, {"normal", "Normal"}, {"high", "High priority"}};
    static int index = 1;
    auto paint = [](const RenderContext& ctx) {
        const auto& box = ctx.bounds;
        const auto& theme = CurrentTheme();
        const auto color = Color::Hex(
            ctx.label == "Low"      ? "#419780"
            : ctx.label == "Normal" ? "#D99528"
                                    : "#D7495B"
        );
        if (ctx.hovered || ctx.focused)
            ctx.draw.RoundedRect(box, theme.menuHighlight, 5 * ctx.scale);
        ctx.draw.Circle({box.min.x + 13 * ctx.scale, box.Center().y}, 4 * ctx.scale, color);
        ctx.draw.TextCentered({{box.min.x + 16 * ctx.scale, box.min.y}, box.max}, ctx.label, theme.text);
    };
    (void)Select(
        "priority", choices, index, "Priority", 148,
        {.alignSelected = false, .fitPopup = true, .trigger = paint, .item = paint, .footer = [] {
             Caption("Set priority");
         }}
    );
}
