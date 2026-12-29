#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>
#include <ImGida/Label.hpp>

#include <string>

namespace ImGida::Tests {
    void LabelInteractions() {
        Host host;
        std::string email, name;
        int presses = 0;
        ImVec2 firstLine, secondLine, disabled, fieldLabel;
        const Content body = [&] {
            const float line = ImGui::GetFontSize();
            const auto start = ImGui::GetCursorScreenPos();
            Check(!Label("") && ImGui::GetCursorScreenPos().y == start.y, "empty label takes no space");
            if (Label("Email address\nfor account ##2")) {
                ++presses;
                ImGui::SetKeyboardFocusHere();
            }
            const auto bounds = ImGui::GetItemRectSize();
            Check(
                bounds.y > 2 * line && bounds.x >= ImGui::CalcTextSize("for account ##2").x,
                "multiline label keeps leading and literal hashes"
            );
            firstLine = {start.x + 5, start.y + line / 2};
            secondLine = {start.x + 5, start.y + bounds.y - line / 2};
            (void)Input("email", email);
            disabled = ImGui::GetCursorScreenPos();
            disabled.x += 5;
            disabled.y += line / 2;
            Check(!Label("Locked", true), "disabled label ignores presses");
            Check(ImGui::GetItemRectSize().y == line, "single line label stays compact");
            fieldLabel = {start.x + 5, ImGui::GetCursorScreenPos().y + line / 2};
            Field("profile", "Name", [&] { (void)Input("name", name); });
        };
        host.Frame(body);
        host.Click(firstLine, body);
        host.io.AddInputCharactersUTF8("alex");
        host.Frame(body);
        Check(presses == 1 && email == "alex", "pressing the label focuses its editor once");
        host.Click(disabled, body);
        host.Click(secondLine, body);
        host.io.AddInputCharactersUTF8("test");
        host.Frame(body);
        Check(
            presses == 2 && email.find("test") != std::string::npos, "second label line focuses its editor"
        );
        host.Click(fieldLabel, body);
        host.io.AddInputCharactersUTF8("Sam");
        host.Frame(body);
        Check(name == "Sam", "Field label transfers focus from another editor");
    }
} // namespace ImGida::Tests
