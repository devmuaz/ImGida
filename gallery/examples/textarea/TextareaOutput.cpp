#include <ImGida/Forms.hpp>
#include <ImGida/Layout.hpp>
#include <ImGida/Textarea.hpp>

void TextareaOutput(const ImGida::Theme&, float) {
    static std::string output =
        "Loading project\nBuilding assets\nRunning tests\nAll tests passed\nBuild complete";
    static std::string query;
    ImGida::Stack({.gap = 8}, [&] {
        ImGida::TextOutputOptions options{.height = 88};
        (void)ImGida::SearchField(
            "find", query, {.placeholder = "Find in output and press Enter", .onSubmit = [&] {
                                const auto start = output.find(query);
                                if (!query.empty() && start != std::string::npos) {
                                    options.reveal = ImGida::TextRange{start, start + query.size()};
                                    options.select = true;
                                }
                            }}
        );
        ImGida::TextOutput("output", output, options);
    });
}
