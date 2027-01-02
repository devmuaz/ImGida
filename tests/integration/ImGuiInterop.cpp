// Model the three-argument Windows SDK macro on every platform.
#define RGB(r, g, b) ((r) | ((g) << 8) | ((b) << 16))
#include <ImGida/Types.hpp>
static_assert(RGB(1, 2, 3) == 0x030201);
static_assert(ImGida::Color::FromRGB(0xFF0000, .5f).w == .5f);
static_assert(ImGida::Color::Hex("#00ff00").y == 1.f);
#undef RGB
static_assert(ImGida::Color::RGB(0xFF0000).x == 1.f);

#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Clipboard.hpp>
#include <ImGida/ContextMenu.hpp>
#include <ImGida/DropdownMenu.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/Popover.hpp>

#include <string>

namespace ImGida::Tests {
    static void ClipboardWriter() {
        std::string clipboard;
        Host host;
        auto& platform = ImGui::GetPlatformIO();
        platform.Platform_SetClipboardTextFn = nullptr;
        Check(!CanCopyToClipboard() && !CopyToClipboard("text"), "copy needs a host clipboard writer");
        platform.Platform_ClipboardUserData = &clipboard;
        platform.Platform_SetClipboardTextFn = [](ImGuiContext*, const char* text) {
            *static_cast<std::string*>(ImGui::GetPlatformIO().Platform_ClipboardUserData) = text;
        };
        constexpr std::string_view text = "one\ncafé";
        const std::string source = std::string(text) + " trailing";
        Check(CanCopyToClipboard(), "copy detects the installed writer");
        Check(
            CopyToClipboard(std::string_view(source).substr(0, text.size())) && clipboard == text,
            "copy sends exactly the borrowed multiline UTF-8 range"
        );
        Check(
            !CopyToClipboard({}) && !CopyToClipboard({"a\0b", 3}) && clipboard == text,
            "empty and embedded-null ranges leave the clipboard untouched"
        );
    }

    void ImGuiInterop() {
        ClipboardWriter();
        Host host;
        bool disabled = false, inside = false, outside = false;
        ImVec2 fieldPoint{}, hostPoint{};
        const Content body = [&] {
            const ImGuiID hostId = ImGui::GetID("Enabled");
            Field(
                "updates", "Updates",
                [&] {
                    ImGui::Checkbox("Enabled", &inside);
                    Check(ImGui::GetItemID() != hostId, "field scopes the embedded ImGui control");
                    fieldPoint = ImGui::GetItemRectMin();
                },
                {.disabled = disabled}
            );
            ImGui::Checkbox("Enabled", &outside);
            Check(ImGui::GetItemID() == hostId, "field restores the host control's ID scope");
            hostPoint = ImGui::GetItemRectMin();
        };
        host.Frame(body);
        host.Click({fieldPoint.x + 5, fieldPoint.y + 5}, body);
        Check(inside && !outside, "embedded ImGui checkbox activates independently");
        disabled = true;
        host.Click({fieldPoint.x + 5, fieldPoint.y + 5}, body);
        Check(inside, "embedded ImGui checkbox inherits disabled state");
        host.Click({hostPoint.x + 5, hostPoint.y + 5}, body);
        Check(inside && outside, "host checkbox stays interactive after a disabled field");
    }

    void NativePopupAnchors(float scale) {
        Host host;
        host.io.DisplaySize = {640 * scale, 480 * scale};
        enum class Panel { Popover, Dropdown, Context };
        Panel active = Panel::Popover;
        bool open = false;
        ImVec2 pos{}, size{};
        const ImVec2 anchor{200 * scale, 80 * scale};
        const ImVec2 center{240 * scale, 96 * scale};
        const Content panel = [&] {
            open = true;
            pos = ImGui::GetWindowPos();
            size = ImGui::GetWindowSize();
            ImGui::TextUnformatted("Details");
        };
        const Content body = [&] {
            ThemeScope theme(LightTheme(), scale);
            open = false;
            ImGui::SetCursorScreenPos(anchor);
            const bool clicked = ImGui::Button("Inspect", {80 * scale, 32 * scale});
            switch (active) {
            case Panel::Popover:
                PopoverAtLastItem("details", clicked, panel, 192);
                break;
            case Panel::Dropdown:
                DropdownMenuAtLastItem("actions", clicked, panel);
                break;
            case Panel::Context:
                ContextMenu("context", panel, 144);
                break;
            }
        };
        for (auto kind : {Panel::Popover, Panel::Dropdown, Panel::Context}) {
            active = kind;
            host.Frame(body);
            Check(!open, "submitting a native anchor leaves its popup closed");
            const bool context = kind == Panel::Context;
            host.Click(center, body, context ? ImGuiMouseButton_Right : ImGuiMouseButton_Left);
            for (int i = 0; i < 4; ++i)
                host.Frame(body);
            Check(open, "popup stays open after the native trigger's activation frame");
            if (context)
                Check(
                    pos.x == center.x && pos.y == center.y + 4 * scale && size.x == 144 * scale,
                    "native context menu follows the pointer and requested width"
                );
            else {
                Check(pos.y == anchor.y + 36 * scale, "popup clears the bottom of the native button");
                if (kind == Panel::Popover)
                    Check(
                        size.x == 192 * scale && pos.x + size.x / 2 == center.x,
                        "width-only popover centers on the native button"
                    );
                else
                    Check(
                        pos.x == anchor.x && size.x == 160 * scale,
                        "dropdown aligns to the native button's start edge"
                    );
            }
            host.Key(ImGuiKey_Escape, body);
            host.Frame(body);
            Check(!open, "Escape dismisses the native anchor's popup");
        }
    }
} // namespace ImGida::Tests
