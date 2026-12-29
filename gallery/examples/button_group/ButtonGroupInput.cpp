#include <ImGida/ButtonGroup.hpp>
#include <ImGida/Input.hpp>
#include <Lucide/ImGui/Search.hpp>

bool ButtonGroupInput() {
    using namespace ImGida;
    static std::string query;
    bool search = false;
    ButtonGroup(
        "search", {
                      [&] { (void)Input("query", query, {.placeholder = "Search...", .width = 192}); },
                      [&] {
                          search = Button(
                              "submit", "",
                              {
                                  .variant = ButtonVariant::Outline,
                                  .width = 36,
                                  .icon = Lucide::ImGui::Search,
                              }
                          );
                      },
                  }
    );
    return search;
}
