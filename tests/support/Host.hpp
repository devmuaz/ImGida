#pragma once

#include <ImGida/Composition.hpp>
#include <imgui.h>

namespace ImGida::Tests {
    // Own one headless Dear ImGui context for the lifetime of a test.
    class Host {
        ImGuiContext* m_Context;

      public:
        ImGuiIO& io;

        Host();
        ~Host();
        Host(const Host&) = delete;
        Host& operator=(const Host&) = delete;

        void Frame(const Content& body);
        void Click(ImVec2 pos, const Content& body, ImGuiMouseButton button = ImGuiMouseButton_Left);
        void Key(ImGuiKey key, const Content& body);
    };
} // namespace ImGida::Tests
