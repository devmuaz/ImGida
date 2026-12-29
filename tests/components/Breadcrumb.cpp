#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Breadcrumb.hpp>

#include <cmath>
#include <string_view>

namespace ImGida::Tests {
    void BreadcrumbInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {500 * scale, 400 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        const auto& theme = scale == 1.5f ? DarkTheme() : LightTheme();
        constexpr Option path[] = {{"home", "Home"},
                                   {"docs", "Docs", true},
                                   {"themes", "Themes"},
                                   {"components", "Components"},
                                   {"current", "Breadcrumb"}};
        ImVec2 first{}, disabled{}, last{}, current{}, dots{};
        int destination = -1, links = 0;
        BreadcrumbOptions options;
        options.renderLink = [&](const Option& item) {
            ++links;
            const bool pressed = BreadcrumbLink("link", item.label);
            const auto a = ImGui::GetItemRectMin();
            const ImVec2 point{a.x + 3, a.y + 10 * scale};
            if (std::string_view(item.id) == "home")
                first = point;
            if (std::string_view(item.id) == "docs")
                disabled = point;
            if (std::string_view(item.id) == "components")
                last = point;
            return pressed;
        };
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            const auto pos = ImGui::GetCursorScreenPos();
            Check(
                Breadcrumb("empty", {}) == -1 && ImGui::GetCursorScreenPos().y == pos.y,
                "empty breadcrumb takes no space"
            );
            links = 0;
            const int index = Breadcrumb("path", path, options);
            if (index >= 0)
                destination = index;
            const auto size = ImGui::GetItemRectSize();
            Check(links == (options.visibleItems == 4 ? 2 : 4), "only visible ancestors render as links");
            Check(size.y == 20 * scale, "breadcrumb text and icons share a centered row");
            current = {pos.x + size.x - 5, first.y};
            dots = {pos.x + ImGui::CalcTextSize("Home").x + 35 * scale, first.y};
        };
        host.Frame(body);
        host.Frame(body);
        host.Key(ImGuiKey_Tab, body);
        host.Key(ImGuiKey_Space, body);
        Check(destination == 0, "Tab and Space activate the first breadcrumb");
        destination = -1;
        host.Click(disabled, body);
        host.Click(current, body);
        Check(destination == -1, "disabled ancestors and current page are passive");
        host.Click(last, body);
        Check(destination == 3, "custom breadcrumb link returns its original index");

        destination = -1;
        options.visibleItems = 4;
        options.overflowMenu = false;
        host.Frame(body);
        const float collapsed = last.x;
        host.Click(dots, body);
        Check(
            destination == -1 && !ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopup),
            "passive ellipsis does not open a menu"
        );
        options.overflowMenu = true;
        host.Frame(body);
        Check(std::abs(last.x - collapsed - 8 * scale) < 1, "overflow trigger adds four pixels on each side");
        host.Click(dots, body);
        host.Frame(body);
        host.Key(ImGuiKey_DownArrow, body);
        host.Key(ImGuiKey_Enter, body);
        Check(destination == 2, "overflow menu skips disabled ancestors and returns the original index");

        host.Frame([&] {
            ThemeScope scope(theme, scale);
            ImGui::BeginChild("narrow", {150 * scale, 210 * scale});
            const auto room = ImGui::GetContentRegionAvail().x;
            (void)Breadcrumb("narrow", path, 4);
            const auto size = ImGui::GetItemRectSize();
            Check(
                size.x <= room + 1 && size.y > 20 * scale,
                "narrow breadcrumbs wrap within the available width"
            );
            ImGui::EndChild();
        });
    }
} // namespace ImGida::Tests
