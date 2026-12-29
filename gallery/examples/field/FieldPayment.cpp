#include <ImGida/Button.hpp>
#include <ImGida/Checkbox.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>
#include <ImGida/Select.hpp>
#include <ImGida/Separator.hpp>
#include <ImGida/Textarea.hpp>

bool FieldPayment() {
    using namespace ImGida;

    struct Payment {
        std::string name, number, cvv, comments;
        int month = -1, year = -1;
        bool sameAddress = true;
    };

    static Payment draft;
    bool submitted = false;
    FieldGroup("checkout", [&] {
        FieldSet(
            "payment", "Payment Method",
            [] {
                Field("name", "Name on Card", [] {
                    (void)Input("value", draft.name, {.placeholder = "Eli Rivera"});
                });
                Field(
                    "number", "Card Number",
                    [] { (void)Input("value", draft.number, {.placeholder = "1234 5678 9012 3456"}); },
                    {.description = "Enter your 16-digit card number."}
                );

                FieldRow(
                    "expiry",
                    {
                        {"month", "Month",
                         [] {
                             constexpr Option months[] = {
                                 {"01", "01"}, {"02", "02"}, {"03", "03"}, {"04", "04"},
                                 {"05", "05"}, {"06", "06"}, {"07", "07"}, {"08", "08"},
                                 {"09", "09"}, {"10", "10"}, {"11", "11"}, {"12", "12"},
                             };
                             (void)Select("value", months, draft.month, "MM");
                         }},
                        {"year", "Year",
                         [] {
                             constexpr Option years[] = {
                                 {"26", "2026"}, {"27", "2027"}, {"28", "2028"},
                                 {"29", "2029"}, {"30", "2030"}, {"31", "2031"},
                             };
                             (void)Select("value", years, draft.year, "YYYY");
                         }},
                        {"cvv", "CVV",
                         [] { (void)Input("value", draft.cvv, {.placeholder = "123", .password = true}); }},
                    }
                );
            },
            "Demo only. Use fictional card details."
        );

        Separator();
        FieldSet(
            "billing", "Billing Address",
            [] { (void)Checkbox("same", "Same as shipping address", draft.sameAddress); },
            "The billing address associated with your payment method"
        );

        Field("comments", "Comments", [] {
            (void)Textarea("value", draft.comments, {.placeholder = "Add any additional comments"});
        });
        submitted = Button("submit", "Submit");
        ImGui::SameLine();
        if (Button("cancel", "Cancel", {.variant = ButtonVariant::Outline}) || submitted)
            draft = {};
    });
    return submitted;
}
