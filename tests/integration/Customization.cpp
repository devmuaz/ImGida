#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"
#include <ImGida/ImGida.hpp>
#include <cmath>

namespace ImGida::Tests {
    // Each face and size has distinct atlas coordinates, even with the same embedded typeface.
    static bool DrewGlyph(ImFont* font, float size, ImWchar letter) {
        const auto* glyph = font->GetFontBaked(size)->FindGlyphNoFallback(letter);
        for (const auto* list : ImGui::GetDrawData()->CmdLists)
            for (const auto& vertex : list->VtxBuffer)
                if (glyph && vertex.uv.x == glyph->U0 && vertex.uv.y == glyph->V0)
                    return true;
        return false;
    }

    static void TitleFonts(Component kind) {
        Host host;
        host.io.BackendFlags |= ImGuiBackendFlags_RendererHasTextures;
        auto theme = LightTheme();
        host.io.Fonts->Clear();
        auto* regular = host.io.Fonts->AddFontDefaultVector();
        theme.mediumFont = host.io.Fonts->AddFontDefaultVector();
        auto* heading = host.io.Fonts->AddFontDefaultVector();
        ImGui::GetStyle().FontSizeBase = 14;
        bool open = true;
        Style style;
        const Content scene = [&] {
            ThemeScope scope(theme);
            if (kind == Component::Dialog)
                Dialog("dialog", "Q", "Z", open, {}, {.style = style});
            else if (kind == Component::AlertDialog)
                (void)AlertDialog("alert", "Q", "Z", open, {.style = style});
            else {
                StyleScope field(Component::Field, style);
                FieldSet("fields", "Q", {}, "Z");
            }
        };
        host.Frame(scene);
        host.Frame(scene);
        Check(DrewGlyph(theme.mediumFont, 16, 'Q'), "title falls back to medium");
        theme.typography.heading = {heading, 32};
        host.Frame(scene);
        Check(DrewGlyph(heading, 16, 'Q'), "title uses the heading face at its own size");
        Check(DrewGlyph(regular, 14, 'Z'), "title leaves the description in the body face");
        style.font = regular;
        host.Frame(scene);
        Check(DrewGlyph(regular, 16, 'Q'), "explicit title style takes precedence");
    }

