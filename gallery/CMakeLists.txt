find_package(OpenGL REQUIRED)

# Embed the gallery fonts so the executable can run from any directory.
string(REPEAT "[0-9a-f][0-9a-f]" 16 font_line)
function(embed_bytes path output)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${path}")
    file(READ "${path}" bytes HEX)
    string(REGEX REPLACE "(${font_line})" "\\1\n        " bytes "${bytes}")
    string(STRIP "${bytes}" bytes)
    string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1," bytes "${bytes}")
    set(${output} "${bytes}" PARENT_SCOPE)
endfunction()
embed_bytes("${CMAKE_CURRENT_SOURCE_DIR}/assets/office-previews.rgb" officePhotos)
embed_bytes("${CMAKE_CURRENT_SOURCE_DIR}/assets/avatars.rgb" avatarPhotos)
configure_file(Photos.hpp.in Photos.hpp @ONLY)
foreach(weight IN ITEMS Light Regular Medium Bold)
    set(font_file "${CMAKE_CURRENT_SOURCE_DIR}/fonts/Geist-${weight}.ttf")
    embed_bytes("${font_file}" Geist${weight})
endforeach()
configure_file(Fonts.hpp.in Fonts.hpp @ONLY)
configure_file(fonts/OFL-Geist.txt OFL-Geist.txt COPYONLY)

# Embed each compiled example in the Code tab and use the same source for Copy code.
file(GLOB_RECURSE examples CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/examples/*.cpp")
set(example_header "#pragma once\n#include \"ExamplePage.hpp\"\n")
foreach(path IN LISTS examples)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${path}")
    get_filename_component(name "${path}" NAME_WE)
    file(READ "${path}" code)
    # Inline shared example data so Copy produces standalone C++.
    string(REGEX MATCHALL [[#include "[A-Za-z0-9_./]+[.]hpp"]] local_includes "${code}")
    foreach(line IN LISTS local_includes)
        string(REGEX MATCH [[[A-Za-z0-9_./]+[.]hpp]] header "${line}")
        get_filename_component(dir "${path}" DIRECTORY)
        get_filename_component(header "${dir}/${header}" ABSOLUTE)
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${header}")
        file(READ "${header}" data)
        string(STRIP "${data}" data)
        string(REPLACE "${line}" "${data}" code "${code}")
    endforeach()
    string(REGEX MATCH "(void|bool) ${name}\\([^)]*\\)" signature "${code}")
    if(NOT signature)
        message(FATAL_ERROR "Expected a void or bool example function named ${name} in ${path}")
    endif()
    string(APPEND example_header
        "${signature};\nnamespace Gallery::Samples {\n"
        "    inline constexpr auto ${name} = Sample::From<::${name}>(\"${name}\", R\"example(${code})example\");\n}\n")
endforeach()
file(CONFIGURE OUTPUT ExampleSources.hpp CONTENT "${example_header}" @ONLY)

set(gallery_sources
    main.cpp
    Catalog.cpp
    pages/CustomizationPage.cpp
    pages/LayoutPage.cpp
    pages/TypographyPage.cpp
    pages/WindowPage.cpp
    pages/SplitterPage.cpp
    pages/ButtonPage.cpp
    pages/BadgePage.cpp
    pages/CheckboxPage.cpp
    pages/SwitchPage.cpp
    pages/LabelPage.cpp
    pages/SpinnerPage.cpp
    pages/SeparatorPage.cpp
    pages/TogglePage.cpp
    pages/ButtonGroupPage.cpp
    pages/ToggleGroupPage.cpp
    pages/FormsPage.cpp
    pages/InputPage.cpp
    pages/TextareaPage.cpp
    pages/InputGroupPage.cpp
    pages/InputOTPPage.cpp
    pages/FieldPage.cpp
    pages/SelectPage.cpp
    pages/ComboboxPage.cpp
    pages/RadioGroupPage.cpp
    pages/DisclosurePage.cpp
    pages/FeedbackPage.cpp
    pages/AlertPage.cpp
    pages/AttachmentPage.cpp
    pages/AvatarPage.cpp
    pages/EmptyPage.cpp
    pages/ItemPage.cpp
    pages/KbdPage.cpp
    pages/MarkerPage.cpp
    pages/ProgressPage.cpp
    pages/TablePage.cpp
    pages/DataTablePage.cpp
    pages/NavigationPage.cpp
    pages/BreadcrumbPage.cpp
    pages/CommandPage.cpp
    pages/MenubarPage.cpp
    pages/TabsPage.cpp
    pages/AlertDialogPage.cpp
    pages/ContextMenuPage.cpp
    pages/DialogPage.cpp
    pages/DropdownMenuPage.cpp
    pages/HoverCardPage.cpp
    pages/PopoverPage.cpp
    pages/TooltipPage.cpp
    ${examples})
# Both executables use the same samples, gallery host and renderer. Only the
# interactive gallery draws the surrounding navigation and source inspector.
function(add_gallery target page_renderer)
    add_executable(${target} ${gallery_sources} ${page_renderer})
    target_include_directories(${target} PRIVATE
        "${CMAKE_CURRENT_BINARY_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(${target} PRIVATE
        ImGida::ImGida Lucide::ImGui glfw OpenGL::GL ${CMAKE_DL_LIBS})

    if(IMGIDA_IMGUI_BACKENDS_TARGET)
        target_link_libraries(${target} PRIVATE "${IMGIDA_IMGUI_BACKENDS_TARGET}")
    else()
        set(imgui_backends "${imgida_imgui_SOURCE_DIR}/backends")
        target_sources(${target} PRIVATE
            "${imgui_backends}/imgui_impl_glfw.cpp"
            "${imgui_backends}/imgui_impl_opengl3.cpp")
        target_include_directories(${target} PRIVATE "${imgui_backends}")
    endif()

    if(APPLE)
        target_compile_definitions(${target} PRIVATE GL_SILENCE_DEPRECATION)
    endif()
endfunction()

# The two Dear ImGui backends have their own warning policy.
if(ImGida_warnings)
    set_property(SOURCE ${gallery_sources} ExamplePage.cpp Playground.cpp Previews.cpp
        APPEND PROPERTY COMPILE_OPTIONS ${ImGida_warnings})
endif()
add_gallery(ImGidaGallery ExamplePage.cpp)
target_sources(ImGidaGallery PRIVATE Playground.cpp)

option(IMGIDA_BUILD_PREVIEWS "Enable the documentation screenshot exporter" OFF)
if(IMGIDA_BUILD_PREVIEWS)
    find_package(PNG REQUIRED)
    find_package(Python3 3.8 REQUIRED COMPONENTS Interpreter)
    add_gallery(ImGidaPreviews Previews.cpp)
    set_target_properties(ImGidaPreviews PROPERTIES EXCLUDE_FROM_ALL ON)
    target_link_libraries(ImGidaPreviews PRIVATE PNG::PNG)
    target_compile_definitions(ImGidaPreviews PRIVATE IMGIDA_PREVIEWS="${CMAKE_CURRENT_BINARY_DIR}/usage")
    add_custom_target(imgida-usage
        COMMAND ImGidaPreviews
        COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/tools/usage.py"
            "${CMAKE_CURRENT_BINARY_DIR}/usage"
        DEPENDS ImGidaPreviews
        COMMENT "Render gallery previews and refresh docs/USAGE.md"
        VERBATIM)
endif()
