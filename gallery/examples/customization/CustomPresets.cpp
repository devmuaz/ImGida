#include <ImGida/ImGida.hpp>

void CustomPresets() {
    using namespace ImGida;
    static int index = 2;
    static bool sync = true;
    constexpr Option choices[] = {
        {"default", "Default"}, {"compact", "Compact"},       {"soft", "Soft"},
        {"minimal", "Minimal"}, {"industrial", "Industrial"}, {"contrast", "High contrast"}};
    Stack({.gap = 12}, [&] {
        (void)Select("preset", choices, index);
        auto theme = MakeTheme(static_cast<Preset>(index), CurrentTheme().canvas.x < .5f);
        ThemeScope scope(theme, CurrentScale());
        Card("workspace", [&] {
            Stack([&] {
                Heading("Project files");
                (void)SwitchField(
                    "sync", "Sync on save", sync,
                    {.description = "Update shared copies automatically.", .fullRow = true}
                );
                (void)Button("apply", "Apply changes");
            });
        });
    });
}
