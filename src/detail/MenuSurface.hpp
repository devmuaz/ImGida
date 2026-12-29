#pragma once

#include "Primitives.hpp"

namespace ImGida::Detail {
    void MenuSurface(Skin& skin);
    void MenuShadow(bool large = false);
    void MenuShadow(ImVec2 origin, ImVec2 size, bool large = false);
    void DropdownAtAnchor(Skin& skin, bool activated, const Content& items, bool alignEnd = false);
    enum class MenuKind { Dropdown, Menubar, Context };
    void MenuBody(const Content& items, MenuKind kind = MenuKind::Dropdown, bool submenu = false);
    void MenuContents(const Content& items, MenuKind kind, bool submenu = false);
    void HideNativeMenu(Skin& skin);
    std::string_view VisibleMenuLabel(const char* label);
} // namespace ImGida::Detail
