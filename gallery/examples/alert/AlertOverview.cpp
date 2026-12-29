#include <ImGida/Alert.hpp>
#include <ImGida/Icon.hpp>
#include <Lucide/ImGui/CircleCheck.hpp>
#include <Lucide/ImGui/Info.hpp>
#include <ImGida/Theme.hpp>

void AlertOverview(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 16 * scale);
    Alert(
        "paid", "Payment successful",
        "Your payment of $29.99 has been processed. A receipt has been sent to your email address.",
        AlertVariant::Default, {}, [] { DrawIcon(Lucide::ImGui::CircleCheck); }
    );
    Alert(
        "feature", "New feature available",
        "We've added dark mode support. You can enable it in your account settings.", AlertVariant::Default,
        {}, [] { DrawIcon(Lucide::ImGui::Info); }
    );
    ImGui::PopStyleVar();
}
