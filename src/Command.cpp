#include <ImGida/Command.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Icons.hpp"
#include "detail/ChoiceList.hpp"
#include "detail/TextEditor.hpp"
#include "detail/Modal.hpp"
#include <algorithm>

namespace ImGida {
    namespace {
        float ResultsHeight(Options items, std::string_view query, float scale) {
            const float row =
                std::max(CurrentTheme().metrics.commandHeight * scale, ImGui::GetFontSize() + 6 * scale);
            float height = 0;
            std::string_view group;
            for (const auto& item : items) {
                if (!Detail::Match(item, query))
                    continue;
                if (group != item.group) {
                    group = item.group;
                    if (height > 0)
                        height += 9 * scale;
                    if (!group.empty())
                        height += 28 * scale;
                }
                height += row;
            }
            return height > 0 ? height : 64 * scale;
        }

        void GroupHeading(std::string_view text, bool divider, const Detail::ThemeSelection& style) {
            const auto& [t, s] = style;
            const float width = ImGui::GetContentRegionAvail().x;
            auto* draw = ImGui::GetWindowDrawList();
            if (divider) {
                auto a = ImGui::GetCursorScreenPos();
                draw->AddRectFilled(
                    {a.x, a.y + 4 * s}, {a.x + width, a.y + 5 * s}, ImGui::GetColorU32(t.border)
                );
                ImGui::Dummy({0, 9 * s});
            }
            if (text.empty())
                return;
            const auto a = ImGui::GetCursorScreenPos();
            Detail::FontScope small(t.mediumFont, ImGui::GetStyle().FontSizeBase * 12 / 14);
            Detail::Label(text)
                .Fit(std::max(0.f, width - 16 * s))
                .Draw(
                    {a.x + 8 * s, a.y + 14 * s - ImGui::GetFontSize() / 2},
                    {a.x, a.y, a.x + width, a.y + 28 * s}, ImGui::GetColorU32(t.mutedText)
                );
            ImGui::Dummy({0, 28 * s});
        }
    } // namespace

    namespace Detail {
        static int CommandBody(
            Options options,
            std::string& query,
            const char* hint,
            float height,
            bool dialog
        ) {
            Skin skin("commands");
            const auto& [t, s] = skin.style;
            skin.Var(ImGuiStyleVar_ItemSpacing, {0, 0});
            const auto a = ImGui::GetCursorScreenPos();
            const float width = ImGui::GetContentRegionAvail().x;
            const float field = ImGui::GetFrameHeight();
            const ImVec2 b{a.x + width, a.y + field};
            auto& draw = *ImGui::GetWindowDrawList();
            draw.AddRectFilled(a, b, ImGui::GetColorU32(t.neutral.resting.background), 10 * s);
            Detail::Icons::Search(
                draw, {a.x + 16 * s, a.y + field / 2}, 16 * s, ImGui::GetColorU32(ImGuiCol_TextDisabled, .6f)
            );
            // The modal's only focus stop is its filter. Recover it after a click on
            // non-interactive content or Enter on an empty list.
            if (dialog && !ImGui::IsWindowAppearing() && !ImGui::IsAnyItemActive() &&
                ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows))
                ImGui::SetKeyboardFocusHere();
            // Clip scrolling text without shrinking the editor's pointer target over the icon.
            draw.PushClipRect({a.x + 29 * s, a.y}, b, true);
            const bool edited = InlineEditor(query, {.placeholder = hint}, false, 30);
            draw.PopClipRect();
            const bool typing = FilterHasFocus();
            if (!dialog && (ImGui::IsItemActive() || KeyboardFocusVisible()))
                FocusBorder(a, b, 10 * s, t.inputFocusBorder, s);
            else
                draw.AddRect(a, b, ImGui::GetColorU32(ImGuiCol_Border, .45f), 10 * s, 0, s);
            ImGui::SetCursorScreenPos({a.x, b.y + 4 * s});

