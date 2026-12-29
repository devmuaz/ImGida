#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>
#include <ImGida/RadioGroup.hpp>
#include <ImGida/Separator.hpp>

#include <cmath>
#include <string>

namespace ImGida::Tests {
    void FieldInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {460 * scale, 640 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        std::string city, postal;
        ImVec2 first{}, second{}, cards{};
        ImGuiID cityID = 0;
        int selected = 2, changes = 0;
        const Content body = [&] {
            ThemeScope scope(scale == 1.5f ? DarkTheme() : LightTheme(), scale);
            const auto spacing = ImGui::GetStyle().ItemSpacing;
            const auto padding = ImGui::GetStyle().CellPadding;
            const float width = ImGui::GetContentRegionAvail().x;
            FieldSet(
                "address", "Address",
                [&] {
                    FieldRow(
                        "location",
                        {
                            {"city", "City",
                             [&] {
                                 (void)Input("value", city);
                                 first = ImGui::GetItemRectMin();
                                 if (!cityID)
                                     cityID = ImGui::GetItemID();
                                 Check(cityID == ImGui::GetItemID(), "field ID survives a row reflow");
                             }},
                            {"postal", "Postal Code",
                             [&] {
                                 (void)Input("value", postal);
                                 second = ImGui::GetItemRectMin();
                                 Check(
                                     cityID != ImGui::GetItemID(),
                                     "column IDs isolate identically named editors"
                                 );
                             }},
                        }
                    );
                    const auto bottom = ImGui::GetItemRectMax().y;
                    Separator();
                    Check(
                        std::abs(ImGui::GetItemRectMin().y - bottom - 20 * scale) < 1,
                        "FieldSet separates rows and dividers"
                    );
                },
                "Delivery location"
            );
            if (width >= 208 * scale) {
                Check(
                    first.y == second.y && std::abs(second.x - first.x - (width + 16 * scale) / 2) < 1,
                    "FieldRow uses equal widths and a scaled gap"
                );
            } else {
                Check(first.x == second.x && second.y > first.y + 46 * scale, "narrow fields stack");
            }
            constexpr Option choices[] = {
                {.id = "one", .label = "One", .description = "Choose the first environment."},
                {.id = "two", .label = "Two", .disabled = true},
                {.id = "three", .label = "Three"},
            };
            cards = ImGui::GetCursorScreenPos();
            changes += RadioCards("environment", choices, selected);
            Check(ImGui::GetItemRectSize().x == width, "radio cards fill the field width");
            Check(
                ImGui::GetStyle().ItemSpacing.y == spacing.y &&
                    ImGui::GetStyle().CellPadding.x == padding.x &&
                    ImGui::GetStyle().CellPadding.y == padding.y,
                "field layout restores host spacing"
            );
        };
        host.Frame(body);
        host.Frame(body);
        host.Click({first.x + 8 * scale, first.y - 16 * scale}, body);
        host.io.AddInputCharactersUTF8("Paris");
        host.Frame(body);
        Check(city == "Paris" && postal.empty(), "row label focuses the correct column");
        host.io.DisplaySize.x = 200 * scale;
        host.Frame(body);
        host.io.AddInputCharactersUTF8("!");
        host.Frame(body);
        Check(city == "Paris!", "row reflow preserves active editor focus");
        host.io.DisplaySize.x = 460 * scale;
        host.Frame(body);
        host.Frame(body);
        auto card = [&](float y) {
            host.Click({cards.x + 55 * scale, cards.y + y * scale}, body);
        };
        card(44);
        Check(selected == 0 && changes == 1, "clicking a radio card description selects the card");
        card(44);
        Check(selected == 0 && changes == 1, "an active radio card cannot be deselected");
        host.Key(ImGuiKey_DownArrow, body);
        Check(selected == 2 && changes == 2, "radio card navigation skips disabled entries");
        card(91);
        Check(selected == 2 && changes == 2, "disabled radio cards block activation");
    }

    void FieldGroupLayout(float scale) {
        Host host;
        host.Frame([&] {
            ThemeScope scope(DarkTheme(), scale);
            const auto spacing = ImGui::GetStyle().ItemSpacing.y;
            const auto origin = ImGui::GetCursorScreenPos();
            ImGuiID first = 0;
            FieldGroup(
                "account",
                [&] {
                    Field(
                        "name", "Name",
                        [&] {
                            ImGui::Button("Edit");
                            first = ImGui::GetItemID();
                            const auto p = ImGui::GetItemRectMin();
                            Check(
                                p.x > origin.x && p.y == origin.y,
                                "horizontal field places control beside label"
                            );
                        },
                        {.orientation = Orientation::Horizontal}
                    );
                    const float bottom = ImGui::GetItemRectMax().y;
                    Field("email", "Email", [&] {
                        ImGui::Button("Edit");
                        Check(first != ImGui::GetItemID(), "fields isolate repeated control labels");
                    });
                    Check(ImGui::GetItemRectMin().y - bottom == 12 * scale, "group scales its gap once");
                },
                12
            );
            Check(ImGui::GetStyle().ItemSpacing.y == spacing, "field group restores host spacing");
        });
    }
} // namespace ImGida::Tests
