#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/HoverCard.hpp>
#include <ImGida/Select.hpp>

namespace ImGida::Tests {
    void SelectAndPreview() {
        Host host;
        int value = -1;
        constexpr Option pages[] = {
            {"variants", "Variants"}, {"icon", "With Icon"}, {"spinner", "With Spinner"}};
        const Content body = [&] {
            (void)Select("page", pages, value, "Pick", 192, {.clearable = true});
        };
        host.Frame(body);
        host.Frame(body);
        host.Click({30, 20}, body);
        host.Frame(body);
        host.io.AddInputCharactersUTF8("with sp");
        for (int i = 0; i < 4; ++i)
            host.Frame(body);
        host.Key(ImGuiKey_Enter, body);
        Check(value == 2, "Select typeahead distinguishes labels with the same first word");
        host.Click({30, 20}, body);
        host.Frame(body);
        host.io.AddInputCharactersUTF8("pic");
        for (int i = 0; i < 4; ++i)
            host.Frame(body);
        host.Key(ImGuiKey_Enter, body);
        Check(value == -1, "Select can restore the empty value");
        bool showing = false;
        const Content hover = [&] {
            showing = false;
            (void)Button("preview", "Hover Here");
            HoverCard("hover", [&] {
                showing = true;
                ImGui::TextUnformatted("Preview");
            });
        };
        host.io.AddMousePosEvent(500, 450);
        host.Frame(hover);
        host.io.AddMousePosEvent(45, 20);
        host.Frame(hover);
        Check(!showing, "hover card waits before opening");
        for (int i = 0; i < 35; ++i)
            host.Frame(hover);
        Check(showing, "hover card opens after delay");
        host.Key(ImGuiKey_Escape, hover);
        Check(!showing, "Escape dismisses a hovered preview");
        for (int i = 0; i < 35; ++i)
            host.Frame(hover);
        Check(!showing, "dismissed hover card waits for a new hover");
    }
} // namespace ImGida::Tests
