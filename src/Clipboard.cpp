#include <ImGida/Clipboard.hpp>
#include <imgui.h>
#include <string>

namespace ImGida {
    bool CanCopyToClipboard() {
        return ImGui::GetCurrentContext() && ImGui::GetPlatformIO().Platform_SetClipboardTextFn;
    }

    bool CopyToClipboard(std::string_view text) {
        if (!CanCopyToClipboard() || text.empty() || text.find('\0') != std::string_view::npos)
            return false;
        ImGui::SetClipboardText(std::string(text).c_str());
        return true;
    }
} // namespace ImGida
