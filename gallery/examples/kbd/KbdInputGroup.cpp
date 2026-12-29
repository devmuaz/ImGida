#include "SearchWithKeys.hpp"

void KbdInputGroup(const ImGida::Theme& theme, float) {
    static std::string query;
    SearchWithKeys(theme, query, 320);
}
