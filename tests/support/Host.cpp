#include "Host.hpp"
#include "Check.hpp"

#include <ImGida/Theme.hpp>
#include <cstring>

namespace ImGida::Tests {
    Host::Host() : m_Context(ImGui::CreateContext()), io(ImGui::GetIO()) {
        io.DisplaySize = {600, 500};
        io.IniFilename = nullptr;
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        io.ConfigInputTrickleEventQueue = false;
        io.Fonts->AddFontDefaultVector();
        io.Fonts->Build();
    }

    Host::~Host() {
        ImGui::DestroyContext(m_Context);
    }

    void Host::Frame(const Content& body) {
        ImGui::NewFrame();
        ImGui::SetNextWindowPos({0, 0});
        ImGui::SetNextWindowSize(io.DisplaySize);
        ImGui::Begin("host", nullptr, ImGuiWindowFlags_NoDecoration);
        ThemeScope theme(LightTheme());
        const ImGuiStyle before = ImGui::GetStyle();
        const auto* font = ImGui::GetFont();
        const float fontSize = ImGui::GetFontSize();
        const float itemWidth = ImGui::CalcItemWidth();
        const auto id = ImGui::GetID("host-scope");
        body();
        const auto& after = ImGui::GetStyle();
        Check(id == ImGui::GetID("host-scope"), "widget restores host ID");
        Check(ImGui::GetFont() == font && ImGui::GetFontSize() == fontSize, "widget restores host font");
        Check(ImGui::CalcItemWidth() == itemWidth, "widget restores host item width");
        Check(
            before.Alpha == after.Alpha && before.DisabledAlpha == after.DisabledAlpha,
            "widget restores host opacity"
        );
        Check(
            before.ItemSpacing.x == after.ItemSpacing.x && before.ItemSpacing.y == after.ItemSpacing.y &&
                before.FramePadding.x == after.FramePadding.x &&
                before.FramePadding.y == after.FramePadding.y,
            "widget restores host spacing and frame padding"
        );
        Check(
            std::memcmp(before.Colors, after.Colors, sizeof(before.Colors)) == 0,
            "widget restores host colors"
        );
        ImGui::End();
        ImGui::Render();
    }

    void Host::Click(ImVec2 pos, const Content& body, ImGuiMouseButton button) {
        io.AddMousePosEvent(pos.x, pos.y);
        Frame(body);
        io.AddMouseButtonEvent(button, true);
        Frame(body);
        io.AddMouseButtonEvent(button, false);
        Frame(body);
    }

    void Host::Key(ImGuiKey key, const Content& body) {
        io.AddKeyEvent(key, true);
        Frame(body);
        io.AddKeyEvent(key, false);
        Frame(body);
    }
} // namespace ImGida::Tests