            // Keep the caret in the filter while arrows move a single highlighted result.
            const auto key = ImGui::GetID("highlight");
            auto* storage = ImGui::GetStateStorage();
            int index = storage->GetInt(key, -1);
            const bool reset = edited || ImGui::IsWindowAppearing() || index < 0 ||
                               static_cast<std::size_t>(index) >= options.size() || options[index].disabled ||
                               !Match(options[index], query);
            if (reset)
                index = Next(options, -1, 1, query);
            const bool down = typing && ImGui::IsKeyPressed(ImGuiKey_DownArrow);
            const bool up = typing && ImGui::IsKeyPressed(ImGuiKey_UpArrow);
            if (down || up)
                index = Next(options, index, down ? 1 : -1, query);
            const bool enter = typing && (ImGui::IsKeyPressed(ImGuiKey_Enter, false) ||
                                          ImGui::IsKeyPressed(ImGuiKey_KeypadEnter, false));
            int result = enter ? index : -1;
            float list = std::max(1.f, height) * s;
            if (dialog) {
                const float available = ImGui::GetMainViewport()->WorkSize.y - field - 52 * s;
                list = std::max(1.f, std::min({list, available, ResultsHeight(options, query, s)}));
            } else if (height == 0) {
                // Keep inline content below the palette stationary while filtering.
                list = ResultsHeight(options, {}, s);
            }
            if (edited || ImGui::IsWindowAppearing())
                ImGui::SetNextWindowScroll({-1, 0});
            if (ImGui::BeginChild(
                    "results", {0, list}, ImGuiChildFlags_NavFlattened, ImGuiWindowFlags_NoScrollbar
                )) {
                const auto& io = ImGui::GetIO();
                // A stationary pointer can end up over a different row after filtering or
                // keyboard scrolling. Only deliberate pointer input takes over the highlight.
                const bool pointer =
                    !down && !up && !edited && (io.MouseDelta.x || io.MouseDelta.y || io.MouseWheel);
                bool any = false;
                std::string_view group;
                ImGui::PushItemFlag(ImGuiItemFlags_NoNav, true);
                for (int i = 0; i < static_cast<int>(options.size()); ++i) {
                    const auto& item = options[i];
                    if (!Match(item, query))
                        continue;
                    if (group != item.group) {
                        group = item.group;
                        GroupHeading(group, any, skin.style);
                    }
                    any = true;
                    if (ChoiceRow(item, i == index, false, true, s, t))
                        result = i;
                    if (pointer && !item.disabled && ImGui::IsItemHovered())
                        index = i;
                    if ((down || up) && i == index) {
                        const float top = ImGui::GetWindowPos().y;
                        if (ImGui::GetItemRectMin().y < top || ImGui::GetItemRectMax().y > top + list)
                            ImGui::SetScrollHereY();
                    }
                }
                ImGui::PopItemFlag();
                if (!any) {
                    const auto pos = ImGui::GetCursorScreenPos();
                    TextBlock(
                        "No results found.", width, std::min(list, 64 * s), false, pos,
                        ImGui::GetColorU32(t.mutedText), true
                    );
                }
            }
            ImGui::EndChild();
            storage->SetInt(key, index);
            return result;
        }
    } // namespace Detail

    int Command(std::string_view id, Options options, std::string& query, const char* hint, float height) {
        ComponentScope componentScope(Component::Command);
        Detail::Skin skin(id);
        skin.Surface();
        int result = -1;
        Detail::Panel(
            "frame", skin.style.theme.surface, true, {9, 9},
            [&] { result = Detail::CommandBody(options, query, hint, height, false); }, 0, 14
        );
        return result;
    }

    int CommandDialog(
        std::string_view id,
        Options commands,
        std::string& query,
        bool& open,
        const char* placeholder,
        float maxHeight,
        float width
    ) {
        ComponentScope componentScope(Component::Command, {}, false);
        int result = -1;
        Detail::Modal(
            id, {}, {}, open,
            [&] {
                result = Detail::CommandBody(commands, query, placeholder, maxHeight, true);
                if (result >= 0)
                    open = false;
            },
            {.width = width}, Detail::ModalKind::Command
        );
        return result;
    }
} // namespace ImGida
