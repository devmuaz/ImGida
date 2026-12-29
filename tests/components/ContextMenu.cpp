#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/ContextMenu.hpp>
#include <ImGida/Menu.hpp>

#include <algorithm>

namespace ImGida::Tests {
    void ContextPlacement(float scale) {
        Host host;
        host.io.DisplaySize = {640 * scale, 480 * scale};
        ImGui::GetStyle().FontScaleDpi = scale;
        ContextMenuOptions options{.width = 144};
        bool open = false;
        ImVec2 pos{}, size{};
        const Content body = [&] {
            ThemeScope theme(LightTheme(), scale);
            open = false;
            ContextMenuArea(
                "area", "Right click here",
                [&] {
                    open = true;
                    pos = ImGui::GetWindowPos();
                    size = ImGui::GetWindowSize();
                    (void)MenuItem("Back");
                    (void)MenuItem("Forward");
                    (void)MenuItem("Reload");
                },
                {610, 450}, options
            );
        };
        host.Frame(body);
        host.Frame(body);
        using Side = ContextMenuSide;
        using Align = ContextMenuAlign;
        const auto place = [&](Side side, Align align, ImVec2 anchor, ImVec2 expected) {
            options.side = side;
            options.align = align;
            host.Click({anchor.x * scale, anchor.y * scale}, body, ImGuiMouseButton_Right);
            for (int i = 0; i < 3; ++i)
                host.Frame(body);
            Check(open && size.x == 144 * scale && size.y == 92 * scale, "context panel dimensions");
            Check(pos.x == expected.x * scale && pos.y == expected.y * scale, "context side and alignment");
            host.Key(ImGuiKey_Escape, body);
            host.Frame(body);
            Check(!open, "Escape closes positioned context menu");
        };
        place(Side::Top, Align::Start, {300, 230}, {300, 134});
        place(Side::Right, Align::Center, {300, 230}, {304, 184});
        place(Side::Bottom, Align::End, {300, 230}, {156, 234});
        place(Side::Left, Align::Start, {300, 230}, {152, 230});
        place(Side::Top, Align::Start, {30, 30}, {30, 34});
        place(Side::Right, Align::Start, {580, 420}, {432, 328});
        options.sideOffset = 10;
        place(Side::Bottom, Align::Center, {300, 230}, {228, 240});
    }

    void ContextInteractions(float scale, float width) {
        Host host;
        bool checked = false, open = false, child = false, chosen = false;
        int selected = 0;
        ImVec2 checkPos{}, radioPos{}, subPos{}, panel{}, childPos{}, childSize{};
        bool parentHighlight = false, childHighlight = false;
        const auto center = []() {
            auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
            return ImVec2{(a.x + b.x) / 2, (a.y + b.y) / 2};
        };
        const auto highlighted = [](int first) {
            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const auto fill = ImGui::GetColorU32(LightTheme().menuHighlight);
            return std::any_of(vertices.begin() + first, vertices.end(), [fill](const ImDrawVert& v) {
                return v.col == fill;
            });
        };
        const Content body = [&] {
            ThemeScope theme(LightTheme(), scale);
            open = child = false;
            ContextMenuArea(
                "area", "Right click here",
                [&] {
                    open = true;
                    panel = ImGui::GetWindowPos();
                    Check(
                        ImGui::GetWindowWidth() == width * scale, "context menu matches the reference width"
                    );
                    (void)MenuItem("Forward", nullptr, false);
                    (void)MenuItem("Bookmarks", nullptr, true, &checked);
                    checkPos = center();
                    Check(ImGui::GetItemRectSize().y == 28 * scale, "menu choice height");
                    (void)MenuRadioItem("Desktop", selected, 1);
                    radioPos = center();
                    subPos = ImGui::GetCursorScreenPos();
                    subPos.x += 24 * scale;
                    subPos.y += 14 * scale;
                    const int triggerStart = ImGui::GetWindowDrawList()->VtxBuffer.Size;
                    Submenu("More", [&] {
                        child = true;
                        childPos = ImGui::GetWindowPos();
                        childSize = ImGui::GetWindowSize();
                        const int itemStart = ImGui::GetWindowDrawList()->VtxBuffer.Size;
                        if (MenuItem("Delete"))
                            chosen = true;
                        childHighlight = highlighted(itemStart);
                    });
                    parentHighlight = highlighted(triggerStart);
                    MenuSeparator();
                    MenuLabel("Actions");
                    if (MenuItem("Reload"))
                        chosen = true;
                },
                {320, 180}, width
            );
        };
        host.Frame(body);
        host.Frame(body);
        host.Click({45, 45}, body, ImGuiMouseButton_Right);
        host.Frame(body);
        Check(open, "right-click opens context menu");
        host.Click(checkPos, body);
        Check(checked && open, "checkbox item stays open");
        host.Click(radioPos, body);
        Check(selected == 1 && open, "radio item stays open");
        host.io.AddMousePosEvent(subPos.x, subPos.y);
        for (int i = 0; i < 12; ++i)
            host.Frame(body);
        Check(child && parentHighlight, "pointer highlights the submenu trigger");
        Check(
            childSize.x == std::min(width, 176.f) * scale && childSize.y == 36 * scale,
            "nested context menu dimensions"
        );
        Check(
            childPos.x == panel.x + (width - 4) * scale && childPos.y == subPos.y - 10 * scale,
            "nested context menu overlaps by four and opens four pixels below the trigger top"
        );
        host.io.AddMousePosEvent(childPos.x + 20 * scale, childPos.y + 18 * scale);
        host.Frame(body);
        host.Frame(body);
        Check(
            child && childHighlight && !parentHighlight, "hover highlight follows the pointer into the child"
        );
        host.Key(ImGuiKey_Escape, body);
        host.io.AddMousePosEvent(checkPos.x, checkPos.y);
        host.Frame(body);
        Check(open && !child, "Escape dismisses only the submenu");
        host.io.AddInputCharactersUTF8("rel");
        for (int i = 0; i < 4; ++i)
            host.Frame(body);
        host.Key(ImGuiKey_Enter, body);
        host.Frame(body);
        Check(chosen && !open, "typeahead and Enter invoke a menu action");
        host.Click({45, 45}, body);
        host.io.AddKeyEvent(ImGuiMod_Shift, true);
        host.Key(ImGuiKey_F10, body);
        host.io.AddKeyEvent(ImGuiMod_Shift, false);
        host.Frame(body);
        Check(open, "Shift+F10 opens the focused target");
        host.Click({545, 415}, body);
        Check(!open, "outside click dismisses context menu");
    }
} // namespace ImGida::Tests
