#include <ImGida/Clipboard.hpp>
#include <ImGida/InputGroup.hpp>
#include <ImGida/Theme.hpp>
#include <ImGida/Tooltip.hpp>
#include "detail/Icons.hpp"
#include "detail/TextEditor.hpp"
#include <algorithm>
#include <functional>

namespace ImGida {
    bool InputGroup(
        std::string_view id,
        std::string& value,
        const InputOptions& opt,
        const Content& leading,
        const Content& trailing
    ) {
        return InputGroup(id, value, opt, InputGroupSlots{.leading = leading, .trailing = trailing});
    }

    namespace {
        template <typename DrawEditor>
        bool DrawInputGroup(
            std::string_view id,
            const InputOptions& opt,
            const InputGroupSlots& slots,
            DrawEditor editor
        ) {
            const auto& leading = slots.leading;
            const auto& trailing = slots.trailing;
            Detail::Skin skin(id);
            const auto& [t, s] = skin.style;
            skin.Surface();
            skin.Var(ImGuiStyleVar_ChildRounding, t.metrics.radius * s);
            skin.Var(ImGuiStyleVar_ChildBorderSize, t.metrics.borderWidth * s);
            const bool block = slots.above || slots.below || slots.multilineHeight > 0;
            const float paddingX = t.ControlDimensions().paddingX * s;
            skin.Var(ImGuiStyleVar_WindowPadding, {paddingX, block ? 8 * s : 0});
            skin.Var(ImGuiStyleVar_DisabledAlpha, .5f);
            const float rowHeight = std::max(t.ControlDimensions().height * s, ImGui::GetFrameHeight());
            const ImGuiChildFlags autoHeight =
                block ? ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysAutoResize : 0;
            bool edited = false, active = false;
            ImGui::BeginDisabled(opt.disabled);
            skin.Var(ImGuiStyleVar_CellPadding, {2 * s, 0});
            if (ImGui::BeginChild(
                    "##group", {skin.Width(opt.width), block ? 0.f : rowHeight},
                    autoHeight | ImGuiChildFlags_Borders | ImGuiChildFlags_NavFlattened,
                    ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBackground
                )) {
                ImGui::PushStyleVar(
                    ImGuiStyleVar_ItemSpacing, {t.metrics.fieldGap * s, t.metrics.fieldGap * s}
                );
                auto* storage = ImGui::GetStateStorage();
                const ImGuiID focus = ImGui::GetID("##focus");
                if (slots.above)
                    slots.above();
                auto submit = [&] {
                    if ((slots.focusEditor || storage->GetBool(focus)) && !opt.disabled) {
                        // Transfer navigation to this child first. Otherwise a later sibling can
                        // reclaim its previous navigation ID before the focus request resolves.
                        ImGui::SetWindowFocus();
                        ImGui::SetKeyboardFocusHere();
                    }
                    edited = editor();
                    active = ImGui::IsItemActive() || Detail::KeyboardFocusVisible();
                };
                auto extraSpace = [&](float inset) {
                    return paddingX - std::max(0.f, inset) * s;
                };
                if (leading) {
                    // Measure in the full row. An auto-sized table column would constrain
                    // a leading button to its own first-frame width.
                    const auto start = ImGui::GetCursorScreenPos();
                    ImGui::SetCursorScreenPos({start.x - extraSpace(slots.addonInset), start.y});
                    Detail::CenterSlot("leading", leading, rowHeight);
                    ImGui::SetCursorScreenPos({ImGui::GetItemRectMax().x + 4 * s, start.y});
                }
                if (trailing) {
                    const float extra = extraSpace(slots.trailingInset.value_or(slots.addonInset));
                    const float width = std::max(1.f, ImGui::GetContentRegionAvail().x + extra);
                    if (ImGui::BeginTable("parts", 2, ImGuiTableFlags_SizingStretchProp, {width, 0})) {
                        ImGui::TableSetupColumn("editor", ImGuiTableColumnFlags_WidthStretch);
                        ImGui::TableSetupColumn(
                            "suffix", ImGuiTableColumnFlags_WidthFixed,
                            std::min(std::max(1.f, slots.trailingWidth) * s, width * .5f)
                        );
                        ImGui::TableNextColumn();
                        submit();
                        ImGui::TableNextColumn();
                        // Start a fresh baseline so text doesn't inherit the editor's frame padding.
                        const auto start = ImGui::GetCursorScreenPos();
                        ImGui::Dummy({});
                        ImGui::SetCursorScreenPos(start);
                        Detail::CenterSlot("trailing", trailing, rowHeight);
                        ImGui::EndTable();
                    }
                } else {
                    submit();
                }
                if (slots.below)
                    slots.below();
                // Defer clicks on passive add-ons until the next submission of the editor.
                // Interactive add-ons own their clicks, including actions that open a popup.
                const bool request = !opt.disabled && ImGui::IsMouseClicked(ImGuiMouseButton_Left) &&
                                     ImGui::IsWindowHovered() && !ImGui::IsAnyItemHovered() &&
                                     !ImGui::IsAnyItemActive();
                if (request || storage->GetBool(focus))
                    storage->SetBool(focus, request);
                ImGui::PopStyleVar();
            }
            ImGui::EndChild();
            // The parent paints the shared surface behind the transparent child. A child
            // background can otherwise cover the focus border when draw lists are split.
            if (ImGui::IsItemVisible()) {
                const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
                auto* draw = ImGui::GetWindowDrawList();
                const float radius = t.metrics.radius * s;
                const auto paint = CurrentStyle().Resolve(
                    {.hovered = !opt.disabled && ImGui::IsItemHovered(),
                     .focused = active,
                     .disabled = opt.disabled,
                     .invalid = opt.invalid}
                );
                const Detail::StateOpacity opacity(paint);
                const auto fill =
                    paint.background.value_or(opt.disabled ? t.neutral.resting.background : t.inputFill);
                draw->AddRectFilled(a, b, ImGui::GetColorU32(fill), radius);
                if (active)
                    Detail::EditorFocus(skin.style, opt.invalid, true);
                else
                    draw->AddRect(
                        a, b,
                        ImGui::GetColorU32(
                            paint.border.value_or(opt.invalid ? t.destructive : t.inputBorder)
                        ),
                        radius, 0, t.metrics.borderWidth * s
                    );
            }
            ImGui::EndDisabled();
            return edited;
        }
    } // namespace

