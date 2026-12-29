#include "ExamplePage.hpp"
#include "GalleryStyle.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/Select.hpp>
#include <ImGida/Tabs.hpp>
#include <ImGida/Tooltip.hpp>
#include <Lucide/ImGui/BookOpen.hpp>
#include <Lucide/ImGui/Check.hpp>
#include <Lucide/ImGui/ChevronLeft.hpp>
#include <Lucide/ImGui/ChevronRight.hpp>
#include <Lucide/ImGui/CodeXml.hpp>
#include <Lucide/ImGui/Copy.hpp>
#include <Lucide/ImGui/Command.hpp>
#include <Lucide/ImGui/Delete.hpp>
#include <Lucide/ImGui/Layers.hpp>
#include <Lucide/ImGui/PanelBottomClose.hpp>
#include <Lucide/ImGui/PanelBottomOpen.hpp>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <iterator>
#include <string_view>

namespace Gallery {
    namespace {
        using namespace ImGida;

        void Heading(const Theme& theme, float size, std::string_view text) {
            ImGui::PushFont(theme.mediumFont, size);
            ImGui::TextUnformatted(text.data(), text.data() + text.size());
            ImGui::PopFont();
        }

        void WrappedText(ImU32 color, std::string_view text) {
            ImGui::PushStyleColor(ImGuiCol_Text, color);
            ImGui::PushTextWrapPos(0);
            ImGui::TextUnformatted(text.data(), text.data() + text.size());
            ImGui::PopTextWrapPos();
            ImGui::PopStyleColor();
        }

        // The code font lacks the menu symbols. Keep each in one measured code cell so
        // the scroll width, syntax highlighting and copied source stay in sync.
        void CodeLiteral(ImVec2 pos, ImU32 color, std::string_view text) {
            auto& draw = *ImGui::GetWindowDrawList();
            const float size = ImGui::GetFontSize();
            const float cell = ImGui::GetFontBaked()->GetCharAdvance(' ');
            while (!text.empty()) {
                const auto i = std::min({text.find("⌘"), text.find("⇧"), text.find("…"), text.find("⌫")});
                const auto run = text.substr(0, i);
                draw.AddText(pos, color, run.data(), run.data() + run.size());
                if (i == text.npos)
                    break;
                pos.x += ImGui::CalcTextSize(run.data(), run.data() + run.size()).x;
                const auto symbol = text.substr(i, std::string_view("⌘").size());
                if (symbol == "⌘" || symbol == "⌫") {
                    const auto icon = symbol == "⌘" ? Lucide::ImGui::Command : Lucide::ImGui::Delete;
                    icon(draw, {pos.x + cell / 2, pos.y + size / 2}, cell * 1.25f, color);
                } else {
                    auto* font = ImGui::GetIO().FontDefault;
                    const float width =
                        font->CalcTextSizeA(size, cell * 4, 0, symbol.data(), symbol.data() + symbol.size())
                            .x;
                    draw.AddText(
                        font, size, {pos.x + (cell - width) / 2, pos.y}, color, symbol.data(),
                        symbol.data() + symbol.size()
                    );
                }
                pos.x += cell;
                text.remove_prefix(i + symbol.size());
            }
        }

        // Include the namespace in a type's color, but leave scoped values such as ::Outline separate.
        std::string_view CodeWord(std::string_view line) {
            constexpr std::string_view chars =
                "#abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";
            const auto word = line.substr(0, line.find_first_not_of(chars));
            if ((word == "std" || word == "fs" || word == "ImGida") &&
                line.substr(word.size()).starts_with("::"))
                return line.substr(0, line.find_first_not_of(chars, word.size() + 2));
            return word;
        }

