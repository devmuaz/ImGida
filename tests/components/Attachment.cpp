#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Attachment.hpp>

namespace ImGida::Tests {
    void AttachmentInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {432 * scale, 320 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        const auto& theme = scale == 1.5f ? DarkTheme() : LightTheme();
        AttachmentOptions options{.removable = true, .copyable = true};
        AttachmentAction last = AttachmentAction::None;
        ImVec2 start{}, size{};
        int activations = 0;
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            auto result = Attachment("file", "research-summary.pdf", "Open preview dialog", options);
            if (result != AttachmentAction::None) {
                last = result;
                ++activations;
            }
            start = ImGui::GetItemRectMin();
            size = ImGui::GetItemRectSize();
        };
        auto click = [&](float x, float y, AttachmentAction expected) {
            activations = 0;
            last = AttachmentAction::None;
            host.Click({start.x + x * scale, start.y + y * scale}, body);
            Check(
                last == expected && activations == (expected == AttachmentAction::None ? 0 : 1),
                "attachment trigger and action buttons are independent"
            );
        };
        host.Frame(body);
        host.Frame(body);
        Check(size.x == 384 * scale && size.y == 58 * scale, "standard attachment dimensions");
        click(110, 29, AttachmentAction::Open);
        click(339, 29, AttachmentAction::Copy);
        click(363, 29, AttachmentAction::Remove);
        options.trigger = false;
        options.copyable = false;
        options.state = AttachmentState::Error;
        options.retryable = true;
        click(110, 29, AttachmentAction::None);
        click(339, 29, AttachmentAction::Retry);
        click(363, 29, AttachmentAction::Remove);
        options.state = AttachmentState::Done;
        click(339, 29, AttachmentAction::None);
        options.size = Size::Compact;
        host.Frame(body);
        Check(size.y == 46 * scale, "compact attachment height");
        options.size = Size::ExtraSmall;
        host.Frame(body);
        Check(size.y == 38 * scale, "extra small attachment height");
        options.orientation = Orientation::Vertical;
        host.Frame(body);
        Check(size.x == 120 * scale && size.y == 164 * scale, "vertical card dimensions");
        click(95, 25, AttachmentAction::Remove);

        const AttachmentEntry files[] = {
            {"one", "First", "", {.width = 256}},
            {"two", "Second", "", {.removable = true, .width = 256}},
            {"three", "Third", "", {.width = 256}},
        };
        AttachmentEvent event;
        const Content strip = [&] {
            ThemeScope scope(theme, scale);
            auto current = AttachmentGroup("strip", files);
            if (current.index != -1)
                event = current;
            start = ImGui::GetItemRectMin();
        };
        const auto at = [&](float x) {
            return ImVec2{start.x + x * scale, start.y + 29 * scale};
        };
        for (int i = 0; i < 5; ++i)
            host.Frame(strip);
        host.Click(at(100), strip);
        Check(event.index == 0 && event.action == AttachmentAction::Open, "first attachment in strip opens");
        host.io.AddMouseWheelEvent(-1, 0);
        for (int i = 0; i < 20; ++i)
            host.Frame(strip);
        host.Click(at(235), strip);
        Check(
            event.index == 1 && event.action == AttachmentAction::Remove,
            "horizontal wheel snaps to the next attachment and preserves action indices"
        );
    }
} // namespace ImGida::Tests
