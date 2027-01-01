#pragma once

#include <ImGida/Dialog.hpp>

namespace ImGida::Detail {
    enum class ModalKind { Dialog, Alert, Command };

    void Modal(
        std::string_view id,
        std::string_view title,
        std::string_view description,
        bool& open,
        const Content& body,
        const DialogOptions& options,
        ModalKind kind,
        bool dismissOnEscape = true
    );
    void ModalFooter(
        const Content& actions,
        float actionWidth = 0,
        DialogFooterAlign align = DialogFooterAlign::End
    );
} // namespace ImGida::Detail
