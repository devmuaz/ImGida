#include <ImGida/Control.hpp>
#include "detail/Control.hpp"

#include <algorithm>
#include <cfloat>
#include <cmath>

#if IMGUI_VERSION_NUM < 19270
#error ImGida requires Dear ImGui 1.92.7 or newer.
#endif

namespace ImGida {
    const ControlMetrics& Theme::ControlDimensions() const {
        return Detail::MetricsFor(metrics, controlSize);
    }
} // namespace ImGida

namespace ImGida::Detail {
    namespace {

        constexpr char ellipsis[] = "...";

    } // namespace

    const ControlMetrics& MetricsFor(const ThemeMetrics& metrics, Size size) {
        switch (size) {
        case Size::ExtraSmall:
            return metrics.extraSmall;
        case Size::Large:
            return metrics.large;
        case Size::Compact:
            return metrics.compact;
        case Size::Comfortable:
            return metrics.comfortable;
        case Size::Standard:
            return metrics.standard;
        }
        return metrics.standard;
    }

    float ControlHeight(const ControlMetrics& metrics, float scale) {
        return std::ceil(
            std::max(metrics.height * scale, ImGui::GetFontSize() + 2.0f * metrics.paddingY * scale)
        );
    }

    float ButtonFontSize(Size size) {
        const float base = ImGui::GetStyle().FontSizeBase;
        if (size == Size::ExtraSmall)
            return base * (12.f / 14);
        return size == Size::Compact ? base * (12.8f / 14) : 0.f;
    }

    float ButtonIconSize(Size size, bool iconOnly) {
        if (size == Size::ExtraSmall)
            return 12.f;
        return size == Size::Compact && !iconOnly ? 14.f : 16.f;
    }

    float ButtonRadius(Size size, float radius) {
        return size == Size::ExtraSmall || size == Size::Compact ? radius * .8f : radius;
    }

    ControlScope::ControlScope(
        std::string_view id,
        float rounding,
        const ImVec4& focus,
        bool disabled,
        float disabledAlpha
    )
        : m_Disabled(disabled) {
        const char* idBegin = id.empty() ? "" : id.data();
        ImGui::PushID(idBegin, idBegin + id.size());
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, rounding);
        ImGui::PushStyleColor(ImGuiCol_NavCursor, focus);
        if (m_Disabled) {
            ImGui::PushStyleVar(ImGuiStyleVar_DisabledAlpha, disabledAlpha);
            ImGui::BeginDisabled();
        }
    }

    ControlScope::~ControlScope() {
        if (m_Disabled) {
            ImGui::EndDisabled();
            ImGui::PopStyleVar();
        }
        ImGui::PopStyleColor();
        ImGui::PopStyleVar();
        ImGui::PopID();
    }

    Label::Label(std::string_view text, Rounding rounding)
        : m_Begin(text.empty() ? "" : text.data()), m_End(m_Begin + text.size()),
          m_LineEnd(m_Begin + std::min(text.size(), text.find_first_of("\r\n"))),
          m_Width(
              rounding == Rounding::Up
                  ? ImGui::CalcTextSize(m_Begin, m_LineEnd).x
                  : std::floor(
                        ImGui::GetFont()
                            ->CalcTextSizeA(ImGui::GetFontSize(), FLT_MAX, 0, m_Begin, m_LineEnd)
                            .x
                    )
          ) {
    }

    FittedLabel Label::Fit(float available) const {
        if (m_LineEnd == m_End && m_Width <= available) {
            return {m_Begin, m_LineEnd, m_Width, m_Width, false};
        }

        // Reserve the ellipsis first, then let the font find a UTF-8 boundary that fits.
        const float suffixWidth = ImGui::CalcTextSize(ellipsis).x;
        const char* prefixEnd = m_Begin;
        float prefixWidth = 0.0f;
        if (available > suffixWidth) {
            prefixWidth =
                ImGui::GetFont()
                    ->CalcTextSizeA(
                        ImGui::GetFontSize(), available - suffixWidth, 0.0f, m_Begin, m_LineEnd, &prefixEnd
                    )
                    .x;
        }
        return {m_Begin, prefixEnd, prefixWidth, std::min(available, prefixWidth + suffixWidth), true};
    }

    void FittedLabel::Draw(ImVec2 position, const ImVec4& clip, ImU32 color, ImDrawList* draw) const {
        if (width <= 0.0f) {
            return;
        }

        if (!draw)
            draw = ImGui::GetWindowDrawList();
        ImFont* font = ImGui::GetFont();
        const float fontSize = ImGui::GetFontSize();
        draw->AddText(font, fontSize, position, color, begin, prefixEnd, 0.0f, &clip);
        if (truncated) {
            position.x += prefixWidth;
            draw->AddText(font, fontSize, position, color, ellipsis, nullptr, 0.0f, &clip);
        }
    }

} // namespace ImGida::Detail
