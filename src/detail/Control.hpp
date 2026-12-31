#pragma once

#include "ThemeSelection.hpp"

#include <ImGida/Control.hpp>

#include <string_view>

namespace ImGida::Detail {

    const ControlMetrics& MetricsFor(const ThemeMetrics& metrics, Size size);
    float ControlHeight(const ControlMetrics& metrics, float scale);
    float ButtonFontSize(Size size);
    float ButtonIconSize(Size size, bool iconOnly);
    float ButtonRadius(Size size, float radius);

    class ControlScope {
      public:
        ControlScope(
            std::string_view id,
            float rounding,
            const ImVec4& focus,
            bool disabled,
            float disabledAlpha = 1.0f
        );
        ~ControlScope();

        ControlScope(const ControlScope&) = delete;
        ControlScope& operator=(const ControlScope&) = delete;

      private:
        bool m_Disabled;
    };

    struct FittedLabel {
        const char* begin;
        const char* prefixEnd;
        float prefixWidth;
        float width;
        bool truncated;

        void Draw(ImVec2 position, const ImVec4& clip, ImU32 color, ImDrawList* draw = nullptr) const;
    };

    class Label {
      public:
        enum class Rounding { Up, Down };
        explicit Label(std::string_view text, Rounding rounding = Rounding::Up);

        float Width() const {
            return m_Width;
        }

        std::string_view Text() const {
            return {m_Begin, static_cast<std::size_t>(m_End - m_Begin)};
        }

        bool Empty() const {
            return m_Begin == m_End;
        }

        FittedLabel Fit(float available) const;
        void ShowTooltip() const;

      private:
        const char* m_Begin;
        const char* m_End;
        const char* m_LineEnd;
        float m_Width;
    };

} // namespace ImGida::Detail
