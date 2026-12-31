#pragma once

#include <ImGida/Theme.hpp>

#include <map>
#include <string>

namespace Gallery {
    struct ThemeDraft {
        ImGida::Theme theme;
        std::map<std::string, std::string> edits{};
    };

    struct Playground {
        void Draw(const ImGida::Theme& host, ImFont* codeFont, float scale);

      private:
        void Preview(const ImGida::Theme& theme, float scale);

        std::map<int, ThemeDraft> m_Drafts;
        static constexpr float editorWidth = 282;
        float m_EditorWidth = editorWidth;
        int m_Preset = 0;
        int m_Mode = -1;
        int m_Tab = 0;
        int m_Interaction = 0;
        bool m_TestMotion = false;
        double m_CopiedUntil = 0;

        // Keep the sample form independent of theme changes.
        std::string m_Name = "Design library";
        int m_Access = 0;
        bool m_Updates = true;
        float m_CardHeight = 0;
        double m_CreatedUntil = 0;
    };
} // namespace Gallery
