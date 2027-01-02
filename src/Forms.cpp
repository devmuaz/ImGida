#include <ImGida/Forms.hpp>
#include <ImGida/InputGroup.hpp>
#include <ImGida/Tooltip.hpp>

#include "detail/Icons.hpp"
#include "detail/Primitives.hpp"
#include "detail/TextEditor.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <type_traits>

namespace ImGida {
    bool SearchField(std::string_view id, std::string& query, const SearchFieldOptions& options) {
        const ComponentScope scope(Component::SearchField, options.style);
        const auto& t = scope.GetTheme();
        const auto& style = scope.GetStyle();
        Detail::Skin skin(id);
        const float width = skin.Width(style.width.value_or(options.width)) / scope.Scale();
        auto* storage = ImGui::GetStateStorage();
        const auto key = ImGui::GetID("focus-after-clear");
        const bool refocus = storage->GetBool(key);
        const float icon = t.metrics.iconSize;
        InputGroupSlots slots;
        if (icon > 0 && width >= icon + 36) {
            slots.leading = [&] {
                DrawIcon(options.icon ? options.icon : Detail::Icons::Search, icon, t.mutedText);
            };
        }
        bool cleared = false;
        // Keep the editor in the same table as the query changes so typing retains focus.
        if (options.clearable && width >= icon + 68) {
            slots.trailing = [&] {
                if (!query.empty())
                    cleared = Button(
                        "clear", "",
                        {.size = Size::ExtraSmall,
                         .variant = ButtonVariant::Ghost,
                         .icon = Detail::Icons::Clear}
                    );
            };
            slots.trailingWidth = t.metrics.extraSmall.height;
            slots.trailingInset = std::max(0.f, (t.ControlDimensions().height - slots.trailingWidth) / 2);
        }
        slots.focusEditor = options.focusEditor || refocus;
        auto editor = style;
        // The outer scope already applied the field's opacity. Preserve the input group's
        // own state-specific paints without dimming a second time.
        editor.normal = style.Resolve({.disabled = options.disabled});
        const Detail::StateOpacity opacity(editor.normal);
        editor.opacity.reset();
        editor.normal.opacity.reset();
        const bool edited = InputGroup(
            "query", query,
            {.placeholder = options.placeholder,
             .width = width,
             .disabled = options.disabled,
             .invalid = options.invalid,
             .style = editor,
             .onSubmit = options.onSubmit},
            slots
        );
        // The editor has already been submitted when its trailing action fires.
        if (cleared)
            query.clear();
        if (cleared || refocus)
            storage->SetBool(key, cleared);
        return cleared || edited;
    }

    bool PasswordField(
        std::string_view id,
        std::span<char> buffer,
        bool& revealed,
        const PasswordFieldOptions& options
    ) {
        if (std::find(buffer.begin(), buffer.end(), '\0') == buffer.end())
            return false;
        const ComponentScope scope(Component::PasswordField, options.style);
        Detail::Skin skin(id);
        const auto& theme = scope.GetTheme();
        const float width = skin.Width(options.width) / scope.Scale();
        const bool icons = options.showIcon && options.hideIcon;
        ButtonOptions action{.size = Size::ExtraSmall,
                             .variant = ButtonVariant::Ghost,
                             .icon = icons ? (revealed ? options.hideIcon : options.showIcon) : nullptr,
                             .showDisabledIcon = false,
                             .style = {.foreground = theme.mutedText}};
        // Reserve the same space in either state so revealing the text never moves the editor.
        action.width =
            icons ? ButtonWidth("", action)
                  : std::max(ButtonWidth(options.showLabel, action), ButtonWidth(options.hideLabel, action));
        InputGroupSlots slots;
        if (width >= 2 * action.width + theme.ControlDimensions().paddingX * 2) {
            slots.trailingWidth = action.width;
            slots.trailingInset =
                std::max(0.f, (theme.ControlDimensions().height - theme.metrics.extraSmall.height) / 2);
            slots.trailing = [&] {
                const auto label = revealed ? options.hideLabel : options.showLabel;
                if (Button("visibility", icons ? std::string_view{} : label, action))
                    revealed = !revealed;
                if (icons)
                    Tooltip(label);
            };
        }
        bool submitted = false;
        const auto editor = [&](ImVec2) {
            ImGuiInputTextFlags flags = ImGuiInputTextFlags_NoUndoRedo | ImGuiInputTextFlags_EnterReturnsTrue;
            if (!revealed)
                flags |= ImGuiInputTextFlags_Password;
            // Reset only the text editor. The input group's child window and button retain their IDs.
            ImGui::PushID(static_cast<int>(options.revision));
            submitted = ImGui::InputTextWithHint(
                "##editor", options.placeholder ? options.placeholder : "", buffer.data(), buffer.size(),
                flags
            );
            ImGui::PopID();
            return ImGui::IsItemEdited();
        };
        const bool edited = InputGroup(
            "password", editor,
            {.width = width,
             .disabled = options.disabled,
             .invalid = options.invalid,
             .style = scope.GetStyle()},
            slots
        );
        if (submitted && options.onSubmit)
            options.onSubmit();
        return edited;
    }

