#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/Input.hpp>
#include <ImGida/Popover.hpp>

#include <string>

namespace ImGida::Tests {
    void PopoverInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {720 * scale, 500 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        PopoverOptions placement{.width = 160};
        ImVec2 pos{}, size{}, editor{};
        std::string width;
        bool open = false, form = false;
        const Content body = [&] {
            ThemeScope scope(scale == 1.5f ? DarkTheme() : LightTheme(), scale);
            ImGui::SetCursorScreenPos({320 * scale, 300 * scale});
            open = false;
            Popover(
                "panel", "Open",
                [&] {
                    open = true;
                    pos = ImGui::GetWindowPos();
                    size = ImGui::GetWindowSize();
                    if (form) {
                        PopoverHeader("Dimensions", "Set the dimensions for the layer.");
                        (void)Input("width", width);
                        editor = ImGui::GetItemRectMin();
                        ImGui::Dummy({0, 100 * scale});
                    } else {
                        ImGui::Dummy({0, 20 * scale});
                    }
                },
                placement, {.size = Size::Compact, .variant = ButtonVariant::Outline, .width = 80}
            );
        };
        auto show = [&] {
            host.Click({360 * scale, 314 * scale}, body);
            for (int i = 0; i < 5; ++i)
                host.Frame(body);
            Check(open && size.x == placement.width * scale, "popover opens at the requested width");
        };
        host.Frame(body);
        for (auto align : {PopoverAlign::Start, PopoverAlign::Center, PopoverAlign::End}) {
            placement.align = align;
            show();
            const float x = align == PopoverAlign::Start ? 320 : align == PopoverAlign::Center ? 280 : 240;
            Check(
                pos.x == x * scale && pos.y == 332 * scale && size.y == 40 * scale,
                "popover aligns to compact trigger with a four pixel gap"
            );
            host.Key(ImGuiKey_Escape, body);
            host.Frame(body);
            Check(!open, "Escape dismisses the popover");
        }
        placement = {.width = 320};
        form = true;
        show();
        Check(
            pos.x == 200 * scale && pos.y + size.y == 296 * scale && size.y > 168 * scale,
            "popover flips above when its measured form exceeds the space below"
        );
        host.Click({editor.x + 10 * scale, editor.y + 16 * scale}, body);
        host.io.AddInputCharactersUTF8("100%");
        host.Frame(body);
        Check(open && width == "100%", "editing an input keeps the popover open");
        host.Click({10, 10}, body);
        Check(!open, "outside click dismisses the popover");
        show();
        Check(width == "100%", "form values survive reopening");
    }
} // namespace ImGida::Tests
