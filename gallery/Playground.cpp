#include "Playground.hpp"
#include "ExamplePage.hpp"
#include "GalleryStyle.hpp"

#include <ImGida/ImGida.hpp>
#include <Lucide/ImGui/Check.hpp>
#include <Lucide/ImGui/CodeXml.hpp>
#include <Lucide/ImGui/Copy.hpp>
#include <Lucide/ImGui/Eye.hpp>
#include <Lucide/ImGui/FolderPlus.hpp>
#include <Lucide/ImGui/Moon.hpp>
#include <Lucide/ImGui/MousePointer.hpp>
#include <Lucide/ImGui/Palette.hpp>
#include <Lucide/ImGui/RotateCcw.hpp>
#include <Lucide/ImGui/SlidersHorizontal.hpp>
#include <Lucide/ImGui/Sun.hpp>
#include <Lucide/ImGui/Type.hpp>
#include <Lucide/ImGui/Zap.hpp>

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace Gallery {
    namespace {
        using namespace ImGida;
        namespace Icons = Lucide::ImGui;

        // IDs double as the public C++ enumerator names in the copied theme.
        constexpr Option presets[] = {
            {"Default", "Default"}, {"Compact", "Compact"},       {"Soft", "Soft"},
            {"Minimal", "Minimal"}, {"Industrial", "Industrial"}, {"HighContrast", "High Contrast"},
        };
        constexpr Option easing[] = {
            {"Linear", "Linear"},
            {"EaseIn", "Ease in"},
            {"EaseOut", "Ease out"},
            {"EaseInOut", "Ease in out"},
        };
        constexpr Option states[] = {
            {"ready", "Interactive"},
            {"disabled", "Disabled"},
            {"busy", "Busy"},
            {"invalid", "Invalid name"},
        };

        std::string Export(const ThemeDraft& draft, int preset, bool dark) {
            std::string source = "#include <ImGida/Theme.hpp>\n\n"
                                 "ImGida::Theme CreateTheme(ImFont* medium = nullptr) {\n"
                                 "    auto theme = ImGida::MakeTheme(\n"
                                 "        ImGida::Preset::";
            source += presets[preset].id;
            source += dark ? ", true);\n" : ", false);\n";
            source += "    theme.mediumFont = medium;\n";
            for (const auto& [path, value] : draft.edits)
                source += "    theme." + path + " = " + value + ";\n";
            source += "    return theme;\n}\n\n"
                      "// Keep the theme alive while drawing.\n"
                      "// auto theme = CreateTheme();\n"
                      "// ImGida::ThemeScope scope(theme);\n";
            return source;
        }

        std::string Hex(const Color& color) {
            const auto rgba = ImGui::ColorConvertFloat4ToU32(color);
            char digits[10];
            std::snprintf(
                digits, sizeof(digits), "#%02X%02X%02X%02X", (rgba >> IM_COL32_R_SHIFT) & 255,
                (rgba >> IM_COL32_G_SHIFT) & 255, (rgba >> IM_COL32_B_SHIFT) & 255,
                (rgba >> IM_COL32_A_SHIFT) & 255
            );
            if (digits[7] == 'F' && digits[8] == 'F')
                digits[7] = '\0';
            return digits;
        }

        // The inspector owns the only writes to a draft. Record the C++ expression
        // alongside each edit so untouched preset values continue to be inherited.
        struct Inspector {
            ThemeDraft& draft;
            const Theme& host;
            float scale;

            void Section(Icon icon, const char* title) const {
                ImGui::Spacing();
                DrawIcon(icon, 16, host.mutedText);
                ImGui::SameLine();
                ImGui::PushFont(host.mediumFont, 15);
                ImGui::TextUnformatted(title);
                ImGui::PopFont();
                ImGui::Spacing();
            }

            void Field(const char* label) const {
                const auto x = ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x - 132 * scale;
                ImGui::AlignTextToFramePadding();
                ImGui::TextUnformatted(label);
                ImGui::SameLine(x);
                ImGui::SetNextItemWidth(-1);
            }

            void Swatch(const char* label, const char* path, Color& color) {
                Field(label);
                ImGui::PushID(path);
                constexpr auto flags = ImGuiColorEditFlags_DisplayHex | ImGuiColorEditFlags_NoLabel |
                                       ImGuiColorEditFlags_NoOptions | ImGuiColorEditFlags_AlphaBar;
                float channels[] = {color.x, color.y, color.z, color.w};
                if (ImGui::ColorEdit4("##color", channels, flags)) {
                    color = {channels[0], channels[1], channels[2], channels[3]};
                    const auto hex = Hex(color);
                    color = Color::Hex(hex);
                    draft.edits[path] = "ImGida::Color::Hex(\"" + hex + "\")";
                }
                ImGui::PopID();
            }

            bool Slider(const char* label, int& value, int min, int max, const char* format = "%d px") const {
                Field(label);
                ImGui::PushID(label);
                ImGui::SetNextItemWidth(62 * scale);
                ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0);
                for (auto color : {ImGuiCol_FrameBg, ImGuiCol_FrameBgHovered, ImGuiCol_FrameBgActive,
                                   ImGuiCol_SliderGrab, ImGuiCol_SliderGrabActive})
                    ImGui::PushStyleColor(color, ImVec4{});
                bool changed = ImGui::SliderInt("##slider", &value, min, max, "", ImGuiSliderFlags_NoInput);
                ImGui::PopStyleColor(5);
                ImGui::PopStyleVar();

                const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
                const float t = static_cast<float>(value - min) / static_cast<float>(max - min);
                const float x = a.x + 6 * scale, end = b.x - 6 * scale, y = (a.y + b.y) / 2;
                const float thumb = x + (end - x) * t;
                const auto accent = Colors(host.canvas.x < .5f).accent;
                auto& draw = *ImGui::GetWindowDrawList();
                draw.AddLine({x, y}, {end, y}, ImGui::GetColorU32(host.border), 3 * scale);
                draw.AddLine({x, y}, {thumb, y}, accent, 3 * scale);
                draw.AddCircleFilled(
                    {thumb, y}, (ImGui::IsItemHovered() || ImGui::IsItemActive() ? 6 : 5) * scale, accent
                );

                ImGui::SameLine(0, 6 * scale);
                ImGui::SetNextItemWidth(-1);
                changed |=
                    ImGui::DragInt("##value", &value, 1, min, max, format, ImGuiSliderFlags_AlwaysClamp);
                ImGui::PopID();
                return changed;
            }

            void Pixels(
                const char* label,
                const char* path,
                float& value,
                int min,
                int max,
                int inherited = 0
            ) {
                int pixels = value == 0 ? inherited : static_cast<int>(std::round(value));
                if (Slider(label, pixels, min, max)) {
                    value = static_cast<float>(pixels);
                    draft.edits[path] = std::to_string(pixels);
                }
            }

            void Duration(const char* label, const char* path, std::chrono::milliseconds& duration) {
                int ms = static_cast<int>(duration.count());
                if (Slider(label, ms, 0, 1000, "%d ms")) {
                    duration = std::chrono::milliseconds{ms};
                    draft.edits[path] = "std::chrono::milliseconds{" + std::to_string(ms) + "}";
                }
            }

            void Draw(bool& testMotion) {
                auto& theme = draft.theme;
                Section(Icons::Palette, "Colors");
                Swatch("Primary", "accent.resting.background", theme.accent.resting.background);
                Swatch("On primary", "accent.resting.foreground", theme.accent.resting.foreground);
                Swatch("Canvas", "canvas", theme.canvas);
                Swatch("Surface", "surface", theme.surface);
                Swatch("Text", "text", theme.text);
                Swatch("Muted text", "mutedText", theme.mutedText);
                Swatch("Border", "border", theme.border);
                Swatch("Input fill", "inputFill", theme.inputFill);
                Swatch("Input border", "inputBorder", theme.inputBorder);

                Separator();
                Section(Icons::SlidersHorizontal, "Shape & spacing");
                auto& metrics = theme.metrics;
                Pixels("Height", "metrics.standard.height", metrics.standard.height, 24, 56);
                Pixels("Radius", "metrics.radius", metrics.radius, 0, 28);
                Pixels("Border width", "metrics.borderWidth", metrics.borderWidth, 0, 5);
                Pixels("Padding X", "metrics.standard.paddingX", metrics.standard.paddingX, 0, 30);
                Pixels("Padding Y", "metrics.standard.paddingY", metrics.standard.paddingY, 0, 16);
                Pixels("Card padding", "spacing.large", theme.spacing.large, 0, 36);
                Pixels("Spacing", "spacing.medium", theme.spacing.medium, 0, 24);
                Pixels("Icon gap", "metrics.gap", metrics.gap, 0, 20);
                auto size = theme.style.iconSize.value_or(metrics.iconSize);
                Pixels("Icon size", "style.iconSize", size, 10, 30);
                if (size != theme.style.iconSize.value_or(metrics.iconSize))
                    theme.style.iconSize = size;

                Separator();
                Section(Icons::Type, "Typography");
                Pixels("Heading", "typography.heading.size", theme.typography.heading.size, 14, 36, 22);
                Pixels("Body", "typography.body.size", theme.typography.body.size, 10, 24, 14);
                Pixels("Caption", "typography.caption.size", theme.typography.caption.size, 10, 20, 12);

                Separator();
                Section(Icons::MousePointer, "Interaction");
                Swatch("Hover", "accent.hovered", theme.accent.hovered);
                Swatch("Pressed", "accent.pressed", theme.accent.pressed);
                Swatch("Focus", "inputFocusBorder", theme.inputFocusBorder);
                Swatch("Disabled", "disabled.background", theme.disabled.background);
                Swatch("Disabled text", "disabled.foreground", theme.disabled.foreground);
                Swatch("Invalid", "destructive", theme.destructive);

                Separator();
                Section(Icons::Zap, "Motion");
                auto& motion = theme.motion;
                if (Switch("motion", "Animate transitions", motion.enabled))
                    draft.edits["motion.enabled"] = motion.enabled ? "true" : "false";
                int curve = static_cast<int>(motion.easing);
                Field("Easing");
                if (Select("easing", easing, curve, "Easing", 132, {.alignSelected = false})) {
                    motion.easing = static_cast<Easing>(curve);
                    draft.edits["motion.easing"] = std::string("ImGida::Easing::") + easing[curve].id;
                }
                Duration("Fast", "motion.fast", motion.fast);
                Duration("Normal", "motion.normal", motion.normal);
                Duration("Slow", "motion.slow", motion.slow);
                if (Button("test", "Test motion", {.variant = ButtonVariant::Outline, .icon = Icons::Zap}))
                    testMotion = !testMotion;
                // Keep the tracks readable regardless of the edited colors.
                auto sample = host;
                sample.motion = motion;
                const ThemeScope scope(sample, scale);
                const float target = testMotion ? 1.f : 0.f;
                Progress(Animate("fast", target, motion.fast, motion.easing), "Fast");
                Progress(Animate("normal", target), "Normal");
                Progress(Animate("slow", target, motion.slow, motion.easing), "Slow");
            }
        };
    } // namespace

    void Playground::Preview(const Theme& theme, float scale) {
        const ThemeScope scope(theme, scale);
        const auto area = ImGui::GetContentRegionAvail();
        const float inset = (area.x < 420 * scale ? 16 : 28) * scale;
        const float width = std::min(400 * scale, area.x - 2 * inset);
        const auto origin = ImGui::GetCursorScreenPos();
        const auto dot = ImGui::GetColorU32(theme.canvas.Mix(theme.text, .1f));
        auto& draw = *ImGui::GetWindowDrawList();
        for (float x = origin.x + 10 * scale; x < origin.x + area.x; x += 20 * scale)
            for (float y = origin.y + 10 * scale; y < origin.y + area.y; y += 20 * scale)
                draw.AddCircleFilled({x, y}, scale, dot, 6);

        const float y = m_CardHeight > 0 ? std::max(inset, (area.y - m_CardHeight) / 2) : inset;
        ImGui::SetCursorScreenPos({origin.x + (area.x - width) / 2, origin.y + y});
        Card(
            "workspace",
            [&] {
                Stack({.gap = theme.spacing.small}, [&] {
                    Heading("New workspace");
                    Caption("Give your team a place to share projects.");
                });
                Separator();
                Stack({.gap = theme.spacing.small}, [&] {
                    Text("Workspace name");
                    (void)Input("name", m_Name, {.placeholder = "Name", .invalid = m_Interaction == 3});
                });
                Stack({.gap = theme.spacing.small}, [&] {
                    Text("Access");
                    constexpr Option access[] = {{"team", "Everyone on the team"},
                                                 {"private", "Invite only"}};
                    (void)Select("access", access, m_Access);
                });
                (void)Switch("updates", "Email updates", m_Updates);
                Separator();
                const bool created = m_CreatedUntil > ImGui::GetTime();
                const auto state = m_Interaction == 1   ? ButtonState::Disabled
                                   : m_Interaction == 2 ? ButtonState::Busy
                                                        : ButtonState::Ready;
                if (Button(
                        "create", created ? "Created" : "Create workspace",
                        {
                            .state = state,
                            .width = width / scale,
                            .icon = created ? Icons::Check : Icons::FolderPlus,
                        }
                    ))
                    m_CreatedUntil = ImGui::GetTime() + 1.4;
            },
            {.width = width / scale}
        );
        m_CardHeight = ImGui::GetItemRectSize().y;
        ImGui::Dummy({0, std::max(0.f, inset - ImGui::GetStyle().ItemSpacing.y)});
    }

    void Playground::Draw(const Theme& host, ImFont* codeFont, float scale) {
        const auto colors = Colors(host.canvas.x < .5f);
        const auto origin = ImGui::GetCursorScreenPos();
        const auto size = ImGui::GetContentRegionAvail();
        const bool narrow = size.x < 660 * scale;
        const float margin = (narrow ? 14 : 20) * scale;
        const float header = (narrow ? 56 : 80) * scale;
        const float toolbar = 56 * scale;
        constexpr float divider = 8, minPreview = 366;
        const float sidebar = std::min(m_EditorWidth + divider, size.x / scale - minPreview) * scale;
        const auto at = [&](float x, float y) {
            ImGui::SetCursorScreenPos({origin.x + x, origin.y + y});
        };

        at(margin, 16 * scale);
        ImGui::PushFont(host.mediumFont, narrow ? 19 : 24);
        ImGui::TextUnformatted("Theme Playground");
        ImGui::PopFont();
        if (!narrow) {
            at(margin, 48 * scale);
            ImGui::TextColored(host.mutedText, "Customize a preset and try it on a live form.");
        }
        Rule({origin.x, origin.y + header}, size.x, colors.rule, scale);

        if (m_Mode < 0)
            m_Mode = host.canvas.x < .5f ? 1 : 0;
        at(margin, header + 12 * scale);
        const float selectWidth = narrow ? 145 : 204;
        if (Select("preset", presets, m_Preset, "Preset", selectWidth, {.alignSelected = false}))
            m_CopiedUntil = 0;
        at(margin + (selectWidth + 8) * scale, header + 12 * scale);
        if (Button(
                "mode", "", {.variant = ButtonVariant::Outline, .icon = m_Mode ? Icons::Sun : Icons::Moon}
            )) {
            m_Mode = 1 - m_Mode;
            m_CopiedUntil = 0;
        }
        Tooltip(m_Mode ? "Use the light preset" : "Use the dark preset");

        if (!narrow && m_Tab == 2)
            m_Tab = 0;
        constexpr Option tabs[] = {
            {"preview", "Preview", false, "", "", Icons::Eye},
            {"code", "C++", false, "", "", Icons::CodeXml},
            {"edit", "Edit", false, "", "", Icons::SlidersHorizontal},
        };
        at(narrow ? 210 * scale : sidebar + margin, header + 12 * scale);
        (void)Tabs("view", Options(tabs, narrow ? 3 : 2), m_Tab);
        if (!narrow && m_Tab == 0) {
            at(size.x - margin - 150 * scale, header + 12 * scale);
            (void)Select("state", states, m_Interaction, "State", 150, {.alignSelected = false});
        }

        const float top = header + toolbar;
        Rule({origin.x, origin.y + top - scale}, size.x, colors.rule, scale);
        auto [slot, inserted] = m_Drafts.try_emplace(2 * m_Preset + m_Mode);
        auto& draft = slot->second;
        auto& theme = draft.theme;
        at(size.x - margin - (narrow ? 148 : 196) * scale, (header - 32 * scale) / 2);
        const bool reset = Button(
            "reset", narrow ? "" : "Reset", {.variant = ButtonVariant::Ghost, .icon = Icons::RotateCcw}
        );
        Tooltip("Restore the selected preset");
        if (reset || inserted) {
            draft = {MakeTheme(static_cast<Preset>(m_Preset), m_Mode != 0)};
            theme.mediumFont = host.mediumFont;
            m_CopiedUntil = 0;
            if (reset)
                m_Interaction = 0;
        }

        const bool copied = ImGui::GetTime() < m_CopiedUntil;
        at(size.x - margin - 108 * scale, (header - 32 * scale) / 2);
        if (Button(
                "copy", copied ? "Copied" : "Copy C++",
                {.width = 108, .icon = copied ? Icons::Check : Icons::Copy}
            )) {
            ImGui::SetClipboardText(Export(draft, m_Preset, m_Mode != 0).c_str());
            m_CopiedUntil = ImGui::GetTime() + 1.4;
        }

        const auto controls = [&] {
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {margin, 12 * scale});
            ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6 * scale);
            ImGui::PushStyleVar(ImGuiStyleVar_GrabRounding, 4 * scale);
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, {6 * scale, 5 * scale});
            if (ImGui::BeginChild("controls", {}, ImGuiChildFlags_AlwaysUseWindowPadding)) {
                if (narrow)
                    (void)Select("state", states, m_Interaction, "State", 0, {.alignSelected = false});
                Inspector{draft, host, scale}.Draw(m_TestMotion);
            }
            ImGui::EndChild();
            ImGui::PopStyleVar(4);
        };
        const auto live = [&] {
            if (m_Tab == 1) {
                DrawSourceCode(Export(draft, m_Preset, m_Mode != 0).c_str(), host, codeFont, scale);
            } else {
                ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 0);
                ImGui::PushStyleColor(ImGuiCol_ChildBg, theme.canvas);
                if (ImGui::BeginChild("live"))
                    Preview(theme, scale);
                ImGui::EndChild();
                ImGui::PopStyleColor();
                ImGui::PopStyleVar();
            }
        };
        at(0, top);
        if (narrow) {
            if (m_Tab == 2)
                controls();
            else
                live();
        } else {
            (void)Splitter(
                "playground", m_EditorWidth, controls, live,
                {.minFirst = 260,
                 .minSecond = minPreview,
                 .thickness = divider,
                 .resetSize = editorWidth,
                 .style = colors.split.Divider()}
            );
        }
    }
} // namespace Gallery
