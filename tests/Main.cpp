#include "Interactions.hpp"

#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <set>
#include <string_view>
#include <type_traits>

using namespace ImGida;
using namespace ImGida::Tests;

namespace {
    void Describe() {
    }

    void Describe(float scale) {
        std::fprintf(stderr, " scale=%gx", scale);
    }

    void Describe(float scale, float width) {
        Describe(scale);
        std::fprintf(stderr, " width=%g", width);
    }

    void Describe(const Theme& theme) {
        const char* name = &theme == &LightTheme() ? "light" : &theme == &DarkTheme() ? "dark" : "custom";
        std::fprintf(stderr, " theme=%s", name);
    }

    void Describe(const Theme& theme, float scale) {
        Describe(theme);
        Describe(scale);
    }

    void Describe(bool combo) {
        std::fprintf(stderr, " control=%s", combo ? "Combobox" : "Command");
    }

    struct ThemeScale {
        const Theme& theme;
        float scale;
    };

    struct Runner {
        std::string_view filter;
        bool list = false;
        std::set<std::string_view> suites;
        int count = 0;

        template <typename... Args>
        void Run(
            const char* suite,
            const char* name,
            void (*test)(Args...),
            std::type_identity_t<Args>... args
        ) {
            if (list) {
                suites.insert(suite);
                return;
            }
            if (!filter.empty() && filter != suite)
                return;

            // Identify the active variant even if Dear ImGui aborts before a check completes.
            std::fprintf(stderr, "[ RUN ] ImGida.%s / %s", suite, name);
            Describe(args...);
            std::fputc('\n', stderr);
            test(args...);
            ++count;
        }

        void Run(
            const char* suite,
            const char* name,
            void (*test)(float),
            std::initializer_list<float> scales
        ) {
            for (float scale : scales)
                Run(suite, name, test, scale);
        }

        void Run(
            const char* suite,
            const char* name,
            void (*test)(const Theme&, float),
            std::initializer_list<ThemeScale> variants
        ) {
            for (const auto& [theme, scale] : variants)
                Run(suite, name, test, theme, scale);
        }
    };
} // namespace

// Keep diagnostic names tied to the functions that actually run.
#define RUN(suite, test, ...) runner.Run(#suite, #test, test __VA_OPT__(, ) __VA_ARGS__)

