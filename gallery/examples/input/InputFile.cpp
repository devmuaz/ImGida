#include <ImGida/Button.hpp>
#include <ImGida/Dialog.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>
#include <ImGida/Theme.hpp>
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <vector>

static void PicturePicker(bool request, std::string& filename, float scale);

void InputFile(const ImGida::Theme&, float scale) {
    static std::string filename;
    bool choose = false;
    ImGida::Field(
        "picture", "Picture", [&] { choose = ImGida::FileInput("file", filename); },
        {.description = "Select a picture to upload."}
    );
    PicturePicker(choose, filename, scale);
}

// The application can replace this local browser with its platform picker.
static void PicturePicker(bool request, std::string& filename, float scale) {
    using namespace ImGida;
    namespace fs = std::filesystem;

    struct Entry {
        fs::path path;
        std::string name;
        bool folder;
    };

    static std::vector<Entry> entries;
    static fs::path directory;
    static std::string location;
    static bool open = false, failed = false;

    // Refresh only when the user opens the chooser or changes folders.
    auto browse = [](const fs::path& folder) {
        auto utf8 = [](const fs::path& path) {
            const auto bytes = path.u8string();
            return std::string(bytes.begin(), bytes.end());
        };
        std::error_code error;
        entries.clear();
        const auto target = fs::weakly_canonical(folder, error);
        if (error) {
            failed = true;
            return;
        }
        directory = target;
        location = utf8(directory);
        for (fs::directory_iterator it(directory, error), end; !error && it != end; it.increment(error)) {
            const auto& path = it->path();
            const auto name = utf8(path.filename());
            if (name.empty() || name.front() == '.')
                continue;
            std::error_code status;
            const bool dir = it->is_directory(status);
            if (!dir) {
                auto ext = utf8(path.extension());
                std::ranges::transform(ext, ext.begin(), [](unsigned char c) { return std::tolower(c); });
                if (!it->is_regular_file(status) ||
                    (ext != ".png" && ext != ".jpg" && ext != ".jpeg" && ext != ".webp" && ext != ".gif"))
                    continue;
            }
            entries.push_back({path, dir ? name + "/" : name, dir});
        }
        failed = bool(error);
        std::ranges::sort(entries, [](const Entry& a, const Entry& b) {
            return a.folder != b.folder ? a.folder : a.name < b.name;
        });
    };

    if (request) {
        browse(directory.empty() ? fs::path(".") : directory);
        open = true;
    }
    Dialog("picker", "Choose a picture", location, open, [&] {
        if (Button("parent", "Up one folder", {.variant = ButtonVariant::Outline}))
            browse(directory.parent_path());
        fs::path next;
        ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 2 * scale);
        if (ImGui::BeginChild("files", {0, 200 * scale})) {
            if (failed || entries.empty())
                ImGui::TextDisabled(failed ? "Cannot read this folder." : "No pictures here.");
            ImGuiListClipper rows;
            rows.Begin(static_cast<int>(entries.size()));
            while (rows.Step()) {
                for (int i = rows.DisplayStart; i < rows.DisplayEnd; ++i) {
                    const auto& entry = entries[i];
                    ImGui::PushID(i);
                    if (ImGui::Selectable(
                            "##entry", false, ImGuiSelectableFlags_NoAutoClosePopups, {0, 26 * scale}
                        )) {
                        if (entry.folder)
                            next = entry.path;
                        else {
                            filename = entry.name;
                            open = false;
                        }
                    }
                    const auto a = ImGui::GetItemRectMin();
                    ImGui::GetWindowDrawList()->AddText(
                        {a.x + 8 * scale, a.y + 6 * scale}, ImGui::GetColorU32(ImGuiCol_Text),
                        entry.name.c_str()
                    );
                    ImGui::PopID();
                }
            }
        }
        ImGui::EndChild();
        ImGui::PopStyleVar();
        if (!next.empty())
            browse(next);
        DialogFooter([] {
            if (Button("cancel", "Cancel", {.variant = ButtonVariant::Outline}))
                open = false;
        });
    });
    if (!open)
        entries.clear();
}
