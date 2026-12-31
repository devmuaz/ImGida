#include <ImGida/Splitter.hpp>
#include <ImGida/Theme.hpp>

#include "Fonts.hpp"
#include "Photos.hpp"
#include "Catalog.hpp"
#include "GalleryStyle.hpp"
#include "SidebarItem.hpp"

#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <GLFW/glfw3.h>

#include <array>
#include <cstdio>
#include <string_view>

#ifdef IMGIDA_PREVIEWS
#include "Previews.hpp"
#include <exception>
#endif

namespace {

    using ImGida::Theme;

    constexpr float sidebarWidth = 220;

    struct GalleryState {
        Gallery::Catalog catalog;
        float navigationWidth = sidebarWidth;
        bool darkMode = false;
    };

    const Theme& GalleryTheme(bool darkMode) {
        return darkMode ? ImGida::DarkTheme() : ImGida::LightTheme();
    }

    void DrawGallery(float scale, ImFont* medium, GalleryState& state) {
        auto theme = GalleryTheme(state.darkMode);
        theme.mediumFont = medium;
        const ImGida::ThemeScope scope{theme, scale};
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);
        constexpr ImGuiWindowFlags windowFlags =
            ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar |
            ImGuiWindowFlags_NoScrollWithMouse;

        const auto colors = Gallery::Colors(state.darkMode);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0, 0});
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0);
        const bool visible = ImGui::Begin("ImGida gallery", nullptr, windowFlags);
        ImGui::PopStyleVar(2);
        if (visible) {
            const bool narrow = ImGui::GetContentRegionAvail().x < 760 * scale;
            const float thickness = narrow ? 1.f : 8.f;
            float barHeight = 59;
            const ImGida::Draw background;
            const auto navigation = [&] {
                SidebarBackground(background, colors.split.sidebar, narrow ? 0 : thickness / 2);
                ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 0);
                state.catalog.Navigation(theme, scale, narrow, state.darkMode);
                ImGui::PopStyleVar();
            };
            const auto catalog = [&] {
                ImGui::PushID(static_cast<int>(state.catalog.page));
                state.catalog.Draw(theme, scale);
                ImGui::PopID();
            };
            (void)ImGida::Splitter(
                "gallery", narrow ? barHeight : state.navigationWidth, navigation, catalog,
                {.orientation = narrow ? ImGida::Orientation::Vertical : ImGida::Orientation::Horizontal,
                 .minFirst = narrow ? barHeight : 196.f,
                 .minSecond = narrow ? 64.f : 460.f,
                 .thickness = thickness,
                 .resetSize = sidebarWidth,
                 .disabled = narrow,
                 .style = colors.split.Divider()}
            );
        }
        ImGui::End();
    }

    void ApplyGalleryPalette(bool darkMode) {
        if (darkMode) {
            ImGui::StyleColorsDark();
        } else {
            ImGui::StyleColorsLight();
        }
        auto& colors = ImGui::GetStyle().Colors;
        const auto& theme = GalleryTheme(darkMode);
        colors[ImGuiCol_WindowBg] = theme.canvas;
        colors[ImGuiCol_PopupBg] = theme.surface;
        colors[ImGuiCol_Text] = theme.text;
        colors[ImGuiCol_TextDisabled] = theme.mutedText;
        colors[ImGuiCol_Border] = theme.border;
        colors[ImGuiCol_Separator] = theme.border;
        colors[ImGuiCol_Header] = theme.neutral.resting.background;
        colors[ImGuiCol_HeaderHovered] = theme.neutral.hovered;
        colors[ImGuiCol_HeaderActive] = theme.neutral.pressed;
        colors[ImGuiCol_FrameBg] = theme.surface;
        colors[ImGuiCol_FrameBgHovered] = theme.neutral.resting.background;
        colors[ImGuiCol_FrameBgActive] = theme.neutral.pressed;
        colors[ImGuiCol_CheckMark] = theme.accent.resting.background;
        colors[ImGuiCol_NavCursor] = theme.focus;
        colors[ImGuiCol_ScrollbarBg] = {};
        colors[ImGuiCol_ScrollbarGrab] = ImGui::ColorConvertU32ToFloat4(
            darkMode ? IM_COL32(74, 78, 90, 255) : IM_COL32(198, 205, 218, 255)
        );
        colors[ImGuiCol_ScrollbarGrabHovered] = theme.mutedText;
        colors[ImGuiCol_ScrollbarGrabActive] = theme.text;
    }

    class GalleryHost {
      public:
        GalleryHost() = default;
        GalleryHost(const GalleryHost&) = delete;
        GalleryHost& operator=(const GalleryHost&) = delete;

        ~GalleryHost() {
            if (m_RendererReady) {
                glDeleteTextures(3, m_Photos.data());
                glDeleteTextures(5, m_Avatars.data());
                ImGui_ImplOpenGL3_Shutdown();
            }
            if (m_PlatformReady)
                ImGui_ImplGlfw_Shutdown();
            if (m_Context)
                ImGui::DestroyContext(m_Context);
            if (m_Window)
                glfwDestroyWindow(m_Window);
            if (m_GlfwReady)
                glfwTerminate();
        }

        bool Initialize() {
            glfwSetErrorCallback([](int code, const char* message) {
                std::fprintf(stderr, "GLFW error %d: %s\n", code, message);
            });
            m_GlfwReady = glfwInit() == GLFW_TRUE;
            if (!m_GlfwReady)
                return false;

            glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
            glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
            glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
            glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif
#ifdef IMGIDA_PREVIEWS
            glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
            m_Window =
                glfwCreateWindow(Gallery::previewWidth, Gallery::previewHeight, "ImGida", nullptr, nullptr);
#else
            m_Scale = ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor());
            m_Window = glfwCreateWindow(
                static_cast<int>(1060 * m_Scale), static_cast<int>(685 * m_Scale), "ImGida Gallery", nullptr,
                nullptr
            );
#endif
            if (!m_Window)
                return false;
            glfwSetWindowSizeLimits(
                m_Window, static_cast<int>(445 * m_Scale), static_cast<int>(420 * m_Scale), GLFW_DONT_CARE,
                GLFW_DONT_CARE
            );
            glfwMakeContextCurrent(m_Window);
            glfwSwapInterval(1);

            IMGUI_CHECKVERSION();
            m_Context = ImGui::CreateContext();
            ImGuiIO& io = ImGui::GetIO();
            io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
            io.IniFilename = nullptr;
            ImFontConfig fontConfig;
            fontConfig.FontDataOwnedByAtlas = false;
            // Geist has 1000 units/em and a 1300-unit ascent-to-descent span.
            // stb scales the full span to the requested height. Compensate to keep the em at 14 px.
            fontConfig.ExtraSizeScale = 1.30f;
            fontConfig.GlyphOffset.y = 1.0f;
            auto load = [&](const auto& bytes) {
                return io.Fonts->AddFontFromMemoryTTF(
                    const_cast<unsigned char*>(bytes), sizeof(bytes), 14.0f, &fontConfig
                );
            };
            io.FontDefault = load(GalleryFonts::regular);
            m_Medium = load(GalleryFonts::medium);
            m_Code = io.Fonts->AddFontDefaultVector();
            m_Weights = {load(GalleryFonts::light), io.FontDefault, m_Medium, load(GalleryFonts::bold)};
            if (!io.FontDefault || !m_Medium || !m_Code || !m_Weights[0] || !m_Weights[3])
                return false;

            ApplyGalleryPalette(false);
            ImGuiStyle& style = ImGui::GetStyle();
            style.ScrollbarSize = 10.0f;
            style.WindowPadding = {28.0f, 14.0f};
            style.ItemSpacing = {8.0f, 8.0f};
            style.CellPadding = {8.0f, 5.0f};
            style.FramePadding = {8.0f, 7.0f};
            style.ChildRounding = 12.0f;
            style.FrameRounding = 4.0f;
            style.FrameBorderSize = 1.0f;
            style.FontSizeBase = 14.0f;
            style.FontScaleDpi = m_Scale;
            style.ScaleAllSizes(m_Scale);

            m_PlatformReady = ImGui_ImplGlfw_InitForOpenGL(m_Window, true);
            // Scale wheel input before NewFrame routes it to the hovered pane or nested widget.
            // ImGui normally advances five font heights vertically and two horizontally per unit.
            if (m_PlatformReady) {
                glfwSetScrollCallback(m_Window, [](GLFWwindow* window, double x, double y) {
#ifdef __APPLE__
                    // Keep the smaller, high-frequency trackpad deltas on both axes.
                    ImGui_ImplGlfw_ScrollCallback(window, x * .5, y * .2);
#else
                    ImGui_ImplGlfw_ScrollCallback(window, x, y * .4);
#endif
                });
            }
            m_RendererReady = m_PlatformReady && ImGui_ImplOpenGL3_Init("#version 150");
            if (m_RendererReady) {
                auto upload = [](GLuint texture, int side, const unsigned char* pixels) {
                    glBindTexture(GL_TEXTURE_2D, texture);
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, side, side, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels);
                };
                glGenTextures(3, m_Photos.data());
                for (std::size_t i = 0; i < m_Photos.size(); ++i)
                    upload(m_Photos[i], 160, GalleryPhotos::office + i * 160 * 160 * 3);

                glGenTextures(5, m_Avatars.data());
                // Prepare the grayscale examples once. Badge and Dropdown use the color portrait.
                std::array<unsigned char, 96 * 96 * 3> gray;
                for (int i = 0; i < 4; ++i) {
                    const auto* rgb = GalleryPhotos::avatars + i * gray.size();
                    for (std::size_t j = 0; j < gray.size(); j += 3) {
                        const auto y = (54 * rgb[j] + 183 * rgb[j + 1] + 19 * rgb[j + 2] + 128) / 256;
                        gray[j] = gray[j + 1] = gray[j + 2] = static_cast<unsigned char>(y);
                    }
                    upload(m_Avatars[i], 96, gray.data());
                }
                upload(m_Avatars[4], 96, GalleryPhotos::avatars);
                glBindTexture(GL_TEXTURE_2D, 0);
            }
            return m_RendererReady;
        }

        void SupplyAssets(GalleryState& state) const {
            state.catalog.codeFont = m_Code;
            state.catalog.weights = m_Weights;
            for (std::size_t i = 0; i < m_Photos.size(); ++i)
                state.catalog.images.office[i] = ImTextureRef(static_cast<ImTextureID>(m_Photos[i]));
            const auto avatar = [&](int i) {
                return ImTextureRef(static_cast<ImTextureID>(m_Avatars[i]));
            };
            state.catalog.images.avatars = {avatar(0), avatar(1), avatar(2), avatar(3), avatar(4)};
        }

        int Run(bool playground) const {
            GalleryState state;
            if (playground)
                state.catalog.page = Gallery::Page::Playground;
            SupplyAssets(state);
#ifdef IMGIDA_PREVIEWS
            try {
                Gallery::ExportPreviews(state.catalog, m_Medium);
                return 0;
            } catch (const std::exception& error) {
                std::fprintf(stderr, "Preview export failed: %s\n", error.what());
                return 1;
            }
#endif
            bool appliedDarkMode = false;
            while (!glfwWindowShouldClose(m_Window)) {
                glfwPollEvents();
                if (glfwGetWindowAttrib(m_Window, GLFW_ICONIFIED)) {
                    glfwWaitEventsTimeout(0.1);
                    continue;
                }

                if (appliedDarkMode != state.darkMode) {
                    appliedDarkMode = state.darkMode;
                    ApplyGalleryPalette(appliedDarkMode);
                }
                ImGui_ImplOpenGL3_NewFrame();
                ImGui_ImplGlfw_NewFrame();
                ImGui::NewFrame();
                DrawGallery(m_Scale, m_Medium, state);
                ImGui::Render();

                int width, height;
                glfwGetFramebufferSize(m_Window, &width, &height);
                const ImVec4 canvas = GalleryTheme(appliedDarkMode).canvas;
                glViewport(0, 0, width, height);
                glClearColor(canvas.x, canvas.y, canvas.z, canvas.w);
                glClear(GL_COLOR_BUFFER_BIT);
                ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
                glfwSwapBuffers(m_Window);
            }
            return 0;
        }

      private:
        std::array<GLuint, 3> m_Photos{};
        std::array<GLuint, 5> m_Avatars{};
        GLFWwindow* m_Window = nullptr;
        ImGuiContext* m_Context = nullptr;
        ImFont* m_Medium = nullptr;
        ImFont* m_Code = nullptr;
        std::array<ImFont*, 4> m_Weights{};
        float m_Scale = 1.0f;
        bool m_GlfwReady = false;
        bool m_PlatformReady = false;
        bool m_RendererReady = false;
    };

} // namespace

int main(int argc, char** argv) {
    GalleryHost gallery;
    if (!gallery.Initialize()) {
        std::fputs("Could not initialize the ImGida gallery.\n", stderr);
        return 1;
    }
    return gallery.Run(argc > 1 && std::string_view(argv[1]) == "--playground");
}
