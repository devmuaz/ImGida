#include <ImGida/Alert.hpp>
#include <ImGida/Icon.hpp>
#include <Lucide/ImGui/CircleCheck.hpp>

void AlertBasic() {
    using namespace ImGida;
    Alert(
        "account", "Account updated successfully",
        "Your profile information has been saved. Changes will be reflected immediately.",
        AlertVariant::Default, {}, [] { DrawIcon(Lucide::ImGui::CircleCheck); }
    );
}
