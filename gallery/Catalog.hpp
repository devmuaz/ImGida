#pragma once
#include "ExamplePage.hpp"
#include <ImGida/ImGida.hpp>
#include <array>
#include <string>

namespace Gallery {
    enum class Page {
        Button,
        Badge,
        Checkbox,
        Switch,
        Label,
        Spinner,
        Separator,
        Toggle,
        ButtonGroup,
        ToggleGroup,
        Input,
        Textarea,
        InputGroup,
        InputOTP,
        Field,
        Select,
        Combobox,
        RadioGroup,
        Alert,
        Attachment,
        Avatar,
        Empty,
        Item,
        Kbd,
        Marker,
        Progress,
        Table,
        DataTable,
        Breadcrumb,
        Command,
        Menubar,
        Tabs,
        AlertDialog,
        ContextMenu,
        Dialog,
        DropdownMenu,
        HoverCard,
        Popover,
        Tooltip
    };

    struct Catalog {
        ImFont* codeFont = nullptr;
        std::array<ImFont*, 4> weights{};
        GalleryImages images{};
        Page page = Page::Button;
        std::string filter;
        ImVec2 clearMin{}, clearMax{};
        bool focusFilter = false;

        void Navigation(const ImGida::Theme& theme, float scale, bool narrow, bool& darkMode);
        void Draw(const ImGida::Theme& theme, float scale);
    };
} // namespace Gallery