    namespace {
        template <class T>
        bool NumberEditor(
            std::string_view id,
            T& value,
            const NumberInputOptions& options,
            ImGuiDataType type
        ) {
            const ComponentScope scope(Component::NumberInput, options.style);
            Detail::Skin skin(id);
            skin.Surface();
            const auto& t = scope.GetTheme();
            const auto& metrics = t.ControlDimensions();
            const float scale = scope.Scale();
            skin.Var(ImGuiStyleVar_FrameBorderSize, t.metrics.borderWidth * scale);
            skin.Var(
                ImGuiStyleVar_FramePadding,
                {metrics.paddingX * scale,
                 (Detail::ControlHeight(metrics, scale) - ImGui::GetFontSize()) * .5f}
            );
            const double lowest = std::numeric_limits<T>::lowest(), highest = std::numeric_limits<T>::max();
            double min = std::max(lowest, options.min.value_or(lowest));
            double max = std::min(highest, options.max.value_or(highest));
            double step = options.step;
            if constexpr (std::is_integral_v<T>) {
                min = std::ceil(min);
                max = std::floor(max);
                if (step > 0)
                    step = std::max(1.0, std::round(step));
            }
            const bool disabled = options.disabled || !(min <= max);
            const float width = skin.Width(scope.GetStyle().width.value_or(options.width));
            const auto start = ImGui::GetCursorScreenPos();
            const bool hovered =
                !disabled && ImGui::IsWindowHovered() &&
                ImGui::IsMouseHoveringRect(start, {start.x + width, start.y + ImGui::GetFrameHeight()});
            const auto focusKey = ImGui::GetID("number-focus");
            auto& storage = *ImGui::GetStateStorage();
            const auto colors = scope.GetStyle().Resolve(
                {.hovered = hovered,
                 .pressed = hovered && ImGui::IsMouseDown(ImGuiMouseButton_Left),
                 .focused = !disabled && storage.GetInt(focusKey, -1) == ImGui::GetFrameCount() - 1,
                 .disabled = disabled,
                 .invalid = options.invalid}
            );
            if (colors.background) {
                skin.Color(ImGuiCol_FrameBg, *colors.background);
                skin.Color(ImGuiCol_Button, *colors.background);
            }
            if (colors.foreground)
                skin.Color(ImGuiCol_Text, *colors.foreground);
            if (options.invalid && !disabled)
                skin.Color(ImGuiCol_Border, t.destructive);
            else if (colors.border)
                skin.Color(ImGuiCol_Border, *colors.border);
            const Detail::StateOpacity opacity(colors);
            ImGui::BeginDisabled(disabled);
            const auto size = ImGui::GetFrameHeight() + ImGui::GetStyle().ItemInnerSpacing.x;
            const T delta = step > 0 && step <= highest ? static_cast<T>(step) : T{};
            const bool buttons = delta > 0 && width >= size * 2 + ImGui::GetFontSize() * 3;
            const auto flags = options.readOnly ? ImGuiInputTextFlags_ReadOnly : ImGuiInputTextFlags_None;
            T next = value;
            ImGui::SetNextItemWidth(width);
            const char* format = std::is_integral_v<T> ? "%d" : (sizeof(T) == 4 ? "%.7g" : "%.15g");
            const bool edit = ImGui::InputScalar(
                "##number", type, &next, buttons ? &delta : nullptr, nullptr, format, flags
            );
            const bool focused = !disabled && (ImGui::IsItemActive() || Detail::KeyboardFocusVisible());
            if (focused)
                storage.SetInt(focusKey, ImGui::GetFrameCount());
            Detail::EditorFocus(skin.style, options.invalid, focused);
            ImGui::EndDisabled();
            if (!edit || disabled || options.readOnly || !std::isfinite(static_cast<double>(next)))
                return false;
            next = static_cast<T>(std::clamp(static_cast<double>(next), min, max));
            if (next == value)
                return false;
            value = next;
            return true;
        }

