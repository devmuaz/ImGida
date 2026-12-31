#include <ImGida/ImGida.hpp>

static_assert(ImGida::Version == EXPECTED_VERSION);
static_assert(ImGida::VersionMajor == EXPECTED_MAJOR);
static_assert(ImGida::VersionMinor == EXPECTED_MINOR);
static_assert(ImGida::VersionPatch == EXPECTED_PATCH);

int main() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    auto& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.DisplaySize = {640, 480};
    io.Fonts->AddFontDefaultVector();
    io.Fonts->Build();

    ImGui::NewFrame();
    bool visible = false;
    {
        using namespace ImGida;
        auto theme = MakeTheme(Preset::Compact);
        theme.components[Component::Button].background = Color::Hex("#1B5473");
        ThemeScope scope(theme);
        Window(
            "Consumer",
            [&] {
                Stack([&] {
                    Heading("Preferences");
                    (void)Button("save", "Save", {.render = [&](const RenderContext& ctx) {
                                     visible = ctx.visible;
                                     ctx.draw.TextCentered(ctx.bounds, ctx.label, CurrentTheme().text);
                                 }});
                });
            },
            {.size = io.DisplaySize}
        );
    }
    ImGui::Render();
    ImGui::DestroyContext();
    return visible ? 0 : 1;
}
