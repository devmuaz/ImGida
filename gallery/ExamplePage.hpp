#pragma once

#include "examples/avatar/AvatarImages.hpp"
#include <ImGida/Composition.hpp>
#include <ImGida/Table.hpp>
#include <ImGida/Theme.hpp>
#include <array>
#include <span>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace Gallery {

    using Photos = std::array<ImTextureRef, 3>;

    struct GalleryImages {
        Photos office{};
        AvatarImages avatars{};
    };

    using FontWeights = std::span<ImFont* const>;

    void DrawSourceCode(const char* code, const ImGida::Theme& theme, ImFont* font, float scale);

    struct Sample {
        bool (*draw)(const ImGida::Theme&, float, FontWeights, ImFont*, const GalleryImages&);
        const char* name;
        const char* code;

        // Keep gallery-only activation bookkeeping out of the copied examples.
        template <auto Render, typename... Args> static bool Invoke(Args&&... args) {
            if constexpr (std::is_void_v<std::invoke_result_t<decltype(Render), Args...>>) {
                Render(std::forward<Args>(args)...);
                return false;
            } else {
                return Render(std::forward<Args>(args)...);
            }
        }

        template <auto Render> static constexpr Sample From(const char* name, const char* source) {
            return {
                [](const ImGida::Theme& theme, float scale, FontWeights weights, ImFont* codeFont,
                   const GalleryImages& images) {
                    using Fn = decltype(Render);
                    if constexpr (std::is_invocable_v<Fn>)
                        return Invoke<Render>();
                    else if constexpr (std::is_invocable_v<Fn, const ImGida::Theme&, float>)
                        return Invoke<Render>(theme, scale);
                    else if constexpr (std::is_invocable_v<Fn, const ImGida::Theme&, float, ImFont*>)
                        return Invoke<Render>(theme, scale, codeFont);
                    else if constexpr (std::is_invocable_v<Fn, const ImGida::Theme&, float, const Photos&>)
                        return Invoke<Render>(theme, scale, images.office);
                    else if constexpr (std::is_invocable_v<Fn, const AvatarImages&>)
                        return Invoke<Render>(images.avatars);
                    else if constexpr (std::is_invocable_v<
                                           Fn, const ImGida::Theme&, float, const AvatarImages&>)
                        return Invoke<Render>(theme, scale, images.avatars);
                    else
                        return Invoke<Render>(theme, scale, weights);
                },
                name, source};
        }
    };

    struct ExampleSection {
        const char* title;
        const char* description;
    };

    struct Example {
        const char* title;
        const char* description;
        Sample sample;
        float contentWidth = 0;                  // Optional centered column, in logical pixels.
        float previewHeight = 0;                 // Zero inherits the page default.
        const ExampleSection* section = nullptr; // Group related examples in the picker.
        float minContentHeight = 0;              // Keep the top of a shrinking sample in place.
    };

    // Name, type, default value and description. Each page owns its static cell data.
    using Parameter = std::array<std::string_view, 4>;

    struct ExamplePage {
        const char* title;
        const char* description;
        std::span<const Example> examples;
        const char* signature; // One line per declaration, shared by the scroll pane and Copy signature.
        const char* result;
        std::span<const Parameter> parameters;
        float previewHeight = 108;
        bool shaded = false;
        std::vector<ImGida::Option> links = [this] {
            std::vector<ImGida::Option> result;
            result.reserve(examples.size());
            for (const auto& example : examples)
                result.push_back(
                    {example.title, example.title, false, example.section ? example.section->title : ""}
                );
            return result;
        }();

        std::vector<ImGida::TableRow> parameterRows = [this] {
            std::vector<ImGida::TableRow> rows;
            rows.reserve(parameters.size());
            for (const auto& cells : parameters)
                rows.push_back({cells.front(), cells});
            return rows;
        }();

        void Draw(
            const ImGida::Theme& theme,
            ImFont* codeFont,
            float scale,
            FontWeights weights = {},
            const GalleryImages& images = {}
        ) const;
    };

    void DrawCustomizationPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawLayoutPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawTypographyPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawWindowPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawSplitterPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawFormsPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawDisclosurePage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawFeedbackPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawNavigationPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawBadgePage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawButtonPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawCheckboxPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawSwitchPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawLabelPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawSpinnerPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawSeparatorPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawTogglePage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawButtonGroupPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawToggleGroupPage(const ImGida::Theme& theme, ImFont* codeFont, float scale, FontWeights weights);
    void DrawInputPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawTextareaPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawInputGroupPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawInputOTPPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawFieldPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawSelectPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawComboboxPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawRadioGroupPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawAttachmentPage(
        const ImGida::Theme& theme,
        ImFont* codeFont,
        float scale,
        const GalleryImages& images
    );
    void DrawTablePage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawDataTablePage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawBreadcrumbPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawCommandPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawDropdownMenuPage(
        const ImGida::Theme& theme,
        ImFont* codeFont,
        float scale,
        const GalleryImages& images
    );
    void DrawDialogPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawContextMenuPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawAlertDialogPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawTabsPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawMenubarPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawProgressPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawKbdPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawMarkerPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawHoverCardPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawPopoverPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawTooltipPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
    void DrawItemPage(const ImGida::Theme& theme, ImFont* codeFont, float scale, const GalleryImages& images);
    void DrawEmptyPage(
        const ImGida::Theme& theme,
        ImFont* codeFont,
        float scale,
        const GalleryImages& images
    );
    void DrawAvatarPage(
        const ImGida::Theme& theme,
        ImFont* codeFont,
        float scale,
        const GalleryImages& images
    );
    void DrawAlertPage(const ImGida::Theme& theme, ImFont* codeFont, float scale);
} // namespace Gallery
