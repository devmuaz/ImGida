#include <ImGida/Dialog.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Modal.hpp"
#include "detail/Primitives.hpp"

namespace ImGida {
    void Dialog(
        std::string_view id,
        std::string_view title,
        std::string_view description,
        bool& open,
        const Content& body,
        float width
    ) {
        Dialog(id, title, description, open, body, {.width = width});
    }

    void Dialog(
        std::string_view id,
        std::string_view title,
        std::string_view description,
        bool& open,
        const Content& body,
        const DialogOptions& options
    ) {
        ComponentScope componentScope(Component::Dialog, options.style, false);
        Detail::Modal(
            id, title, description, open, body, options, Detail::ModalKind::Dialog, options.dismissOnEscape
        );
    }

    void DialogParagraph(std::string_view text) {
        ComponentScope componentScope(Component::Dialog);
        if (text.empty())
            return;
        const float line = ImGui::GetFontSize() * 1.5f;
        ImGui::Dummy(
            Detail::TextBlock(
                text, ImGui::GetContentRegionAvail().x, line, true, ImGui::GetCursorScreenPos(),
                ImGui::GetColorU32(ImGuiCol_Text)
            )
        );
    }

    void DialogFooter(const Content& actions) {
        ComponentScope componentScope(Component::Dialog);
        Detail::ModalFooter(actions);
    }
} // namespace ImGida
