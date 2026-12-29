cmake_minimum_required(VERSION 3.24)
project(ImGidaConsumer LANGUAGES CXX)

# A standalone host supplies Dear ImGui in both installation modes.
if(NOT EXISTS "${IMGUI_SOURCE_DIR}/imgui.cpp")
    message(FATAL_ERROR "Set IMGUI_SOURCE_DIR to the Dear ImGui source directory")
endif()
add_library(host_imgui STATIC
    "${IMGUI_SOURCE_DIR}/imgui.cpp"
    "${IMGUI_SOURCE_DIR}/imgui_draw.cpp"
    "${IMGUI_SOURCE_DIR}/imgui_tables.cpp"
    "${IMGUI_SOURCE_DIR}/imgui_widgets.cpp")
target_include_directories(host_imgui PUBLIC "${IMGUI_SOURCE_DIR}")
add_library(imgui::imgui ALIAS host_imgui)

if(FETCHCONTENT_SOURCE_DIR_IMGIDA)
    include(FetchContent)
    FetchContent_Declare(ImGida SOURCE_DIR "${FETCHCONTENT_SOURCE_DIR_IMGIDA}")
    FetchContent_MakeAvailable(ImGida)
    get_directory_property(ImGida_VERSION_FULL DIRECTORY "${imgida_SOURCE_DIR}" DEFINITION ImGida_VERSION_FULL)
    foreach(field IN ITEMS VERSION_MAJOR VERSION_MINOR VERSION_PATCH)
        get_directory_property(ImGida_${field} DIRECTORY "${imgida_SOURCE_DIR}" DEFINITION PROJECT_${field})
    endforeach()
else()
    find_package(ImGida CONFIG REQUIRED)
endif()

if(EXPECTED_TAG AND NOT "v${ImGida_VERSION_FULL}" STREQUAL EXPECTED_TAG)
    message(FATAL_ERROR "Expected ${EXPECTED_TAG}, got ImGida ${ImGida_VERSION_FULL}")
endif()

add_executable(consumer main.cpp)
target_link_libraries(consumer PRIVATE ImGida::ImGida)
target_compile_definitions(consumer PRIVATE
    EXPECTED_VERSION="${ImGida_VERSION_FULL}"
    EXPECTED_MAJOR=${ImGida_VERSION_MAJOR}
    EXPECTED_MINOR=${ImGida_VERSION_MINOR}
    EXPECTED_PATCH=${ImGida_VERSION_PATCH})

enable_testing()
add_test(NAME ImGida.Consumer COMMAND consumer)