        bool CodeKeyword(std::string_view word) {
            static constexpr std::string_view keywords[] = {
                "#include", "auto",      "bool",   "char", "char8_t",   "char16_t", "char32_t", "class",
                "const",    "constexpr", "double", "else", "enum",      "false",    "float",    "for",
                "if",       "inline",    "int",    "long", "namespace", "nullptr",  "return",   "short",
                "signed",   "static",    "struct", "true", "unsigned",  "using",    "void",     "wchar_t",
            };
            return std::ranges::find(keywords, word) != std::end(keywords);
        }

        bool CodeType(std::string_view word, std::string_view before, std::string_view after) {
            if (before.ends_with("::") || before.ends_with('.') || before.ends_with("->"))
                return false;

            // The examples use both types and free functions from these namespaces.
            if (word.starts_with("std::") || word.starts_with("fs::")) {
                static constexpr std::string_view types[] = {
                    "std::array",       "std::error_code", "std::function", "std::initializer_list",
                    "std::optional",    "std::size_t",     "std::span",     "std::string",
                    "std::string_view", "std::uint8_t",    "std::vector",   "fs::directory_iterator",
                    "fs::path",
                };
                return std::ranges::find(types, word) != std::end(types);
            }

            // Gallery types and functions both use PascalCase. Look for declaration
            // syntax to distinguish types from calls, icon callbacks and ImGui flags.
            if (!std::isupper(static_cast<unsigned char>(word.front())) || word.find('_') != word.npos ||
                word == "ImGui" || word == "Lucide" || word == "ImGida" || word == "OTPPattern")
                return false;
            if (after.starts_with('('))
                return false;
            const bool declaration = after.size() > 1 && after.front() == ' ' &&
                                     std::isalpha(static_cast<unsigned char>(after[1]));
            const bool definition = before.ends_with("struct ") || before.find("using ") != before.npos;
            return declaration || definition || after.starts_with("::") || after.starts_with('&') ||
                   after.starts_with('*') || after.starts_with('{') || after.starts_with('>') ||
                   before.ends_with('<') || before.ends_with("](");
        }

        // Color tokens in place so highlighting never changes the text copied from the pane.
        void CodeLine(std::string_view line, const Theme& theme) {
            const auto source = line;
            const bool include = line.starts_with("#include");
            const bool dark = theme.canvas.x < 0.5f;
            const ImU32 keyword = dark ? IM_COL32(198, 170, 255, 255) : IM_COL32(110, 60, 167, 255);
            const ImU32 literal = dark ? IM_COL32(130, 209, 179, 255) : IM_COL32(10, 112, 83, 255);
            const ImU32 type = dark ? IM_COL32(128, 202, 255, 255) : IM_COL32(9, 95, 164, 255);
            auto pos = ImGui::GetCursorScreenPos();
            const auto advance = ImGui::GetFontBaked()->GetCharAdvance(' ');

            while (!line.empty()) {
                ImU32 color = ImGui::GetColorU32(theme.text);
                std::size_t length = 1;
                if (line.starts_with("//")) {
                    color = ImGui::GetColorU32(theme.mutedText);
                    length = line.size();
                } else if (line.front() == '"' || (include && line.front() == '<')) {
                    auto end = line.find(line.front() == '"' ? '"' : '>', 1);
                    length = end == line.npos ? line.size() : end + 1;
                    color = literal;
                } else {
                    const auto word = CodeWord(line);
                    if (!word.empty()) {
                        length = word.size();
                        const auto before = source.substr(0, source.size() - line.size());
                        const auto after = line.substr(length);
                        if (CodeKeyword(word))
                            color = keyword;
                        else if (CodeType(word, before, after))
                            color = type;
                        if ((color == type || color == keyword) &&
                            (after.starts_with('&') || after.starts_with('*')))
                            ++length;
                    }
                }
                const char* start = line.data();
                if (color == literal)
                    CodeLiteral(pos, color, line.substr(0, length));
                else
                    ImGui::GetWindowDrawList()->AddText(pos, color, start, start + length);
                // Currency symbols in string literals occupy one glyph but multiple UTF-8 bytes.
                pos.x += color == literal ? ImGui::CalcTextSize(start, start + length).x
                                          : advance * static_cast<float>(length);
                line.remove_prefix(length);
            }
        }