        // Dear ImGui applies the host font scale after PushFont. Convert logical type sizes once.
        float FontSize(float logical, float scale) {
            const auto& host = ImGui::GetStyle();
            return logical > 0 ? logical * scale / std::max(.001f, host.FontScaleMain * host.FontScaleDpi)
                               : 0;
        }
    } // namespace

    bool NumberInput(std::string_view id, int& value, const NumberInputOptions& options) {
        return NumberEditor(id, value, options, ImGuiDataType_S32);
    }

    bool NumberInput(std::string_view id, float& value, const NumberInputOptions& options) {
        return NumberEditor(id, value, options, ImGuiDataType_Float);
    }

    bool NumberInput(std::string_view id, double& value, const NumberInputOptions& options) {
        return NumberEditor(id, value, options, ImGuiDataType_Double);
    }

    void FormRow(
        std::string_view id,
        std::string_view title,
        const Content& control,
        const FormRowOptions& options
    ) {
        const ComponentScope scope(Component::FormRow, options.style);
        const auto& theme = scope.GetTheme();
        const float scale = scope.Scale();
        Detail::Skin skin(id);
        const float width = std::max(1.f, ImGui::GetContentRegionAvail().x);
        const float gap = std::max(0.f, scope.GetStyle().gap.value_or(theme.spacing.large)) * scale;
        const float preferred = options.measureControl ? options.measureControl() : options.controlWidth;
        const float trailing = std::max(0.f, preferred) * scale;
        const bool hasText = !title.empty() || !options.description.empty();
        const bool stack =
            trailing <= 0 || width < trailing + gap + std::max(0.f, options.minLabelWidth) * scale;
        const float textWidth = stack ? width : width - trailing - gap;
        const auto start = ImGui::GetCursorScreenPos();
        const auto& label = theme.typography.label;
        const auto& description = theme.typography.description;
        const auto text = options.disabled ? theme.disabled.foreground : theme.text;
        const auto muted = options.disabled ? theme.disabled.foreground : theme.mutedText;
        auto* storage = ImGui::GetStateStorage();
        const auto heightKey = ImGui::GetID("control-height");
        const float estimate = storage->GetFloat(heightKey, theme.ControlDimensions().height) * scale;
        ImGui::BeginGroup();
        ImGui::BeginDisabled(options.disabled);
        const auto drawText = [&](float top, bool draw) {
            float height = 0;
            if (!title.empty()) {
                Detail::FontScope face(
                    label.font ? label.font : theme.mediumFont, FontSize(label.size, scale)
                );
                height += Detail::TextBlock(
                              title, textWidth, ImGui::GetFontSize() * 1.3f, true, {start.x, top},
                              draw ? ImGui::GetColorU32(text) : 0
                )
                              .y;
            }
            if (!options.description.empty()) {
                Detail::FontScope face(description.font, FontSize(description.size, scale));
                if (height > 0)
                    height += theme.spacing.small * scale;
                height += Detail::TextBlock(
                              options.description, textWidth, ImGui::GetFontSize() * 1.4f, true,
                              {start.x, top + height}, draw ? ImGui::GetColorU32(muted) : 0
                )
                              .y;
            }
            return height;
        };
        const float textHeight = drawText(start.y, false);
        const float rowHeight = std::max(textHeight, estimate);
        drawText(start.y + (stack ? 0 : (rowHeight - textHeight) / 2), true);
        bool focus = false;
        if (hasText && textWidth > 0 && textHeight > 0) {
            ImGui::InvisibleButton("label", {textWidth, stack ? textHeight : rowHeight});
            focus = ImGui::IsItemClicked();
        }
        if (control) {
            const float x = stack ? start.x : start.x + width - trailing;
            const float y = stack ? (hasText ? textHeight + theme.spacing.medium * scale : 0)
                                  : (rowHeight - estimate) / 2;
            // Child windows snap to pixels. A fractional group origin would feed the rounding
            // difference into the next height estimate and shift the control on every frame.
            ImGui::SetCursorScreenPos({x, std::round(start.y + y)});
            ImGui::BeginGroup();
            if (focus && !options.disabled)
                ImGui::SetKeyboardFocusHere();
            control();
            ImGui::EndGroup();
            storage->SetFloat(heightKey, ImGui::GetItemRectSize().y / scale);
        }
        ImGui::EndDisabled();
        ImGui::EndGroup();
    }
} // namespace ImGida
