#pragma once

#include <imgui.h>
#include <algorithm>
#include <array>
#include <bit>
#include <cctype>
#include <cstring>
#include <string_view>

namespace ImGida::Detail {

    // Immediate-mode menu items arrive one at a time. Resolve a typed prefix in display
    // order, then focus the matching stable ID as it is submitted on the following frame.
    class Typeahead {
      public:
        Typeahead()
            : m_Parent(m_Current), m_Store(ImGui::GetStateStorage()), m_Key(ImGui::GetID("##typeahead")) {
            m_Current = this;
            if (ImGui::IsWindowAppearing())
                m_Store->SetFloat(m_Key + 1, -1.f);
            m_Pending = ImGui::IsWindowAppearing() ? 0 : m_Store->GetInt(m_Key, 0);
            if (m_Store->GetInt(m_Key, 0))
                m_Store->SetInt(m_Key, 0);
            auto& io = ImGui::GetIO();
            if (!ImGui::IsWindowFocused() || io.KeyCtrl || io.KeyAlt || io.KeySuper ||
                io.InputQueueCharacters.empty())
                return;
            float now = static_cast<float>(ImGui::GetTime());
            if (!ImGui::IsWindowAppearing() && now - m_Store->GetFloat(m_Key + 1, -1) < .65f) {
                for (unsigned i = 0; i < sizeof(m_Prefix) / sizeof(int); ++i) {
                    int word = m_Store->GetInt(m_Key + 2 + i);
                    std::memcpy(m_Prefix.data() + sizeof(int) * i, &word, sizeof(word));
                }
                m_Length = std::find(m_Prefix.begin(), m_Prefix.end() - 1, '\0') - m_Prefix.begin();
            }
            for (ImWchar codepoint : io.InputQueueCharacters) {
                if (codepoint < 33 || codepoint > 126)
                    continue;
                char ch = static_cast<char>(std::tolower(static_cast<unsigned char>(codepoint)));
                m_Cycle = m_Length == 1 && ch == m_Prefix[0];
                if (!m_Cycle && m_Length + 1 < m_Prefix.size())
                    m_Prefix[m_Length++] = ch;
                m_Typed = true;
            }
            if (m_Typed) {
                for (unsigned i = 0; i < sizeof(m_Prefix) / sizeof(int); ++i) {
                    int word;
                    std::memcpy(&word, m_Prefix.data() + sizeof(int) * i, sizeof(word));
                    m_Store->SetInt(m_Key + 2 + i, word);
                }
                m_Store->SetFloat(m_Key + 1, now);
            }
        }

        ~Typeahead() {
            m_Current = m_Parent;
            if (m_Typed && m_First)
                m_Store->SetInt(m_Key, m_AfterFocus ? m_AfterFocus : m_First);
        }

        Typeahead(const Typeahead&) = delete;
        Typeahead& operator=(const Typeahead&) = delete;

        static void Item(std::string_view label, bool enabled, std::string_view description = {}) {
            if (!m_Current || !enabled)
                return;
            auto& state = *m_Current;
            auto item = std::bit_cast<int>(ImGui::GetItemID());
            if (!item)
                return;
            if (item == state.m_Pending) {
                ImGui::SetKeyboardFocusHere(-1);
                ImGui::SetNavCursorVisible(true);
            }
            if (!state.m_Typed)
                return;
            if (state.Matches(label) || (!description.empty() && state.Matches(description))) {
                if (!state.m_First)
                    state.m_First = item;
                if (state.m_Cycle && state.m_SawFocus && !state.m_AfterFocus)
                    state.m_AfterFocus = item;
            }
            state.m_SawFocus |= ImGui::IsItemFocused();
        }

      private:
        // Match the same characters we collect, so "withs" reaches "With Spinner".
        bool Matches(std::string_view label) const {
            for (std::size_t i = 0; i < m_Length; ++i) {
                while (label.starts_with(' '))
                    label.remove_prefix(1);
                if (label.empty() || std::tolower(static_cast<unsigned char>(label.front())) != m_Prefix[i])
                    return false;
                label.remove_prefix(1);
            }
            return true;
        }

        inline static thread_local Typeahead* m_Current = nullptr;
        Typeahead* m_Parent;
        ImGuiStorage* m_Store;
        ImGuiID m_Key;
        std::array<char, 24> m_Prefix{};
        std::size_t m_Length = 0;
        int m_Pending = 0, m_First = 0, m_AfterFocus = 0;
        bool m_Typed = false, m_Cycle = false, m_SawFocus = false;
    };
} // namespace ImGida::Detail