        // The pane scrolls independently of the preview. Signatures use their natural height
        // inside the API reference and only need horizontal scrolling.
        void CodeBlock(const char* source, const Theme& theme, ImFont* font, float s, bool signature) {
            const auto colors = Colors(theme.canvas.x < .5f);
            const bool compact = ImGui::GetContentRegionAvail().x < 520 * s;
            ImGui::PushFont(font, compact ? 14 : 16);
            const float padding = (compact ? 12 : 16) * s;
            const float pitch = std::round((compact ? 19 : 22) * s);
            const auto size = ImGui::CalcTextSize(source);
            const float lines = std::round(size.y / ImGui::GetFontSize());
            const float digits = lines < 100 ? 2 : 3;
            const float gutter =
                signature ? 0 : ImGui::GetFontBaked()->GetCharAdvance(' ') * digits + padding;
            const float contentWidth = gutter + size.x;
            const float contentHeight = lines * pitch;
            const float bar = contentWidth + 2 * padding > ImGui::GetContentRegionAvail().x
                                  ? ImGui::GetStyle().ScrollbarSize
                                  : 0;
            ImGui::SetNextWindowContentSize({contentWidth, contentHeight});
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {padding, padding});
            ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, signature ? 8 * s : 0);
            ImGui::PushStyleColor(ImGuiCol_ChildBg, colors.editor);
            const float height = signature ? contentHeight + 2 * padding + bar : 0;
            if (ImGui::BeginChild(
                    "code", {0, height}, ImGuiChildFlags_AlwaysUseWindowPadding,
                    ImGuiWindowFlags_HorizontalScrollbar
                )) {
                auto& draw = *ImGui::GetWindowDrawList();
                std::string_view remaining(source);
                const auto start = ImGui::GetCursorScreenPos();
                int line = 0;
                while (!remaining.empty()) {
                    const auto n = remaining.find('\n');
                    const float y = start.y + line++ * pitch;
                    if (y >= draw.GetClipRectMax().y)
                        break;
                    if (y + pitch > draw.GetClipRectMin().y) {
                        if (!signature) {
                            char number[16];
                            std::snprintf(number, sizeof(number), "%d", line);
                            const float x = start.x + gutter - padding - ImGui::CalcTextSize(number).x;
                            draw.AddText({x, y}, colors.muted, number);
                        }
                        ImGui::SetCursorScreenPos({start.x + gutter, y});
                        CodeLine(remaining.substr(0, n), theme);
                    }
                    if (n == remaining.npos)
                        break;
                    remaining.remove_prefix(n + 1);
                }
                ImGui::Dummy({});
            }
            ImGui::EndChild();
            ImGui::PopStyleColor();
            ImGui::PopStyleVar(2);
            ImGui::PopFont();
        }

        bool ToolButton(const char* id, Icon icon, const char* hint) {
            const bool clicked =
                Button(id, "", {.size = Size::Compact, .variant = ButtonVariant::Ghost, .icon = icon});
            Tooltip(hint);
            return clicked;
        }

        int PageHeader(const ExamplePage& page, const Theme& theme, float s) {
            auto* storage = ImGui::GetStateStorage();
            const auto key = ImGui::GetID("example");
            int index = storage->GetInt(key);
            const auto origin = ImGui::GetCursorScreenPos();
            const float width = ImGui::GetContentRegionAvail().x;
            const bool compact = width < 560 * s;
            const float inset = (compact ? 16 : 24) * s;
            const float top = origin.y + (compact ? 12 : 20) * s;
            const float titleSize = compact ? 20 : 24;
            ImGui::SetCursorScreenPos({origin.x + inset, top + (32 - titleSize) * s / 2});
            Heading(theme, titleSize, page.title);
            const float titleEnd = ImGui::GetItemRectMax().x;
            const int count = static_cast<int>(page.examples.size());
            if (count > 1) {
                const float right = origin.x + width - inset;
                const float picker = std::min(212 * s, right - titleEnd - 80 * s);
                ImGui::SetCursorScreenPos({right - 64 * s - picker, top});
                (void)Select(
                    "example-picker", page.links, index, "Example", picker / s,
                    {.alignSelected = false, .popupWidth = std::max(212.f, picker / s)}
                );
                ImGui::SetCursorScreenPos({right - 56 * s, top + 2 * s});
                if (ToolButton("previous", Lucide::ImGui::ChevronLeft, "Previous example"))
                    index = (index + count - 1) % count;
                ImGui::SetCursorScreenPos({right - 28 * s, top + 2 * s});
                if (ToolButton("next", Lucide::ImGui::ChevronRight, "Next example"))
                    index = (index + 1) % count;
                storage->SetInt(key, index);
            }
            ImGui::SetCursorScreenPos({origin.x + inset, top + 38 * s});
            ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + width - 2 * inset);
            ImGui::TextColored(theme.mutedText, "%s", page.description);
            ImGui::PopTextWrapPos();
            const float bottom = ImGui::GetItemRectMax().y + (compact ? 12 : 18) * s;
            Rule({origin.x, bottom}, width, Colors(theme.canvas.x < .5f).rule, s);
            ImGui::SetCursorScreenPos({origin.x, bottom + s});
            return index;
        }

        void ExampleCaption(const Example& example, int index, int count, const Palette& colors, float s) {
            const auto origin = ImGui::GetCursorScreenPos();
            const float width = ImGui::GetContentRegionAvail().x;
            const float inset = (width < 560 * s ? 16 : 24) * s;
            const float x = origin.x + inset;
            const float y = origin.y + 14 * s;
            auto& draw = *ImGui::GetWindowDrawList();
            Lucide::ImGui::Layers(draw, {x + 7 * s, y + 7 * s}, 14 * s, colors.accent);
            ImGui::PushFont(nullptr, 13);
            ImGui::SetCursorScreenPos({x + 21 * s, y});
            ImGui::PushStyleColor(ImGuiCol_Text, colors.accent);
            if (count > 1)
                ImGui::Text("Example %d of %d", index + 1, count);
            else
                ImGui::TextUnformatted(example.title);
            ImGui::PopStyleColor();
            const auto labelEnd = ImGui::GetItemRectMax();
            if (*example.description || example.section) {
                draw.AddRectFilled({labelEnd.x + 12 * s, y}, {labelEnd.x + 13 * s, y + 14 * s}, colors.rule);
                ImGui::SetCursorScreenPos({labelEnd.x + 25 * s, y});
                ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x - inset);
                ImGui::PushStyleColor(ImGuiCol_Text, colors.muted);
                if (example.section)
                    ImGui::Text(
                        "%s. %s %s", example.section->title, example.section->description, example.description
                    );
                else
                    ImGui::TextUnformatted(example.description);
                ImGui::PopStyleColor();
                ImGui::PopTextWrapPos();
            }
            const float bottom = ImGui::GetItemRectMax().y;
            ImGui::PopFont();
            ImGui::SetCursorScreenPos({origin.x, bottom + 10 * s});
        }

        // The parent draws behind the preview. Leave the sample clear, even for transparent tables.
        void DotGrid(ImDrawList& draw, ImVec2 pos, ImVec2 size, ImU32 color, float s) {
            const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
            const float step = std::round(20 * s);
            const float left = pos.x + (step + std::fmod(size.x, step)) / 2;
            const float top = pos.y + (step + std::fmod(size.y, step)) / 2;
            for (float y = top; y <= pos.y + size.y - step / 2; y += step)
                for (float x = left; x <= pos.x + size.x - step / 2; x += step) {
                    if (x >= a.x - 8 * s && x <= b.x + 8 * s && y >= a.y - 8 * s && y <= b.y + 8 * s)
                        continue;
                    draw.AddCircleFilled({x, y}, s, color, 6);
                }
        }

        void Preview(
            const Example& example,
            const Theme& theme,
            float s,
            float height,
            FontWeights weights,
            ImFont* codeFont,
            const GalleryImages& images,
            bool shaded
        ) {
            const float width = ImGui::GetContentRegionAvail().x;
            const auto colors = Colors(theme.canvas.x < .5f);
            const auto pos = ImGui::GetCursorScreenPos();
            auto& draw = *ImGui::GetWindowDrawList();
            if (shaded)
                draw.AddRectFilled(pos, {pos.x + width, pos.y + height}, ImGui::GetColorU32(theme.canvas));

            const float pad = 16 * s;
            const bool column = example.contentWidth > 0;
            const float inset =
                column ? std::max(pad, std::floor((width - example.contentWidth * s) / 2)) : pad;
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {inset, 10 * s});
            ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 0);
            const bool visible = ImGui::BeginChild(
                "preview", {0, height}, ImGuiChildFlags_NavFlattened | ImGuiChildFlags_AlwaysUseWindowPadding,
                ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_HorizontalScrollbar
            );
            ImGui::PopStyleVar(2);
            if (visible) {
                // Measure once per frame. Replaying a sample to find its size could dispatch an action twice.
                auto* store = ImGui::GetStateStorage();
                const auto w = ImGui::GetID("width"), h = ImGui::GetID("height"),
                           count = ImGui::GetID("clicks");
                const auto space = ImGui::GetContentRegionAvail();
                const float measured = std::max(example.minContentHeight * s, store->GetFloat(h, 32 * s));
                const float x =
                    column ? 0 : std::max(0.f, std::floor((space.x - store->GetFloat(w, space.x)) / 2));
                const float y = std::max(0.f, std::floor((space.y - measured) / 2));
                ImGui::SetCursorPos({ImGui::GetCursorPosX() + x, ImGui::GetCursorPosY() + y});
                ImGui::BeginGroup();
                const bool activated = example.sample.draw(theme, s, weights, codeFont, images);
                ImGui::EndGroup();
                const auto size = ImGui::GetItemRectSize();
                if (!shaded)
                    DotGrid(draw, pos, {width, height}, colors.dots, s);
                store->SetFloat(w, size.x);
                store->SetFloat(h, size.y);
                if (activated)
                    store->SetInt(count, store->GetInt(count) + 1);
                if (const int total = store->GetInt(count)) {
                    ImGui::PushFont(nullptr, 12);
                    char label[48];
                    std::snprintf(label, sizeof(label), "Activations: %d", total);
                    ImGui::GetWindowDrawList()->AddText(
                        {pos.x + 12 * s, pos.y + height - 22 * s}, colors.muted, label
                    );
                    ImGui::PopFont();
                }
            }
            ImGui::EndChild();
        }

        void Reference(
            const ExamplePage& page,
            const Theme& theme,
            const Palette& colors,
            ImFont* codeFont,
            float scale
        ) {
            Heading(theme, 17, "Signature");
            WrappedText(colors.muted, page.result);
            CodeBlock(page.signature, theme, codeFont, scale, true);
            ImGui::Dummy({0, 4 * scale});
            Heading(theme, 17, "Parameters");

            const bool narrow = ImGui::GetContentRegionAvail().x < 620 * scale;
            if (narrow) {
                ImGui::PushStyleColor(ImGuiCol_Separator, colors.rule);
                for (const auto& [name, type, value, description] : page.parameters) {
                    ImGui::Separator();
                    Heading(theme, 15, name);
                    WrappedText(colors.accent, type);
                    ImGui::SameLine();
                    WrappedText(colors.muted, "/");
                    ImGui::SameLine();
                    WrappedText(colors.muted, value);
                    WrappedText(colors.muted, description);
                }
                ImGui::PopStyleColor();
                return;
            }

            auto tableTheme = theme;
            tableTheme.text = ImGui::ColorConvertU32ToFloat4(colors.text);
            tableTheme.border = ImGui::ColorConvertU32ToFloat4(colors.rule);
            tableTheme.neutral.resting.background = ImGui::ColorConvertU32ToFloat4(colors.sidebar);
            ThemeScope scope(tableTheme, scale);
            const TableColumn columns[] = {
                {.label = "Parameter", .minWidth = 140, .medium = true, .wrap = true},
                {.label = "Type",
                 .minWidth = 152,
                 .weight = 2,
                 .textColor = ImGui::ColorConvertU32ToFloat4(colors.accent),
                 .wrap = true},
                {.label = "Default",
                 .minWidth = 94,
                 .textColor = ImGui::ColorConvertU32ToFloat4(colors.muted),
                 .wrap = true},
                {.label = "Details", .minWidth = 220, .weight = 24, .wrap = true},
            };
            Table("parameters", columns, page.parameterRows);
        }

        void CopyButton(const char* source, bool api) {
            auto* store = ImGui::GetStateStorage();
            const auto key = ImGui::GetID(api ? "signature-copied" : "source-copied");
            const bool copied = store->GetFloat(key) > ImGui::GetTime();
            const char* text = api ? "Copy signature" : "Copy code";
            if (Button(
                    "copy", copied ? "Copied" : text,
                    {.size = Size::Compact,
                     .variant = ButtonVariant::Ghost,
                     .width = api ? 144.f : 112.f,
                     .icon = copied ? Lucide::ImGui::Check : Lucide::ImGui::Copy}
                )) {
                ImGui::SetClipboardText(source);
                store->SetFloat(key, static_cast<float>(ImGui::GetTime() + 1.5));
            }
        }

        void ResizeHandle(const Palette& colors, float height, float available, float s, ImGuiID key) {
            const auto p = ImGui::GetCursorScreenPos();
            const float width = ImGui::GetContentRegionAvail().x;
            const float center = p.x + width / 2;
            ImGui::InvisibleButton("resize", {width, 8 * s});
            const bool active = ImGui::IsItemActive();
            const bool hot = active || ImGui::IsItemHovered();
            if (hot)
                ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeNS);
            auto* store = ImGui::GetStateStorage();
            if (active && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
                store->SetFloat(key, 0);
            else if (active && ImGui::IsMouseDragging(ImGuiMouseButton_Left, 0))
                store->SetFloat(
                    key, std::clamp((height + ImGui::GetIO().MouseDelta.y) / available, .1f, .9f)
                );
            Rule({p.x, p.y + 4 * s}, width, hot ? colors.accent : colors.rule, s);
            ImGui::GetWindowDrawList()->AddRectFilled(
                {center - 15 * s, p.y + 3 * s}, {center + 15 * s, p.y + 6 * s},
                hot ? colors.accent : ImGui::GetColorU32(colors.muted, .6f), 2 * s
            );
        }

        void Inspector(
            const ExamplePage& page,
            const Example& example,
            const Theme& theme,
            ImFont* font,
            float s,
            ImGuiID collapsedKey,
            bool collapsed
        ) {
            const auto colors = Colors(theme.canvas.x < .5f);
            auto* store = ImGui::GetStateStorage();
            const auto tabKey = ImGui::GetID("tab");
            int tab = collapsed ? -1 : store->GetInt(tabKey);
            const auto pos = ImGui::GetCursorScreenPos();
            const float width = ImGui::GetContentRegionAvail().x;
            const float inset = (width < 560 * s ? 16 : 24) * s;
            constexpr Option tabs[] = {
                {.id = "source", .label = "Code", .icon = Lucide::ImGui::CodeXml},
                {.id = "api", .label = "API reference", .icon = Lucide::ImGui::BookOpen}};
            Rule({pos.x, pos.y + 40 * s}, width, colors.rule, s);
            ImGui::SetCursorScreenPos({pos.x + inset - 5 * s, pos.y});
            {
                auto toolbar = theme;
                toolbar.metrics.standard.height = 40;
                toolbar.text = ImGui::ColorConvertU32ToFloat4(colors.accent);
                toolbar.mutedText = ImGui::ColorConvertU32ToFloat4(colors.muted);
                ThemeScope scope(toolbar, s);
                if (Tabs("inspector", tabs, tab, Orientation::Horizontal, TabVariant::Line)) {
                    store->SetInt(tabKey, tab);
                    store->SetBool(collapsedKey, false);
                }
            }
            const bool api = store->GetInt(tabKey) == 1;
            const float right = pos.x + width - inset;
            ImGui::SetCursorScreenPos({right - (api ? 180 : 148) * s, pos.y + 6 * s});
            ImGui::PushID(example.title);
            CopyButton(api ? page.signature : example.sample.code, api);
            ImGui::PopID();
            ImGui::SetCursorScreenPos({right - 28 * s, pos.y + 6 * s});
            if (ToolButton(
                    "collapse", collapsed ? Lucide::ImGui::PanelBottomOpen : Lucide::ImGui::PanelBottomClose,
                    collapsed ? "Show details" : "Hide details"
                ))
                store->SetBool(collapsedKey, !collapsed);
            if (collapsed)
                return;
            ImGui::SetCursorScreenPos({pos.x, pos.y + 41 * s});
            if (api) {
                ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {inset, 18 * s});
                const bool visible =
                    ImGui::BeginChild("reference", {}, ImGuiChildFlags_AlwaysUseWindowPadding);
                ImGui::PopStyleVar();
                if (visible) {
                    ImGui::PushStyleColor(ImGuiCol_Text, colors.text);
                    Reference(page, theme, colors, font, s);
                    ImGui::PopStyleColor();
                }
                ImGui::EndChild();
            } else {
                ImGui::PushID(example.title);
                CodeBlock(example.sample.code, theme, font, s, false);
                ImGui::PopID();
            }
        }

    } // namespace

    void ExamplePage::Draw(
        const Theme& theme,
        ImFont* codeFont,
        float scale,
        FontWeights weights,
        const GalleryImages& images
    ) const {
        ImGui::PushID(title);
        const auto colors = Colors(theme.canvas.x < .5f);
        const int index = PageHeader(*this, theme, scale);
        const auto& example = examples[index];
        ExampleCaption(example, index, static_cast<int>(examples.size()), colors, scale);

        const auto origin = ImGui::GetCursorScreenPos();
        auto* store = ImGui::GetStateStorage();
        const auto collapsedKey = ImGui::GetID("collapsed"), splitKey = ImGui::GetID("split");
        const float available = std::max(1.f, ImGui::GetContentRegionAvail().y - 49 * scale);
        const bool collapsed = store->GetBool(collapsedKey, available < 290 * scale);
        const float preferred = (example.previewHeight > 0 ? example.previewHeight : previewHeight) * scale;
        const float ratio = store->GetFloat(splitKey);
        const float requested = ratio > 0 ? ratio * available : std::max(available * .50f, preferred);
        const float minimum = std::min(104 * scale, available * .4f);
        const float height =
            collapsed ? available : std::round(std::clamp(requested, minimum, available - minimum));
        ImGui::PushID(example.title);
        Preview(example, theme, scale, height, weights, codeFont, images, shaded);
        ImGui::PopID();
        ImGui::SetCursorScreenPos({origin.x, origin.y + height});
        if (collapsed)
            Rule(
                {origin.x, origin.y + height + 4 * scale}, ImGui::GetContentRegionAvail().x, colors.rule,
                scale
            );
        else
            ResizeHandle(colors, height, available, scale, splitKey);
        ImGui::SetCursorScreenPos({origin.x, origin.y + height + 8 * scale});
        Inspector(*this, example, theme, codeFont, scale, collapsedKey, collapsed);
        ImGui::PopID();
    }
} // namespace Gallery
