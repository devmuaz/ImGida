#include <ImGida/ImGida.hpp>

static_assert(ImGida::Version == EXPECTED_VERSION);
static_assert(ImGida::VersionMajor == EXPECTED_MAJOR);
static_assert(ImGida::VersionMinor == EXPECTED_MINOR);
static_assert(ImGida::VersionPatch == EXPECTED_PATCH);

int main() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    auto& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.DisplaySize = {640, 480};
    io.Fonts->AddFontDefaultVector();
    io.Fonts->Build();

    ImGui::NewFrame();
    ImGui::SetNextWindowSize(io.DisplaySize);
    ImGui::Begin("Consumer");
    (void)ImGida::Button("save", "Save");
    const bool visible = ImGui::IsItemVisible();
    ImGui::End();
    ImGui::Render();
    ImGui::DestroyContext();
    return visible ? 0 : 1;
}
