#include <ImGida/Theme.hpp>
#include "detail/ThemeSelection.hpp"

#include <cassert>
#include <cmath>

namespace ImGida {
    namespace {

        constexpr ImVec4 Rgb(unsigned value) {
            constexpr float channel = 1.0f / 255.0f;
            return {((value >> 16) & 0xff) * channel, ((value >> 8) & 0xff) * channel,
                    (value & 0xff) * channel, 1.0f};
        }

        const Theme light{
            .canvas = Rgb(0xFFFFFF),
            .surface = Rgb(0xFFFFFF),
            .text = Rgb(0x0A0A0A),
            .mutedText = Rgb(0x737373),
            .border = Rgb(0xE5E5E5),
            .focus = Rgb(0xA1A1A1),
            .accent = {{Rgb(0x171717), Rgb(0xFAFAFA)}, Rgb(0x303030), Rgb(0x414141)},
            .neutral = {{Rgb(0xF5F5F5), Rgb(0x171717)}, Rgb(0xEBEBEB), Rgb(0xE3E3E3)},
            .disabled = {Rgb(0xF2F2F2), Rgb(0x6D6D6D)},
            .inputBorder = Rgb(0xE5E5E5),
            .switchOff = {{Rgb(0xE5E5E5), Rgb(0xFFFFFF)}, Rgb(0xDADADA), Rgb(0xCECECE)},
            .destructive = Rgb(0xBA1F1F),
            .inputFill = Rgb(0xFFFFFF),
            .destructiveOpacity = 0.10f,
            .menuHighlight = Rgb(0xF5F5F5),
            .inputFocusBorder = Rgb(0xC4C8CE),
        };

        const Theme dark{
            .canvas = Rgb(0x0A0A0A),
            .surface = Rgb(0x171717),
            .text = Rgb(0xFAFAFA),
            .mutedText = Rgb(0xA3A3A3),
            .border = Rgb(0x282828),
            .focus = Rgb(0x737373),
            .accent = {{Rgb(0xE5E5E5), Rgb(0x171717)}, Rgb(0xCCCCCC), Rgb(0xB8B8B8)},
            .neutral = {{Rgb(0x262626), Rgb(0xFAFAFA)}, Rgb(0x333333), Rgb(0x404040)},
            .disabled = {Rgb(0x232323), Rgb(0x999999)},
            .inputBorder = Rgb(0x333333),
            .switchOff = {{Rgb(0x333333), Rgb(0xE5E5E5)}, Rgb(0x414141), Rgb(0x4C4C4C)},
            .destructive = Rgb(0xFF6467),
            .inputFill = {1, 1, 1, 0.045f},
            .destructiveOpacity = 0.20f,
            .menuHighlight = Rgb(0x404040),
            .inputFocusBorder = Rgb(0x737373),
        };

        thread_local const ThemeScope* activeScope = nullptr;

    } // namespace

    const Theme& LightTheme() noexcept {
        return light;
    }

    const Theme& DarkTheme() noexcept {
        return dark;
    }

    Theme MakeTheme(Preset preset, bool dark) {
        Theme theme = dark ? DarkTheme() : LightTheme();
        auto& m = theme.metrics;
        const auto primary = [&](unsigned lightColor, unsigned darkColor) {
            const Color base = Color::FromRGB(dark ? darkColor : lightColor);
            const Color ink = Color::FromRGB(dark ? 0x090D13 : 0xFFFFFF);
            theme.accent = {{base, ink}, base.Mix(ink, .10f), base.Mix(ink, .22f)};
            theme.inputFocusBorder = theme.focus = base;
        };
        switch (preset) {
        case Preset::Default:
            break;
        case Preset::Compact:
            theme.spacing = {3, 6, 12};
            m.standard = {24, 8, 3};
            m.compact = {22, 6, 2};
            m.extraSmall = {20, 5, 1};
            m.optionHeight = 24;
            m.commandHeight = 26;
            m.switchHeight = 16;
            m.switchWidth = 28;
            m.gap = m.radius = m.popupRadius = 4;
            m.iconSize = 14;
            theme.typography.body.size = 13;
            theme.typography.heading.size = 18;
            primary(0x245EC2, 0x88B8FF);
            break;
        case Preset::Soft:
            m.radius = m.popupRadius = 18;
            m.standard = {40, 16, 6};
            m.gap = 10;
            theme.spacing = {6, 12, 24};
            theme.canvas = Color::FromRGB(dark ? 0x201B30 : 0xF6F3FF);
            theme.surface = Color::FromRGB(dark ? 0x2B233F : 0xFFFFFF);
            theme.inputFill = theme.surface;
            theme.border = theme.inputBorder = Color::FromRGB(dark ? 0x534568 : 0xDAD1F4);
            theme.menuHighlight = Color::FromRGB(dark ? 0x473660 : 0xEFE8FF);
            primary(0x7141CC, 0xC7ABFF);
            break;
        case Preset::Minimal:
            m.radius = m.popupRadius = 3;
            m.borderWidth = 0;
            theme.inputBorder = theme.border.Alpha(0);
            theme.inputFill = theme.neutral.resting.background;
            theme.surface = theme.canvas;
            theme.spacing = {6, 12, 20};
            primary(0x047766, 0x5ADAC7);
            break;
        case Preset::Industrial:
            m.radius = m.popupRadius = m.checkboxRadius = 0;
            m.borderWidth = 2;
            theme.canvas = Color::FromRGB(dark ? 0x16191C : 0xF2F3F4);
            theme.inputFill = theme.surface = Color::FromRGB(dark ? 0x252B30 : 0xFFFFFF);
            theme.inputBorder = theme.border = Color::FromRGB(dark ? 0x82919F : 0x434A50);
            m.standard = {36, 12, 6};
            primary(0xAE4300, 0xFFAD52);
            break;
        case Preset::HighContrast:
            theme.canvas = theme.surface = theme.inputFill = Color::FromRGB(dark ? 0 : 0xFFFFFF);
            theme.text = theme.border = theme.inputBorder = theme.mutedText =
                Color::FromRGB(dark ? 0xFFFFFF : 0);
            theme.menuHighlight = Color::FromRGB(dark ? 0x303D65 : 0xCCDFFF);
            m.borderWidth = 2;
            m.standard = {40, 14, 7};
            m.radius = 4;
            theme.typography.body.size = 16;
            theme.motion.enabled = false;
            primary(0x0026A8, 0xFFEB20);
            break;
        }
        theme.tooltip = {theme.text, theme.canvas};
        return theme;
    }

    ThemeScope::ThemeScope(const Theme& theme, float scale) noexcept
        : m_Theme(theme), m_Scale(std::isfinite(scale) && scale > 0.0f ? scale : 1.0f),
          m_Context(ImGui::GetCurrentContext()), m_Previous(activeScope) {
        assert(m_Context && "ImGida::ThemeScope requires an active ImGui context");
        activeScope = this;
    }

    ThemeScope::~ThemeScope() {
        assert(activeScope == this && "ImGida::ThemeScope must be destroyed in nesting order");
        activeScope = m_Previous;
    }

    Detail::ThemeSelection Detail::ThemeSelection::Current() noexcept {
        // A host can switch ImGui contexts on the same thread while a theme scope is still alive.
        const ImGuiContext* context = ImGui::GetCurrentContext();
        for (const ThemeScope* scope = activeScope; scope; scope = scope->m_Previous) {
            if (scope->m_Context == context) {
                return {scope->m_Theme, scope->m_Scale};
            }
        }
        return {DarkTheme(), 1.0f};
    }

} // namespace ImGida
