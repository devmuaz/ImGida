#pragma once

/// @file
/// @brief Include the built-in ImGida components, styling and layout APIs.
///
/// Individual components can also be included directly. To render Markdown, include
/// `<ImGida/integrations/RichMarkdown.hpp>` separately and provide the imgui_rich_md dependency.
///
/// Keep caller-owned state across frames. Unless stated otherwise, strings, spans and callback captures
/// need to remain valid only for the duration of a call. The host owns textures and must keep them
/// available until the renderer consumes the frame's draw data.

#include <ImGida/Alert.hpp>
#include <ImGida/AlertDialog.hpp>
#include <ImGida/Attachment.hpp>
#include <ImGida/Avatar.hpp>
#include <ImGida/Badge.hpp>
#include <ImGida/Breadcrumb.hpp>
#include <ImGida/Button.hpp>
#include <ImGida/ButtonGroup.hpp>
#include <ImGida/Checkbox.hpp>
#include <ImGida/Clipboard.hpp>
#include <ImGida/Combobox.hpp>
#include <ImGida/Command.hpp>
#include <ImGida/Composition.hpp>
#include <ImGida/ContextMenu.hpp>
#include <ImGida/Control.hpp>
#include <ImGida/DataTable.hpp>
#include <ImGida/Dialog.hpp>
#include <ImGida/DropdownMenu.hpp>
#include <ImGida/Empty.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/HoverCard.hpp>
#include <ImGida/Icon.hpp>
#include <ImGida/Input.hpp>
#include <ImGida/InputGroup.hpp>
#include <ImGida/InputOTP.hpp>
#include <ImGida/Item.hpp>
#include <ImGida/Kbd.hpp>
#include <ImGida/Label.hpp>
#include <ImGida/Marker.hpp>
#include <ImGida/Menu.hpp>
#include <ImGida/Menubar.hpp>
#include <ImGida/Popover.hpp>
#include <ImGida/Progress.hpp>
#include <ImGida/RadioGroup.hpp>
#include <ImGida/Select.hpp>
#include <ImGida/Separator.hpp>
#include <ImGida/Spinner.hpp>
#include <ImGida/Steps.hpp>
#include <ImGida/Switch.hpp>
#include <ImGida/Table.hpp>
#include <ImGida/Tabs.hpp>
#include <ImGida/Textarea.hpp>
#include <ImGida/Theme.hpp>
#include <ImGida/Toggle.hpp>
#include <ImGida/ToggleGroup.hpp>
#include <ImGida/Tooltip.hpp>
#include <ImGida/Version.hpp>

#include <ImGida/Types.hpp>
#include <ImGida/Style.hpp>
#include <ImGida/Motion.hpp>
#include <ImGida/Draw.hpp>
#include <ImGida/Behavior.hpp>
#include <ImGida/Layout.hpp>
#include <ImGida/Typography.hpp>
#include <ImGida/Window.hpp>
#include <ImGida/Navigation.hpp>
#include <ImGida/Forms.hpp>
#include <ImGida/Disclosure.hpp>
#include <ImGida/Feedback.hpp>
#include <ImGida/Splitter.hpp>
