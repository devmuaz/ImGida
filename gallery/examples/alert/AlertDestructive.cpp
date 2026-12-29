#include <ImGida/Alert.hpp>
#include <ImGida/Icon.hpp>
#include <Lucide/ImGui/CircleAlert.hpp>

void AlertDestructive() {
    using namespace ImGida;
    Alert(
        "payment", "Payment failed",
        "Your payment could not be processed. Please check your payment method and try again.",
        AlertVariant::Destructive, {}, [] { DrawIcon(Lucide::ImGui::CircleAlert); }
    );
}
