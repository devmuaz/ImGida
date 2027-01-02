#include <ImGida/Field.hpp>
#include <ImGida/Forms.hpp>
#include <Lucide/ImGui/Eye.hpp>
#include <Lucide/ImGui/EyeOff.hpp>

void FormsPasswordField() {
    using namespace ImGida;
    static char password[64] = "example";
    static bool revealed = false;
    Field("account", "Password", [] {
        (void)PasswordField(
            "value", password, revealed,
            {.placeholder = "Enter a password",
             .showIcon = Lucide::ImGui::Eye,
             .hideIcon = Lucide::ImGui::EyeOff,
             .showLabel = "Show password",
             .hideLabel = "Hide password"}
        );
    });
}
