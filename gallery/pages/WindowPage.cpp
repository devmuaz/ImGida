#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Child Window", "Scroll a clipped document inside the current window.", Samples::WindowChild,
             330, 236},
            {"Window",
             "Open the inspector. Use the chevron to collapse it, drag the title bar or resize a corner.",
             Samples::WindowBasics},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Keep the ID stable as the title changes."},
            {"content", "Content", "Required", "Runs when the window can submit contents."},
            {"title", "std::string_view", "id", "Visible title for a top-level window."},
            {"size", "Vec2", "{}", "Requested first-use size. A zero child axis fills the available space."},
            {"position", "optional<Vec2>", "{}", "Initial offset from the main work area."},
            {"open", "bool*", "nullptr", "Pass a visibility flag to add a close button."},
            {"titleBar", "bool", "true", "Show the title bar."},
            {"resizable", "bool", "true", "Allow resizing after the first frame."},
            {"movable", "bool", "true", "Allow dragging the window."},
            {"collapsible", "bool", "true", "Allow collapsing the window into its title bar."},
            {"saveState", "bool", "true", "Let the host persist window geometry."},
            {"border", "bool", "false", "Outline the child region."},
            {"horizontalScroll", "bool", "false", "Allow a horizontal child scrollbar."},
            {"style", "Style", "{}", "Override surface, padding, gaps, corners and borders."},
            {"nativeTitleBar", "bool", "false",
             "Use the host caption when dock tabs already display the title."},
        };
    } // namespace

    void DrawWindowPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Window",
            "Display a floating window or a bounded region inside an existing window.",
            examples,
            "namespace ImGida {\n"
            "    void Window(std::string_view id, const Content& content, const WindowOptions& options = "
            "{});\n"
            "    void ChildWindow(std::string_view id, const Content& content, const ChildWindowOptions& "
            "options = {});\n"
            "}",
            "The host owns the open flag. Closing the window clears it. Both functions restore the previous "
            "window.",
            parameters,
            160};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
