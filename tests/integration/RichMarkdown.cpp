#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/integrations/RichMarkdown.hpp>

int main() {
    using namespace ImGida;
    using Tests::Check;
    Tests::Host host;
    host.Frame([] {
        const auto start = ImGui::GetCursorPosY();
        Markdown("");
        Check(ImGui::GetCursorPosY() == start, "empty Markdown occupies no space");
        Markdown("**Unformatted**");
        Check(ImGui::GetCursorPosY() > start, "a missing RichMd context falls back to a paragraph");
    });

    RichMd::MarkdownOptions options;
    auto& fonts = options.fontOptions;
    fonts.regularFont = fonts.boldFont = fonts.italicFont = fonts.boldItalicFont = fonts.codeFont =
        host.io.Fonts->Fonts[0];
    options.callbacks.OnImage = {};
    auto* context = RichMd::CreateContext(options);
    auto& style = RichMd::GetStyle();
    style.listItemGap = .75f;
    style.linkColor = {0, 0, 0, .5f};
    style.admonitionColors[1] = {0, 0, 0, .6f};
    for (const auto& theme : {LightTheme(), DarkTheme()}) {
        host.Frame([&] {
            ThemeScope scope(theme);
            Markdown("## Notes\n\n- **One**\n- [Two](https://example.org)", {.tip = theme.text});
            Check(ImGui::GetItemRectSize().y > 2 * ImGui::GetFontSize(), "Markdown groups multiple lines");
            Check(
                RichMd::GetCurrentContext() == context && style.listItemGap == .75f &&
                    style.linkColor.w == .5f && style.admonitionColors[1].w == .6f,
                "Markdown restores the host context's colors and spacing"
            );
        });
    }
    RichMd::DestroyContext(context);
}
