// This page renderer is linked only into ImGidaPreviews. It submits actual
// gallery examples to a hidden framebuffer without the inspector or navigation.
#include "Previews.hpp"
#include <GLFW/glfw3.h>
#include <imgui_impl_opengl3.h>
#include <png.h>

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

namespace Gallery {
    namespace {
        constexpr int density = 2;
        constexpr int imageWidth = 760 * density;
        constexpr int heightStep = 160 * density;
        constexpr int width = previewWidth / density, height = previewHeight / density;
        const std::filesystem::path directory = IMGIDA_PREVIEWS;

        // Work from the rendered pixels so the bounds include menus, shadows
        // and tooltips rendered outside the triggering item's rectangle.
        void Capture(const std::string& name, const ImVec4& background) {
            glViewport(0, 0, previewWidth, previewHeight);
            glClearColor(background.x, background.y, background.z, 1);
            glClear(GL_COLOR_BUFFER_BIT);
            ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
            static std::vector<unsigned char> pixels(previewWidth * previewHeight * 3);
            glReadPixels(0, 0, previewWidth, previewHeight, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());
            if (glGetError() != GL_NO_ERROR)
                throw std::runtime_error(name + " framebuffer read failed");

            int left = previewWidth, right = -1, bottom = previewHeight, top = -1;
            for (int y = 0; y < previewHeight; ++y) {
                const auto* p = pixels.data() + y * previewWidth * 3;
                for (int x = 0; x < previewWidth; ++x, p += 3) {
                    if (p[0] == pixels[0] && p[1] == pixels[1] && p[2] == pixels[2])
                        continue;
                    left = std::min(x, left);
                    right = std::max(x, right);
                    bottom = std::min(y, bottom);
                    top = std::max(y, top);
                }
            }
            if (right < left || left == 0 || bottom == 0 || top == previewHeight - 1 ||
                right == previewWidth - 1 || right - left >= imageWidth - 16 * density)
                throw std::runtime_error(name + " empty or clipped preview");
            const int padded = top - bottom + 1 + 40 * density;
            const int h = (padded + heightStep - 1) / heightStep * heightStep;
            const int x = (left + right + 1 - imageWidth) / 2;
            const int y = (top + bottom + 1 - h) / 2;
            if (x < 0 || y < 0 || x + imageWidth > previewWidth || y + h > previewHeight)
                throw std::runtime_error(name + " cannot be centered in the framebuffer");
            const auto* start = pixels.data() + (y * previewWidth + x) * 3;
            png_image png{};
            png.version = PNG_IMAGE_VERSION;
            png.format = PNG_FORMAT_RGB;
            png.width = imageWidth;
            png.height = h;
            const auto path = directory / (name + ".png");
            if (!png_image_write_to_file(&png, path.string().c_str(), 0, start, -3 * previewWidth, nullptr))
                throw std::runtime_error(name + " " + png.message);
        }

        struct Preview {
            const Example& example;
            const ImGida::Theme& theme;
            ImFont* codeFont;
            FontWeights weights;
            const GalleryImages& images;
            ImVec2 start{}, size{};

            void Frame(bool first = false) {
                ImGui_ImplOpenGL3_NewFrame();
                ImGui::NewFrame();
                if (first)
                    ImGui::SetNextWindowFocus();
                const float column = example.contentWidth > 0 ? example.contentWidth : 680;
                // Leave room outside the content column for borders and focus rings.
                constexpr float padding = 20;
                ImGui::SetNextWindowPos({std::floor((width - column) / 2) - padding, 0});
                ImGui::SetNextWindowSize({column + 2 * padding, height});
                ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {padding, 0});
                ImGui::Begin(
                    example.sample.name, nullptr,
                    ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoSavedSettings |
                        ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoMove
                );
                ImGui::PopStyleVar();
                const std::string_view name = example.sample.name;
                const bool modal = name.starts_with("AlertDialog") || name.starts_with("Dialog") ||
                                   (name.starts_with("Command") && name != "CommandOverview");
                // Center modal triggers behind their dialog. Other triggers need
                // room above for hover cards and below for long dropdown menus.
                const float y = modal ? (height - 32.f) / 2 : 200.f;
                float x = example.contentWidth > 0 ? 0 : std::max(0.f, std::floor((column - size.x) / 2));
                if (first)
                    x = 0;
                if (name == "DropdownMenuSubmenu")
                    x = std::max(0.f, x - 160);
                ImGui::SetCursorPos({x + padding, y});
                ImGui::BeginGroup();
                example.sample.draw(theme, 1, weights, codeFont, images);
                ImGui::EndGroup();
                start = ImGui::GetItemRectMin();
                size = ImGui::GetItemRectSize();
                ImGui::End();
                ImGui::Render();
            }

            void Hover(float x, float y) {
                ImGui::GetIO().AddMousePosEvent(x, y);
                for (int i = 0; i < 12; ++i)
                    Frame();
            }

            void Click(float x, float y, int button = 0) {
                auto& io = ImGui::GetIO();
                io.AddMousePosEvent(x, y);
                Frame();
                io.AddMouseButtonEvent(button, true);
                Frame();
                io.AddMouseButtonEvent(button, false);
                Frame();
                Frame();
            }

