set(interaction_suites
    components/Alert.cpp
    components/AlertDialog.cpp
    components/Attachment.cpp
    components/Avatar.cpp
    components/Badge.cpp
    components/Breadcrumb.cpp
    components/Button.cpp
    components/ButtonGroup.cpp
    components/Checkbox.cpp
    components/Combobox.cpp
    components/Command.cpp
    components/ContextMenu.cpp
    components/DataTable.cpp
    components/Dialog.cpp
    components/DropdownMenu.cpp
    components/Empty.cpp
    components/Field.cpp
    components/HoverCard.cpp
    components/Icon.cpp
    components/Input.cpp
    components/InputGroup.cpp
    components/InputOTP.cpp
    components/Item.cpp
    components/Kbd.cpp
    components/Label.cpp
    components/Marker.cpp
    components/Menubar.cpp
    components/Popover.cpp
    components/Progress.cpp
    components/RadioGroup.cpp
    components/Select.cpp
    components/Separator.cpp
    components/Spinner.cpp
    components/Switch.cpp
    components/Table.cpp
    components/Tabs.cpp
    components/Textarea.cpp
    components/Theme.cpp
    components/Toggle.cpp
    components/ToggleGroup.cpp
    components/Tooltip.cpp
    integration/Layout.cpp
    integration/Customization.cpp
    integration/Patterns.cpp
    integration/Editors.cpp
    integration/Filtering.cpp
    integration/Focus.cpp
    integration/ImGuiInterop.cpp
    integration/InputGroupOverlays.cpp
    integration/Modals.cpp
    integration/SelectAndPreview.cpp
    integration/Shimmer.cpp
)

add_executable(ImGidaInteractionTests Main.cpp support/Host.cpp ${interaction_suites})
target_include_directories(ImGidaInteractionTests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(ImGidaInteractionTests PRIVATE ImGida::ImGida)
target_compile_options(ImGidaInteractionTests PRIVATE ${ImGida_warnings})
if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    # The RUN macro in Main.cpp uses C++20 __VA_OPT__.
    target_compile_options(ImGidaInteractionTests PRIVATE /Zc:preprocessor)
endif()

# Keep the test executable at its existing build location.
set_target_properties(ImGidaInteractionTests PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")

foreach(source IN LISTS interaction_suites)
    get_filename_component(suite "${source}" NAME_WE)
    get_filename_component(group "${source}" DIRECTORY)
    add_test(NAME "ImGida.${suite}" COMMAND ImGidaInteractionTests --suite "${suite}")
    set_tests_properties("ImGida.${suite}" PROPERTIES LABELS "${group}")
endforeach()

# Exercise the optional adapter when the host provides its renderer.
if(TARGET RichMd::RichMd)
    add_executable(ImGidaMarkdownTests integration/RichMarkdown.cpp support/Host.cpp)
    target_include_directories(ImGidaMarkdownTests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(ImGidaMarkdownTests PRIVATE ImGida::ImGida RichMd::RichMd)
    target_compile_options(ImGidaMarkdownTests PRIVATE ${ImGida_warnings})
    add_test(NAME ImGida.RichMarkdown COMMAND ImGidaMarkdownTests)
    set_tests_properties(ImGida.RichMarkdown PROPERTIES LABELS integration)
endif()
