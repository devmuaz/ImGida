#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/AlertDialog.hpp>
#include <ImGida/Dialog.hpp>

namespace ImGida::Tests {
    void Modals() {
        Host host;
        bool open = false;
        bool alert = false;
        DialogResult action = DialogResult::None;
        int frames = 0;
        const Content body = [&] {
            Dialog("dialog", "Title", "Description", open, [&] { ++frames; });
            auto result = AlertDialog("alert", "Confirm?", "Description", alert);
            if (result != DialogResult::None)
                action = result;
        };
        host.Frame(body);
        open = true;
        host.Frame(body);
        host.Frame(body);
        Check(frames > 0, "dialog content rendered");
        host.Key(ImGuiKey_Escape, body);
        Check(!open, "Escape dismisses dialog");
        open = true;
        host.Frame(body);
        host.Frame(body);
        host.Click({5, 5}, body);
        Check(!open, "dialog backdrop dismisses");
        alert = true;
        host.Frame(body);
        host.Frame(body);
        host.Click({4, 4}, body);
        Check(alert, "backdrop preserves confirmation");
        host.Key(ImGuiKey_Escape, body);
        Check(!alert && action == DialogResult::Cancel, "Escape cancels confirmation");
        action = DialogResult::None;
        alert = true;
        for (int i = 0; i < 4; ++i)
            host.Frame(body);
        host.Key(ImGuiKey_Space, body);
        Check(!alert && action == DialogResult::Cancel, "confirmation starts on the safe cancel action");
    }
} // namespace ImGida::Tests
