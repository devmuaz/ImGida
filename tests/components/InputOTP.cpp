#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/InputOTP.hpp>

#include <string>

namespace ImGida::Tests {
    void OTPEditing(float scale) {
        Host host;
        host.io.DisplaySize = {960, 720};
        host.io.ConfigMacOSXBehaviors = false;
        host.io.ConfigInputTextCursorBlink = false;
        ImGui::GetStyle().Colors[ImGuiCol_InputTextCursor] = {1, 0, 1, 1};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        static std::string clipboard;
        ImGui::GetPlatformIO().Platform_GetClipboardTextFn = [](ImGuiContext*) {
            return clipboard.c_str();
        };
        ImGui::GetPlatformIO().Platform_SetClipboardTextFn = [](ImGuiContext*, const char* s) {
            clipboard = s;
        };
        std::string code, pin, mixed, custom, locked = "123456", other;
        ImVec2 start{}, disabled{}, last{};
        int edits = 0;
        bool pinActive = false;
        const Content body = [&] {
            ThemeScope theme(scale == 1.5f ? DarkTheme() : LightTheme(), scale);
            auto size = [&](float width, float height = 32) {
                const auto actual = ImGui::GetItemRectSize();
                Check(actual.x == width * scale && actual.y == height * scale, "OTP geometry scales once");
            };
            start = ImGui::GetCursorScreenPos();
            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const int begin = vertices.Size;
            const auto nativeCaret = ImGui::GetColorU32(ImGuiCol_InputTextCursor);
            edits += InputOTP("code", code, {.groupSize = 2, .invalid = code == "000000"});
            for (int i = begin; i < vertices.Size; ++i)
                Check(vertices[i].col != nativeCaret, "OTP hides the unsegmented InputText caret");
            size(224);
            disabled = ImGui::GetCursorScreenPos();
            Check(
                !InputOTP("locked", locked, {.groupSize = 3, .disabled = true}),
                "disabled OTP reports no edits"
            );
            size(208);
            (void)InputOTP("pin", pin, {.length = 4});
            pinActive = ImGui::IsItemActive();
            size(128);
            (void)InputOTP("mixed", mixed, {.groupSize = 3, .pattern = OTPPattern::Alphanumeric});
            size(208);
            (void)InputOTP("custom", custom, {.length = 5, .groupSize = 2, .pattern = [](char c) {
                                                  return c >= 'A' && c <= 'F';
                                              }});
            size(192);
            (void)InputOTP("legacy", other, 6, 2);
            size(208);
            (void)InputOTP("form", other, {.groupSize = 3, .slotSize = {44, 48}, .separatorWidth = 40});
            size(304, 48);
            last = ImGui::GetItemRectMin();
            Check(!InputOTP("bad", other, {.length = 33}), "invalid length is ignored");
        };
        auto type = [&](const char* text) {
            host.io.AddInputCharactersUTF8(text);
            host.Frame(body);
        };
        auto chord = [&](ImGuiKey key) {
            host.io.AddKeyEvent(ImGuiMod_Ctrl, true);
            host.Key(key, body);
            host.io.AddKeyEvent(ImGuiMod_Ctrl, false);
            host.Frame(body);
        };
        host.Frame(body);
        host.Frame(body);
        host.Click({start.x + 16 * scale, start.y + 16 * scale}, body);
        clipboard = "12-34 5678";
        chord(ImGuiKey_V);
        Check(code == "123456" && edits == 1, "OTP filters and limits clipboard input");
        host.Click({start.x + 176 * scale, start.y + 16 * scale}, body);
        type("9");
        Check(code == "123496" && edits == 2, "click targets the slot after two separators");
        host.Key(ImGuiKey_LeftArrow, body);
        type("5");
        Check(code == "123456", "arrow navigation replaces a digit in a complete code");
        chord(ImGuiKey_A);
        chord(ImGuiKey_C);
        Check(clipboard == code, "copy omits visual separators");
        clipboard = "00-00-00";
        chord(ImGuiKey_V);
        Check(code == "000000", "paste replaces the whole selection");
        const ImVec2 sixth{start.x + 208 * scale, start.y + 16 * scale};
        for (int i = 0; i < 3; ++i) {
            host.Click(sixth, body);
            chord(ImGuiKey_C);
            Check(clipboard == "0", "repeated clicks select only one OTP slot");
        }
        type("8");
        Check(code == "000008", "typing after repeated clicks replaces the last digit");
        host.io.AddMousePosEvent(start.x + 48 * scale, sixth.y);
        host.io.AddMouseButtonEvent(0, true);
        host.Frame(body);
        host.io.AddMousePosEvent(start.x + 49 * scale, sixth.y);
        host.Frame(body);
        host.io.AddMouseButtonEvent(0, false);
        host.Frame(body);
        type("7");
        Check(code == "070008", "slight pointer movement keeps the clicked OTP slot selected");
        host.Click({start.x + 90 * scale, start.y + 16 * scale}, body);
        clipboard = "987 654";
        chord(ImGuiKey_V);
        Check(code == "987654", "a complete pasted code replaces an existing code from any slot");
        host.io.AddKeyEvent(ImGuiMod_Shift, true);
        host.Key(ImGuiKey_LeftArrow, body);
        host.io.AddKeyEvent(ImGuiMod_Shift, false);
        host.Frame(body);
        chord(ImGuiKey_C);
        Check(clipboard == "4", "Shift and arrows select a character after paste");
        host.io.AddMousePosEvent(start.x + 48 * scale, start.y + 16 * scale);
        host.io.AddMouseButtonEvent(0, true);
        host.Frame(body);
        host.io.AddMousePosEvent(start.x + 176 * scale, start.y + 16 * scale);
        host.Frame(body);
        host.io.AddMouseButtonEvent(0, false);
        host.Frame(body);
        chord(ImGuiKey_C);
        Check(clipboard == "8765", "drag selection maps across both gaps");
        host.Key(ImGuiKey_Tab, body);
        host.Frame(body);
        Check(pinActive, "Tab visits the code once and skips the disabled code");
        type("a12345");
        Check(pin == "1234", "four digit PIN rejects letters and overflow");
        host.Click({disabled.x + 12 * scale, disabled.y + 12 * scale}, body);
        type("8");
        Check(locked == "123456", "disabled code ignores pointer and typing");
        const float row = disabled.y - start.y;
        host.Click({start.x + 16 * scale, start.y + row * 3 + 16 * scale}, body);
        type("a1-XéB23");
        Check(mixed == "a1XB23", "alphanumeric OTP keeps letter case and rejects non-ASCII");
        host.Click({start.x + 16 * scale, start.y + row * 4 + 16 * scale}, body);
        type("ABCd-1EF");
        Check(custom == "ABCEF", "custom OTP pattern and partial last group");
        host.Click({last.x + 22 * scale, last.y + 40 * scale}, body);
        type("3");
        Check(other == "3", "large slots use the whole visible height for input");
    }
} // namespace ImGida::Tests
