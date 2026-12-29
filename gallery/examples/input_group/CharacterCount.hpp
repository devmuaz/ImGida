#include <algorithm>
#include <string_view>

// Count UTF-8 code points, excluding continuation bytes.
static int CharacterCount(std::string_view text) {
    return static_cast<int>(std::count_if(text.begin(), text.end(), [](unsigned char c) {
        return (c & 0xC0) != 0x80;
    }));
}
