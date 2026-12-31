#include <ImGida/ImGida.hpp>

bool CustomRenderer() {
    using namespace ImGida;
    return Button(
        "deploy", "Deploy release",
        {.render =
             [](const RenderContext& ctx) {
                 const auto box = ctx.bounds;
                 const float s = ctx.scale;
                 const auto ink = Color::Hex("#D2FFF1");
                 ctx.draw.RoundedRect(
                     box,
                     Color::Hex(
                         ctx.pressed   ? "#05362D"
                         : ctx.hovered ? "#125A50"
                                       : "#0D4139"
                     ),
                     7 * s
                 );
                 ctx.draw.Outline(box.Inset(s), ctx.focused ? ink : Color::Hex("#1F816A"), 7 * s, s);
                 ctx.draw.Circle({box.min.x + 18 * s, box.Center().y}, 4 * s, Color::Hex("#61EAB5"));
                 ctx.draw.TextCentered(box, ctx.label, ink);
             },
         .style = {.width = 184, .height = 44}}
    );
}
