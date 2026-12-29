#pragma once

#include <cstdio>
#include <cstdlib>
#include <source_location>

namespace ImGida::Tests {
    // Keep checks active in release builds too.
    inline void Check(bool ok, const char* what, std::source_location at = std::source_location::current()) {
        if (!ok) {
            std::fprintf(
                stderr, "%s:%u: check failed: %s\n", at.file_name(), static_cast<unsigned>(at.line()), what
            );
            std::exit(EXIT_FAILURE);
        }
    }
} // namespace ImGida::Tests
