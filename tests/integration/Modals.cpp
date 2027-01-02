#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/AlertDialog.hpp>
#include <ImGida/Dialog.hpp>
#include <ImGida/Layout.hpp>
#include <ImGida/Window.hpp>

namespace ImGida::Tests {
    static void DialogAppearance() {
        Host host;
        bool open = true, showRows = true;
        int dialogStarts = 0, listStarts = 0;
        const Content dialog = [&] {
            dialogStarts += IsWindowAppearing();
            if (showRows)
                ScrollArea("rows", [&] { listStarts += IsWindowAppearing(); }, {.height = 60});
        };
        const Content body = [&] {
            Dialog("picker", "Choose", "", open, dialog, {.height = 220});
        };
        host.Frame(body);
        host.Frame(body);
        Check(dialogStarts == 1 && listStarts == 1, "dialog and list appear once on opening");
        showRows = false;
        host.Frame(body);
        showRows = true;
        host.Frame(body);
        Check(dialogStarts == 1 && listStarts == 2, "an inserted scroll area appears independently");
        host.Key(ImGuiKey_Escape, body);
        host.Frame(body);
        open = true;
        host.Frame(body);
        host.Frame(body);
        Check(dialogStarts == 2 && listStarts == 3, "reopening the dialog restores both appearance events");
    }

    void Modals() {
        DialogAppearance();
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

        // A confirmation can temporarily replace a workspace dialog at the same popup depth.
        open = true;
        action = DialogResult::None;
        bool blocked = true;
        const Content workspace = [&] {
            Dialog("workspace", "Details", "", open, [&] { ++frames; });
        };
        const Content scene = [&] {
            Disabled([&] { Disabled(workspace, false); }, blocked || alert);
            const auto result = AlertDialog("leave", "Leave?", "", alert);
            if (result != DialogResult::None)
                action = result;
        };
        frames = 0;
        host.Frame(scene);
        host.Frame(scene);
        Check(open && !frames, "disabled groups defer new dialogs without clearing the request");
        blocked = false;
        for (int i = 0; i < 4; ++i)
            host.Frame(scene);
        Check(frames > 0, "enabling the group opens the pending dialog");
        blocked = true;
        host.Click({5, 5}, scene);
        Check(open, "the backdrop cannot dismiss a disabled dialog");
        host.Key(ImGuiKey_Escape, scene);
        Check(open, "Escape cannot dismiss a disabled dialog");
        blocked = false;
        alert = true;
        host.Frame(scene);
        frames = 0;
        for (int i = 0; i < 4; ++i)
            host.Frame(scene);
        Check(!frames && alert && open, "the disabled dialog leaves focus with the confirmation");
        host.Key(ImGuiKey_Escape, scene);
        Check(!alert && action == DialogResult::Cancel && open, "Escape only cancels the confirmation");
        for (int i = 0; i < 4; ++i)
            host.Frame(scene);
        Check(frames > 0, "the displaced dialog resumes");
        host.Key(ImGuiKey_Escape, scene);
        Check(!open, "the resumed dialog can be dismissed normally");
    }
} // namespace ImGida::Tests