    bool InputGroup(
        std::string_view id,
        std::string& value,
        const InputOptions& opt,
        const InputGroupSlots& slots
    ) {
        ComponentScope componentScope(Component::InputGroup, opt.style);
        return DrawInputGroup(id, opt, slots, [&] {
            auto options = opt;
            options.width = 0;
            return Detail::Editor("text", value, options, std::max(0.f, slots.multilineHeight), true);
        });
    }

    bool InputGroup(
        std::string_view id,
        const InputGroupControl& editor,
        const InputOptions& opt,
        const InputGroupSlots& slots
    ) {
        ComponentScope componentScope(Component::InputGroup, opt.style);
        if (!editor)
            return false;
        return DrawInputGroup(id, opt, slots, [&] {
            Detail::Skin control("text");
            control.Color(ImGuiCol_FrameBg, {});
            control.Color(ImGuiCol_NavCursor, {});
            control.Var(ImGuiStyleVar_FrameBorderSize, 0);
            const float scale = control.style.scale;
            const bool multiline = slots.multilineHeight > 0;
            const float height = multiline ? slots.multilineHeight * scale : ImGui::GetFrameHeight();
            const float pad = multiline ? 4 * scale : ImGui::GetStyle().FramePadding.y;
            control.Var(ImGuiStyleVar_FramePadding, {0, pad});
            const float width = std::max(1.f, ImGui::GetContentRegionAvail().x);
            ImGui::PushItemWidth(width);
            const bool changed = editor({width, height});
            ImGui::PopItemWidth();
            return changed;
        });
    }

    bool CopyField(std::string_view id, std::string_view value, const CopyFieldOptions& options) {
        const auto& theme = CurrentTheme();
        const float side = theme.metrics.extraSmall.height;
        bool copied = false;
        std::string text(value);
        InputGroupSlots slots;
        slots.trailingWidth = side;
        slots.trailingInset = std::max(0.f, (theme.ControlDimensions().height - side) / 2);
        slots.trailing = [&] {
            if (ImGui::GetContentRegionAvail().x + 1 < side * CurrentScale())
                return;
            auto& storage = *ImGui::GetStateStorage();
            const auto until = ImGui::GetID("copied-until");
            const auto source = ImGui::GetID("copied-value");
            const auto now = static_cast<float>(ImGui::GetTime());
            const auto fingerprint = [&] {
                return static_cast<int>(std::hash<std::string_view>{}(value));
            };
            bool feedback = now < storage.GetFloat(until);
            if (feedback && storage.GetInt(source) != fingerprint()) {
                storage.SetFloat(until, 0);
                feedback = false;
            }
            const Icon idle = options.copyIcon ? options.copyIcon : Detail::Icons::Copy;
            const Icon done = options.copiedIcon ? options.copiedIcon : Detail::Icons::Selected;
            const bool enabled = !value.empty() && CanCopyToClipboard();
            const bool clicked = Button(
                "copy", "",
                {.size = Size::ExtraSmall,
                 .variant = ButtonVariant::Ghost,
                 .state = enabled ? ButtonState::Ready : ButtonState::Disabled,
                 .icon = feedback ? done : idle,
                 .showDisabledIcon = false,
                 .style = {.foreground = theme.mutedText}}
            );
            copied = clicked && CopyToClipboard(value);
            if (copied) {
                storage.SetFloat(until, now + 1.5f);
                storage.SetInt(source, fingerprint());
            }
            Tooltip(copied || feedback ? options.copiedLabel : options.copyLabel);
        };
        (void)InputGroup(
            id, text,
            {.width = options.width, .disabled = options.disabled, .readOnly = true, .style = options.style},
            slots
        );
        return copied;
    }
} // namespace ImGida