int main(int argc, char** argv) {
    Runner runner;
    if (argc == 2 && std::string_view(argv[1]) == "--list") {
        runner.list = true;
    } else if (argc == 3 && std::string_view(argv[1]) == "--suite" && argv[2][0] != '\0') {
        runner.filter = argv[2];
    } else if (argc != 1) {
        std::fprintf(stderr, "Usage: %s [--list | --suite NAME]\n", argv[0]);
        return EXIT_FAILURE;
    }

    const std::initializer_list<float> scales{1, 1.5f, 2};
    const std::initializer_list<ThemeScale> themes{{LightTheme(), 1}, {DarkTheme(), 1.5f}, {LightTheme(), 2}};

    RUN(ImGuiInterop, ImGuiInterop);
    RUN(ImGuiInterop, NativePopupAnchors, scales);
    RUN(Icon, Icons);
    RUN(Theme, ThemeScopes);
    RUN(Spinner, SpinnerExamples, scales);
    RUN(Separator, SeparatorLayout, themes);
    RUN(Toggle, ToggleInteractions, themes);
    RUN(Tabs, TabsInteractions, themes);
    RUN(ToggleGroup, ToggleGroupInteractions, themes);
    RUN(Badge, BadgeInteractions, scales);
    RUN(Badge, BadgeLink, scales);
    RUN(Checkbox, CheckboxInteractions, themes);
    RUN(Switch, SwitchInteractions, themes);
    RUN(Label, LabelInteractions);
    RUN(Editors, Editors);
    RUN(Select, SelectTypeahead);
    for (float scale : scales) {
        RUN(Select, SelectInteractions, scale);
        RUN(Combobox, ComboboxInteractions, scale);
        RUN(Combobox, ComboboxDescriptions, scale);
        RUN(RadioGroup, RadioGroupInteractions, scale);
        RUN(Alert, AlertInteractions, scale);
        RUN(Attachment, AttachmentInteractions, scale);
        RUN(Shimmer, ShimmerText, scale);
        RUN(Avatar, AvatarInteractions, scale);
        RUN(Empty, EmptyInteractions, scale);
        RUN(Kbd, KbdInteractions, scale);
        RUN(HoverCard, HoverCardInteractions, scale);
        RUN(Tooltip, TooltipInteractions, scale);
        RUN(Tooltip, PassiveTooltips, scale);
        RUN(Item, ItemInteractions, scale);
        RUN(Marker, MarkerInteractions, scale);
        RUN(Progress, ProgressLayout, scale);
        RUN(DataTable, DataTableInteractions, scale);
        RUN(DataTable, DataTableMenus, scale);
        RUN(Table, TableInteractions, scale);
        RUN(Table, TreeTableInteractions, scale);
        RUN(Table, TableWrapping, scale);
        RUN(Breadcrumb, BreadcrumbInteractions, scale);
        RUN(Command, CommandInteractions, scale);
        RUN(Field, FieldInteractions, scale);
        RUN(Field, FieldGroupLayout, scale);
        RUN(InputOTP, OTPEditing, scale);
        RUN(Popover, PopoverInteractions, scale);
        RUN(InputGroupOverlays, InputGroupPopover, scale);
        RUN(InputGroupOverlays, InputGroupDropdown, scale);
    }
    RUN(InputGroup, InputGroupStates, themes);
    RUN(InputGroup, InputGroupCustomSlots, themes);
    RUN(InputGroup, CopyFieldInteractions, themes);
    RUN(Textarea, TextareaStates, themes);
    RUN(Input, InputStates, themes);
    RUN(Input, InputFocus);
    RUN(Input, BoundedInput);
    RUN(Item, ItemMenu);
    RUN(Filtering, Filtering, false);
    RUN(Filtering, Filtering, true);
    RUN(Combobox, Chips);
    RUN(RadioGroup, Groups);
    RUN(DropdownMenu, Menus);
    RUN(Button, ButtonExamples, {1, 1.5f});
    RUN(Button, ButtonCorners, themes);
    RUN(ButtonGroup, ButtonGroupLayout, {1, 1.5f});
    RUN(ButtonGroup, MixedButtonGroup, {1, 1.5f});
    RUN(ButtonGroup, ButtonGroupInteractions, {1, 1.5f});
    RUN(ButtonGroup, ButtonGroupActions, scales);
    RUN(DropdownMenu, DropdownInteractions, {1, 1.5f});
    for (float scale : scales) {
        RUN(DropdownMenu, DropdownChoices, scale);
        RUN(DropdownMenu, DropdownPlacement, scale);
    }
    RUN(SelectAndPreview, SelectAndPreview);
    RUN(Focus, FocusAppearance, LightTheme());
    RUN(Focus, FocusAppearance, DarkTheme());
    auto custom = LightTheme();
    custom.inputFocusBorder = ImGui::ColorConvertU32ToFloat4(IM_COL32(166, 188, 230, 255));
    RUN(Focus, FocusAppearance, custom);
    RUN(Dialog, DialogLayout, {1, 1.5f});
    RUN(Dialog, DialogCloseControls);
    RUN(Dialog, DialogOptionsInteractions, themes);
    RUN(AlertDialog, AlertDialogInteractions, themes);
    RUN(Menubar, MenubarInteractions, scales);
    RUN(ContextMenu, ContextPlacement, scales);
    RUN(ContextMenu, ContextInteractions, 1, 192);
    RUN(ContextMenu, ContextInteractions, 1, 144);
    RUN(ContextMenu, ContextInteractions, 1.5f, 192);
    RUN(Layout, LayoutInteractions);
    RUN(Customization, CustomizationInteractions);
    RUN(Patterns, PatternsInteractions);
    RUN(Modals, Modals);

    if (runner.list) {
        for (const auto suite : runner.suites)
            std::puts(suite.data());
        return EXIT_SUCCESS;
    }
    if (!runner.filter.empty() && runner.count == 0) {
        std::fprintf(stderr, "Unknown suite '%s'. Use --list to see available suites.\n", argv[2]);
        return EXIT_FAILURE;
    }
    std::printf("Passed %d interaction case%s.\n", runner.count, runner.count == 1 ? "" : "s");
    return EXIT_SUCCESS;
}

#undef RUN
