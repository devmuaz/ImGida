#pragma once
#include "ExamplePage.hpp"
#include "Playground.hpp"
#include <ImGida/ImGida.hpp>
#include <array>
#include <string>

namespace Gallery {
    enum class Page {
        Playground,
        Customization,
        Layout,
        Typography,
        Window,
        Splitter,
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
        Forms,
        Input,
        Textarea,
        InputGroup,
        InputOTP,
        Field,
        Select,
        Combobox,
        RadioGroup,
        Disclosure,
        Feedback,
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
        Navigation,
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
        Playground playground;
        std::string filter;
        ImVec2 clearMin{}, clearMax{};
        bool focusFilter = false;

        void Navigation(const ImGida::Theme& theme, float scale, bool narrow, bool& darkMode);
        void Draw(const ImGida::Theme& theme, float scale);
    };
} // namespace Gallery