            void Run() {
                const std::string_view name = example.sample.name;
                auto& io = ImGui::GetIO();
                io.AddMousePosEvent(1, 1);
                Frame(true);
                Frame();
                Frame();
                const float x = start.x + size.x / 2;
                const float y = start.y + size.y / 2;
                const float right = start.x + size.x, bottom = start.y + size.y;

                // Exercise each trigger as a user would, including hover delays and submenus.
                if (name.starts_with("Tooltip") || name.starts_with("HoverCard")) {
                    Hover(name.ends_with("Sides") ? start.x + .36f * size.x : x, y);
                } else if (name == "BreadcrumbLinkComponent") {
                    Hover(start.x + .40f * size.x, y);
                } else if (name == "KbdTooltip") {
                    Hover(start.x + .75f * size.x, y);
                } else if (name.starts_with("ContextMenu")) {
                    Click(right - 24, start.y + 18, ImGuiMouseButton_Right);
                    if (name == "ContextMenuSubmenu")
                        Hover(right + 26, start.y + 96);
                } else if (name.starts_with("Menubar")) {
                    Click(start.x + 19, y);
                    if (name == "MenubarSubmenu")
                        Hover(start.x + 19, bottom + 22);
                } else if (name == "DropdownMenuSubmenu") {
                    Click(x, y);
                    Hover(start.x + 60, bottom + 50);
                    Hover(start.x + 190, bottom + 106);
                } else if (name == "ButtonGroupDropdown" || name == "ButtonGroupPopover") {
                    Click(right - 15, y);
                } else if (name == "ButtonGroupSelect") {
                    Click(start.x + 24, y);
                } else if (name == "InputGroupDropdown") {
                    Click(right - 35, bottom - 16);
                } else if (name.starts_with("Combobox") && name != "ComboboxDisabled" &&
                           name != "ComboboxInvalid" && name != "ComboboxClear") {
                    Click(right - 14, y);
                    if (name == "ComboboxAutoHighlight")
                        io.AddInputCharactersUTF8("Direct");
                } else if (name.starts_with("DropdownMenu") || name.starts_with("Popover") ||
                           name.starts_with("Dialog") || name.starts_with("AlertDialog") ||
                           (name.starts_with("Command") && name != "CommandOverview") ||
                           name == "AvatarDropdown" || name == "BreadcrumbDropdown" ||
                           name == "ItemDropdown" || name == "SelectBasic" || name == "SelectGroups" ||
                           name == "SelectScrollable" || name == "CustomPicker" || name == "WindowBasics") {
                    Click(x, y);
                } else if (name == "InputOTPAlphanumeric" || name == "InputOTPControlled" ||
                           name == "InputOTPFourDigits") {
                    Click(start.x + 12, start.y + 16);
                    io.AddInputCharactersUTF8(name == "InputOTPAlphanumeric" ? "A3B7X4" : "123");
                } else if (name == "InputRequired") {
                    Click(x, y);
                    Click(1, 1);
                }
                for (int i = 0; i < 10; ++i)
                    Frame();
                Capture(example.sample.name, theme.canvas);
            }
        };
    } // namespace

    void ExportPreviews(Catalog& catalog, ImFont* medium) {
        int w, h;
        glfwGetFramebufferSize(glfwGetCurrentContext(), &w, &h);
        if (w < previewWidth || h < previewHeight)
            throw std::runtime_error("The OpenGL framebuffer is too small for the preview export");
        std::filesystem::create_directories(directory);
        auto& io = ImGui::GetIO();
        io.DisplaySize = {width, height};
        io.DisplayFramebufferScale = {density, density};
        io.ConfigInputTrickleEventQueue = false;
        io.DeltaTime = 1.f / 20;
        auto theme = ImGida::LightTheme();
        theme.mediumFont = medium;
        theme.canvas = ImGui::ColorConvertU32ToFloat4(IM_COL32(249, 250, 252, 255));
        ImGida::ThemeScope scope(theme);
        for (int page = static_cast<int>(Page::Customization); page <= static_cast<int>(Page::Tooltip);
             ++page) {
            catalog.page = static_cast<Page>(page);
            catalog.Draw(theme, 1);
        }
    }

    void ExamplePage::Draw(
        const ImGida::Theme& theme,
        ImFont* codeFont,
        float,
        FontWeights weights,
        const GalleryImages& images
    ) const {
        static std::ofstream manifest(directory / "examples.tsv");
        static std::set<std::string> rendered;
        for (const auto& example : examples) {
            const auto& sample = example.sample;
            manifest << sample.name << '\t' << title << '\t' << description << '\t'
                     << (example.section ? example.section->title : "") << '\t' << example.title << '\t'
                     << example.description << std::endl;
            if (!manifest)
                throw std::runtime_error("Could not write examples.tsv");
            if (!rendered.emplace(sample.name).second)
                continue;
            std::ofstream source(directory / (std::string(sample.name) + ".cpp"));
            source << sample.code;
            source.close();
            if (!source)
                throw std::runtime_error(std::string("Could not write source for ") + sample.name);
            Preview{example, theme, codeFont, weights, images}.Run();
        }
    }
} // namespace Gallery
