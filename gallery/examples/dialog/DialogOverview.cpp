#include <ImGida/Button.hpp>
#include <ImGida/Dialog.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>

void DialogOverview() {
    using namespace ImGida;
    static bool open = false;
    static std::string name = "Casey Nguyen", username = "@casey";
    static std::string draftName, draftUsername;
    if (Button("open", "Open Dialog", {.variant = ButtonVariant::Outline})) {
        draftName = name;
        draftUsername = username;
        open = true;
    }
    Dialog(
        "profile", "Edit profile", "Make changes to your profile here. Click save when you're done.", open,
        [&] {
            FieldSet("fields", "", [&] {
                Field("name", "Name", [&] { (void)Input("value", draftName); });
                Field("username", "Username", [&] { (void)Input("value", draftUsername); });
            });
            DialogFooter([&] {
                if (Button("cancel", "Cancel", {.variant = ButtonVariant::Outline}))
                    open = false;
                ImGui::SameLine();
                if (Button("save", "Save changes")) {
                    name = draftName;
                    username = draftUsername;
                    open = false;
                }
            });
        }
    );
}
