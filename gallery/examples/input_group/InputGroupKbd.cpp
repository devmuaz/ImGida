#include "../kbd/SearchWithKeys.hpp"

void InputGroupKbd(const ImGida::Theme& theme, float) {
    static std::string query;
    SearchWithKeys(theme, query, 384);
}
