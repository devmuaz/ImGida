#pragma once

#include <ImGida/Composition.hpp>
#include <cstdint>

namespace ImGida {
    struct ToggleGroupOptions;
    struct RadioGroupOptions;
} // namespace ImGida

namespace ImGida::Detail {
    enum class StripKind { Action, Toggle, Tab, LineTab, Radio };

    struct Segment {
        bool activated;
        bool focused;
    };

    Segment DrawSegment(
        std::string_view id,
        std::string_view textValue,
        bool disabled,
        bool selected,
        StripKind kind,
        ButtonVariant variant,
        ImDrawFlags corners,
        Size size = Size::Standard,
        Icon icon = nullptr,
        Orientation orientation = Orientation::Horizontal,
        const ToggleGroupOptions* group = nullptr,
        int index = 0,
        float tabWidth = 0,
        const Renderer* render = nullptr,
        std::string_view badge = {}
    );

    struct StripOptions {
        Size size = Size::Standard;
        const ToggleGroupOptions* toggles = nullptr;
        bool separator = false;
        const Content* more = nullptr;
        const RadioGroupOptions* radio = nullptr;
        bool radioCards = false;
        bool fillWidth = false;
        const Renderer* render = nullptr;
    };

    int Strip(
        std::string_view id,
        Options choices,
        int selected,
        Orientation orientation,
        StripKind kind,
        ButtonVariant variant,
        std::span<std::uint8_t> multi = {},
        StripOptions options = {}
    );

    bool UpdateSelection(int& selected, int pick);
} // namespace ImGida::Detail
