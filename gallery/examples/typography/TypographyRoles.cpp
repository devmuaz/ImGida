#include <ImGida/Layout.hpp>
#include <ImGida/Typography.hpp>

void TypographyRoles() {
    using namespace ImGida;
    Stack({.gap = 4}, [] {
        Caption("Field notes");
        Heading("On the banks of the Tigris");
        Paragraph("A walk through Baghdad begins at the river. Follow the eastern bank to the book market.");
        Text("Al-Mutanabbi Street");
    });
}
