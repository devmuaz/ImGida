#include <ImGida/Item.hpp>
#include <ImGida/Spinner.hpp>

void SpinnerBasic() {
    using namespace ImGida;
    Item(
        "payment", "Processing payment...", {}, ItemVariant::Muted, [] { Spinner(); },
        [] { ImGui::TextUnformatted("$100.00"); }
    );
}
