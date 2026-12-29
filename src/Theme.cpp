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

        constexpr Theme light{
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

        constexpr Theme dark{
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
