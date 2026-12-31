#include <ImGida/Alert.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Primitives.hpp"
#include <cmath>

namespace ImGida {
    void Alert(
        std::string_view id,
        std::string_view title,
        std::string_view description,
        AlertVariant variant,
        const Content& action,
        const Content& icon
    ) {
        ComponentScope componentScope(Component::Alert);
        const auto [t, s] = Detail::ThemeSelection::Current();
        const bool error = variant == AlertVariant::Destructive;
        const ImVec4 ink = error ? t.destructive : t.text;
        Detail::Panel(id, t.surface, true, {11, 9}, [&] {
            Detail::Skin layout("message");
            layout.Var(ImGuiStyleVar_ItemSpacing, {8 * s, 2 * s});
            const auto origin = ImGui::GetCursorScreenPos();
            const float width = ImGui::GetContentRegionAvail().x;
            if (icon) {
                auto palette = t;
                palette.text = ink;
                ThemeScope tint(palette, s);
                ImGui::PushStyleColor(ImGuiCol_Text, ink);
                Detail::CenterSlot("icon", icon, std::round(ImGui::GetFontSize() * 20 / 14));
                ImGui::PopStyleColor();
                ImGui::SetCursorScreenPos({origin.x + 24 * s, origin.y});
            }

            // Measure the action once per frame without invoking an interactive callback twice.
            const auto key = ImGui::GetID("action-width");
            auto* storage = ImGui::GetStateStorage();
            const float actionWidth = action ? storage->GetFloat(key, 78) * s : 0;
            const bool beside = action && ImGui::GetContentRegionAvail().x >= actionWidth + 160 * s;
            const float inset = beside ? actionWidth + 8 * s : 0;
            ImGui::BeginGroup();
            Detail::Text(title, ink, {.medium = true, .rightInset = inset});
            Detail::Text(description, error ? t.destructive : t.mutedText, {.rightInset = inset});
            ImGui::EndGroup();
            if (action) {
                if (beside)
                    ImGui::SetCursorScreenPos({origin.x + width - actionWidth, origin.y});
                else
                    ImGui::SetCursorScreenPos({origin.x, ImGui::GetItemRectMax().y + 8 * s});
                ImGui::BeginGroup();
                action();
                ImGui::EndGroup();
                storage->SetFloat(key, ImGui::GetItemRectSize().x / s);
            }
        });
    }
} // namespace ImGida
