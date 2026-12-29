#pragma once

#include <ImGida/Icon.hpp>

namespace ImGida::Detail::Icons {

    void Disabled(ImDrawList& draw, ImVec2 center, float diameter, ImU32 foreground);
    void Selected(ImDrawList& draw, ImVec2 center, float diameter, ImU32 foreground);
    void Indeterminate(ImDrawList& draw, ImVec2 center, float diameter, ImU32 foreground);
    void Expand(ImDrawList& draw, ImVec2 center, float diameter, ImU32 foreground);
    void Submenu(ImDrawList& draw, ImVec2 center, float diameter, ImU32 foreground);
    void Overflow(ImDrawList& draw, ImVec2 center, float diameter, ImU32 foreground);
    void Loading(ImDrawList& draw, ImVec2 center, float diameter, ImU32 foreground);
    void Close(ImDrawList& draw, ImVec2 center, float diameter, ImU32 foreground);
    void Copy(ImDrawList& draw, ImVec2 center, float diameter, ImU32 foreground);
    void Retry(ImDrawList& draw, ImVec2 center, float diameter, ImU32 foreground);
    void File(ImDrawList& draw, ImVec2 center, float diameter, ImU32 foreground);
    void Search(ImDrawList& draw, ImVec2 center, float diameter, ImU32 foreground);
    void CommandKey(ImDrawList& draw, ImVec2 center, float diameter, ImU32 foreground);
    void ReturnKey(ImDrawList& draw, ImVec2 center, float diameter, ImU32 foreground);
    void BackspaceKey(ImDrawList& draw, ImVec2 center, float diameter, ImU32 foreground);

    inline constexpr Icon BreadcrumbSeparator = Submenu;
    inline constexpr Icon DigitSeparator = Indeterminate;
    inline constexpr Icon Clear = Close;
    inline constexpr Icon Remove = Close;

} // namespace ImGida::Detail::Icons
