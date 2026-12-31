#include <ImGida/Field.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Primitives.hpp"
#include <algorithm>

namespace ImGida {
    void FieldDescription(std::string_view text, float width) {
        ComponentScope componentScope(Component::Field);
        const auto [theme, scale] = Detail::ThemeSelection::Current();
        const auto role = theme.typography.description;
        Detail::FontScope font(CurrentStyle().font ? CurrentStyle().font : role.font, Detail::RoleSize(role));
        const float inset = width > 0 ? std::max(0.f, ImGui::GetContentRegionAvail().x - width * scale) : 0;
        Detail::Text(text, theme.mutedText, {.rightInset = inset});
    }

    namespace {
        void StackFields(
            std::string_view id,
            std::string_view legend,
            std::string_view description,
            const Content& fields,
            float gap
        ) {
            Detail::Skin skin(id);
            const auto& [t, s] = skin.style;
            ImGui::BeginGroup();
            if (!legend.empty() || !description.empty()) {
                ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 16 * s);
                ImGui::BeginGroup();
                ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 2 * s);
                if (!legend.empty()) {
                    Detail::FontScope face(t.mediumFont, ImGui::GetStyle().FontSizeBase * 16 / 14);
                    Detail::Text(legend, t.text);
                }
                FieldDescription(description);
                ImGui::PopStyleVar();
                ImGui::EndGroup();
                ImGui::PopStyleVar();
            }
            if (fields) {
                ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, std::max(0.f, gap) * s);
                fields();
                ImGui::PopStyleVar();
            }
            ImGui::EndGroup();
        }
    } // namespace

    void FieldGroup(std::string_view id, const Content& fields, float gap) {
        ComponentScope componentScope(Component::Field);
        StackFields(id, {}, {}, fields, gap);
    }

    void FieldSet(
        std::string_view id,
        std::string_view legend,
        const Content& fields,
        std::string_view description
    ) {
        ComponentScope componentScope(Component::Field);
        StackFields(id, legend, description, fields, 20);
    }

    void FieldRow(std::string_view id, std::initializer_list<FieldColumn> fields, float gap, float minWidth) {
        ComponentScope componentScope(Component::Field);
        if (fields.size() == 0)
            return;
        Detail::Skin skin(id);
        const float s = skin.style.scale;
        const float spacing = std::max(0.f, gap) * s;
        const auto count = static_cast<int>(fields.size());
        const float width = count * std::max(0.f, minWidth) * s + (count - 1) * spacing;
        // Keep the table ID scope when stacking so active editors survive a resize.
        constexpr int maxTableColumns = 512; // Dear ImGui 1.92.7
        const int columns = count > maxTableColumns || width > ImGui::GetContentRegionAvail().x ? 1 : count;
        ImGui::BeginGroup();
        ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, {spacing / 2, 0});
        if (ImGui::BeginTable(
                "##row", columns, ImGuiTableFlags_SizingStretchSame | ImGuiTableFlags_NoPadOuterX
            )) {
            for (const auto& field : fields) {
                ImGui::TableNextColumn();
                if (ImGui::TableGetRowIndex() > 0)
                    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + spacing);
                Field(field.id, field.label, field.control, field.options);
            }
            ImGui::EndTable();
        }
        ImGui::PopStyleVar();
        ImGui::EndGroup();
    }

    void Field(std::string_view id, std::string_view label, const Content& control, const FieldOptions& opt) {
        ComponentScope componentScope(Component::Field, opt.style);
        Detail::Skin skin(id);
        const auto& [t, s] = skin.style;
        ImGui::BeginGroup();
        skin.Var(ImGuiStyleVar_DisabledAlpha, .5f);
        ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, t.metrics.fieldGap * s);
        ImGui::BeginDisabled(opt.disabled);
        const float pad = opt.orientation == Orientation::Vertical ? t.metrics.fieldLabelPaddingY * s : 0;
        const bool above =
            opt.descriptionAbove && opt.orientation == Orientation::Vertical && !opt.description.empty();
        if (above)
            ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 4 * s);
        const bool focus =
            Detail::InteractiveLabel(label, opt.invalid ? t.destructive : t.text, opt.disabled, pad);
        if (opt.required && !label.empty()) {
            ImGui::SameLine(0, 8 * s);
            Detail::Text("*", t.destructive, {.medium = true, .tight = true, .paddingY = pad});
        }
        if (above) {
            ImGui::PopStyleVar();
            FieldDescription(opt.description);
        }
        if (opt.orientation == Orientation::Horizontal && !label.empty())
            ImGui::SameLine();
        if (focus)
            ImGui::SetKeyboardFocusHere();
        if (control)
            control();
        ImGui::EndDisabled();
        if (!above)
            FieldDescription(opt.description);
        Detail::Text(opt.error, t.destructive);
        ImGui::PopStyleVar();
        ImGui::EndGroup();
    }
} // namespace ImGida
