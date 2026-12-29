#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Combobox.hpp>
#include <ImGida/Command.hpp>

#include <string>

namespace ImGida::Tests {
    void Filtering(bool combo) {
        Host host;
        std::string query;
        int picked = -1, count = 0;
        const Content body = [&] {
            if (combo) {
                if (Combobox("combo", choices, picked, query))
                    ++count;
            } else {
                int result = Command("command", choices, query);
                if (result >= 0) {
                    picked = result;
                    ++count;
                }
            }
        };
        for (int i = 0; i < 5; ++i)
            host.Frame(body);
        host.Click({45, 25}, body);
        host.io.AddInputCharactersUTF8("a");
        host.Frame(body);
        Check(query == "a", combo ? "editable combobox keeps keyboard focus" : "command accepts query");
        host.Key(ImGuiKey_DownArrow, body);
        host.Key(ImGuiKey_Enter, body);
        Check(
            picked == 2 && count == 1, combo ? "combobox skips disabled option and commits once"
                                             : "command skips disabled option and invokes once"
        );
        if (combo)
            Check(query.empty(), "combobox clears transient query after commit");
    }
} // namespace ImGida::Tests
