cmake_minimum_required(VERSION 3.24)
include(cmake/Version.cmake)
imgida_resolve_version("${CMAKE_CURRENT_SOURCE_DIR}")
project(ImGida VERSION ${ImGida_VERSION_NUMBER} LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(IMGIDA_BUILD_GALLERY "Build the native GLFW/OpenGL gallery" OFF)
option(IMGIDA_BUILD_TESTS "Build native interaction checks" OFF)
option(IMGIDA_ENABLE_WARNINGS "Enable extra warnings for ImGida sources" OFF)
option(IMGIDA_ENABLE_TOOLS "Add ImGida formatting and static analysis targets" OFF)
option(IMGIDA_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
set(IMGIDA_IMGUI_TARGET "imgui::imgui" CACHE STRING "Host's Dear ImGui CMake target")

if(IMGIDA_BUILD_GALLERY)
    include(cmake/GalleryDependencies.cmake)
endif()

if(NOT TARGET "${IMGIDA_IMGUI_TARGET}")
    message(FATAL_ERROR
        "ImGida needs a Dear ImGui target. Define imgui::imgui before adding ImGida, "
        "set IMGIDA_IMGUI_TARGET to your existing target, or enable IMGIDA_BUILD_GALLERY."
    )
endif()

# Apply UTF-8 to ImGida, the gallery and tests after compiler detection.
if(MSVC OR CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    add_compile_options(/utf-8)
endif()

# Each public component has a matching header and implementation.
set(ImGida_components
    Style
    Motion
    Draw
    Behavior
    Layout
    Typography
    Window
    Clipboard
    Navigation
    Forms
    Disclosure
    Feedback
    Splitter
    Alert
    AlertDialog
    Attachment
    Avatar
    Badge
    Breadcrumb
    Button
    ButtonGroup
    Checkbox
    Combobox
    Command
    ContextMenu
    Control
    DataTable
    Dialog
    DropdownMenu
    Empty
    Field
    HoverCard
    Icon
    Input
    InputGroup
    InputOTP
    Item
    Kbd
    Label
    Marker
    Menu
    Menubar
    Popover
    Progress
    RadioGroup
    Select
    Separator
    Spinner
    Steps
    Switch
    Table
    Tabs
    Textarea
    Theme
    Toggle
    ToggleGroup
    Tooltip
)
add_library(ImGida STATIC
    src/detail/ChoiceControl.cpp
    src/detail/ChoiceList.cpp
    src/detail/ChoiceStrip.cpp
    src/detail/Icons.cpp
    src/detail/MenuSurface.cpp
    src/detail/Modal.cpp
    src/detail/Popup.cpp
    src/detail/Primitives.cpp
    src/detail/TableGrid.cpp
    src/detail/TextEditor.cpp
)
set(ImGida_headers)
foreach(component IN LISTS ImGida_components)
    target_sources(ImGida PRIVATE src/${component}.cpp)
    list(APPEND ImGida_headers include/ImGida/${component}.hpp)
endforeach()
add_library(ImGida::ImGida ALIAS ImGida)
target_compile_features(ImGida PUBLIC cxx_std_20)
set_target_properties(ImGida PROPERTIES POSITION_INDEPENDENT_CODE ON)
# Export the numeric components and the full version, including any prerelease suffix.
set(ImGida_generated "${CMAKE_CURRENT_BINARY_DIR}/generated")
configure_file(cmake/Version.hpp.in "${ImGida_generated}/ImGida/Version.hpp" @ONLY)
target_sources(ImGida PUBLIC FILE_SET HEADERS BASE_DIRS include "${ImGida_generated}" FILES
    "${ImGida_generated}/ImGida/Version.hpp"
    ${ImGida_headers}
    include/ImGida/Types.hpp
    include/ImGida/Composition.hpp
    include/ImGida/integrations/RichMarkdown.hpp
    include/ImGida/ImGida.hpp)
target_link_libraries(ImGida PUBLIC "$<BUILD_INTERFACE:${IMGIDA_IMGUI_TARGET}>")

set(ImGida_warnings)
if(IMGIDA_ENABLE_WARNINGS)
    if(MSVC OR CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
        set(ImGida_warnings /W4)
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "^(AppleClang|Clang|GNU)$")
        set(ImGida_warnings -Wall -Wextra -Wpedantic)
    endif()
    target_compile_options(ImGida PRIVATE ${ImGida_warnings})
endif()

if(IMGIDA_BUILD_GALLERY)
    add_subdirectory(gallery)
endif()

if(IMGIDA_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(IMGIDA_ENABLE_SANITIZERS)
    include(cmake/Sanitizers.cmake)
endif()

if(IMGIDA_ENABLE_TOOLS)
    include(cmake/QualityTargets.cmake)
endif()

set(ImGida_cmake_dir "${CMAKE_INSTALL_LIBDIR}/cmake/ImGida")
install(TARGETS ImGida EXPORT ImGidaTargets
    ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    FILE_SET HEADERS DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")
install(FILES LICENSE licenses/Lucide-ISC.txt licenses/Feather-MIT.txt
    DESTINATION "${CMAKE_INSTALL_DATADIR}/licenses/ImGida")
install(EXPORT ImGidaTargets NAMESPACE ImGida:: DESTINATION "${ImGida_cmake_dir}")
configure_package_config_file(cmake/ImGidaConfig.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/ImGidaConfig.cmake"
    INSTALL_DESTINATION "${ImGida_cmake_dir}")
write_basic_package_version_file("${CMAKE_CURRENT_BINARY_DIR}/ImGidaConfigVersion.cmake"
    VERSION "${PROJECT_VERSION}" COMPATIBILITY SameMinorVersion)
install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/ImGidaConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/ImGidaConfigVersion.cmake"
    DESTINATION "${ImGida_cmake_dir}")
