#include <ImGida/Field.hpp>
#include <ImGida/Select.hpp>

void FieldSelect() {
    using namespace ImGida;
    static int department = -1;
    Field(
        "department", "Department",
        [] {
            constexpr Option departments[] = {
                {"eng", "Engineering"},          {"design", "Design"},
                {"marketing", "Marketing"},      {"sales", "Sales"},
                {"support", "Customer Support"}, {"hr", "Human Resources"},
                {"finance", "Finance"},          {"ops", "Operations"},
            };
            (void)Select("value", departments, department, "Choose department", 0, {.clearable = true});
        },
        {.description = "Select your department or area of work."}
    );
}
