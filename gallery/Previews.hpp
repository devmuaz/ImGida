#pragma once

#include "Catalog.hpp"

namespace Gallery {
    constexpr int previewWidth = 2160;
    constexpr int previewHeight = 1920;
    void ExportPreviews(Catalog& catalog, ImFont* medium);
} // namespace Gallery