    void CustomizationInteractions() {
        for (const auto kind : {Component::Dialog, Component::AlertDialog, Component::Field})
            TitleFonts(kind);

        static_assert(Color::Hex("#0f08").y == 1);
        static_assert(Color::Hex("#abc").x == 170.f / 255.f);
        static_assert(!Color::TryHex("#NOTHEX"));
        static_assert(Color::Hex("563AC280").w == 128.f / 255.f);
        Host host;
        auto theme = MakeTheme(Preset::Soft);
        theme.style.height = 38;
        theme.components[Component::Button] = {.height = 40, .radius = 6};
        auto other = theme;
        other.components[Component::Button].height = 80;
        const auto& style = *theme.components.Find(Component::Button);
        Check(style.height == 40, "editing a copied theme changed the original");
        int calls = 0;
        Vec2 point;
        bool disabled = false;
        int presses = 0;
        auto body = [&] {
            ThemeScope scope(theme, 1.5f);
            StyleScope global({.width = 120, .height = 42});
            StyleScope scoped(Component::Button, {.radius = 12});
            presses += Button(
                "button", "Run",
                {.state = disabled ? ButtonState::Disabled : ButtonState::Ready,
                 .render =
                     [&](const RenderContext& ctx) {
                         ++calls;
                         point = ctx.bounds.Center();
                         Check(ctx.component == Component::Button && ctx.label == "Run", "render context");
                         Check(
                             ctx.bounds.Width() == 180 && ctx.bounds.Height() == 66,
                             "logical size and precedence"
                         );
                         Check(
                             CurrentStyle().radius == 12 && ctx.disabled == disabled,
                             "scoped radius and disabled state"
                         );
                         Check(&ctx.draw.Native() == ImGui::GetWindowDrawList(), "native drawing access");
                         ctx.draw.RoundedRect(ctx.bounds, Color::Hex("#283747"), 6);
                         ctx.draw.TextCentered(ctx.bounds, ctx.label, Color::Hex("#fff"));
                     },
                 .style = {.height = 44}}
            );
            Check(&CurrentTheme() == &theme, "theme restored after rendering");
        };
        host.Frame(body);
        Check(calls == 1, "one renderer invocation per visible item");
        host.Click(point, body);
        Check(presses == 1, "custom renderer keeps activation");
        disabled = true;
        host.Click(point, body);
        Check(presses == 1, "disabled custom renderer");
        bool on = false;
        auto custom = [&] {
            const auto control = Behavior::Switch("headless", on, {.width = 200, .height = 40});
            point = control.bounds.Center();
            Check(control.selected == on, "headless state follows the model");
        };
        host.Frame(custom);
        host.Click(point, custom);
        Check(on, "headless activation");
        bool sawHover = false;
        auto nested = [&] {
            StyleScope dim({.opacity = .5f});
            Stack([&] {
                Row([&] {
                    (void)Button(
                        "alpha", "Apply",
                        {.content =
                             [&](const RenderContext& ctx) {
                                 point = ctx.bounds.Center();
                                 sawHover |= ctx.hovered;
                                 Check(
                                     ImGui::GetStyle().Alpha == (ctx.hovered ? .75f : .5f),
                                     "style opacity is inherited once and replaced by state"
                                 );
                             },
                         .style = {.hovered = {.opacity = .75f}}}
                    );
                });
            });
        };
        host.io.AddMousePosEvent(540, 400);
        host.Frame(nested);
        host.io.AddMousePosEvent(point.x, point.y);
        host.Frame(nested);
        Check(sawHover, "content slot receives input");
        int index = 0;
        constexpr Option options[] = {{"a", "A"}, {"b", "A much longer option"}};
        Rect trigger{}, row{};
        int triggered = 0, rendered = 0, footers = 0, changed = 0;
        auto picker = [&] {
            triggered = rendered = footers = 0;
            changed += Select(
                "fit", options, index, "Choose", 0,
                {.alignSelected = false,
                 .fitContent = true,
                 .fitPopup = true,
                 .trigger =
                     [&](const RenderContext& item) {
                         trigger = item.bounds;
                         ++triggered;
                     },
                 .item =
                     [&](const RenderContext& item) {
                         ++rendered;
                         if (item.label == options[1].label)
                             row = item.bounds;
                     },
                 .footer =
                     [&] {
                         ++footers;
                         Caption("Choose an option");
                     }}
            );
            Check(triggered == 1 && rendered <= 2 && footers <= 1, "picker slots submit once");
        };
        host.Frame(picker);
        host.Click(trigger.Center(), picker);
        host.Frame(picker);
        Check(
            rendered == 2 && footers == 1 && row.Width() > trigger.Width(),
            "popup fits longest option independently of trigger"
        );
        host.Click(row.Center(), picker);
        host.Frame(picker);
        Check(index == 1 && changed == 1, "custom rows retain selection");
        int tabCalls = 0;
        host.Frame([&] {
            (void)Tabs(
                "wide", options, index, {.fillWidth = true, .item = [&](const RenderContext& item) {
                                             Check(item.bounds.Width() > 250, "tabs fill the available row");
                                             ++tabCalls;
                                         }}
            );
        });
        Check(tabCalls == 2, "one paint per tab");
        float target = 0, value = 0;
        auto tween = [&] {
            ThemeScope scope(theme);
            value = Animate("example", target);
            Check(Animate("example", target) == value, "animation advances once per frame");
        };
        host.Frame(tween);
        target = 1;
        host.Frame(tween);
        Check(value > 0 && value < 1, "animation interpolates");
        theme.motion.enabled = false;
        host.Frame(tween);
        Check(value == 1, "reduced motion snaps");
    }
} // namespace ImGida::Tests
