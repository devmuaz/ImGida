# Only the explicitly enabled gallery may acquire source dependencies.
include(FetchContent)

set(IMGIDA_IMGUI_BACKENDS_TARGET "" CACHE STRING "Host target providing GLFW and OpenGL3 ImGui backends")
set(IMGIDA_LUCIDE_SOURCE_DIR "" CACHE PATH "Local lucide-cpp checkout for the gallery")
set(IMGIDA_LUCIDE_URL "" CACHE STRING "Override the gallery's pinned lucide-cpp archive URL")
set(IMGIDA_LUCIDE_SHA256 "" CACHE STRING "SHA256 of the lucide-cpp archive override")

set(ImGida_bundled_imgui "")
if(TARGET "${IMGIDA_IMGUI_TARGET}")
    # Never combine a host build with backends from an unrelated ImGui release.
    if(IMGIDA_IMGUI_BACKENDS_TARGET)
        if(NOT TARGET "${IMGIDA_IMGUI_BACKENDS_TARGET}")
            message(FATAL_ERROR
                "Unknown IMGIDA_IMGUI_BACKENDS_TARGET: ${IMGIDA_IMGUI_BACKENDS_TARGET}"
            )
        endif()
    elseif(FETCHCONTENT_SOURCE_DIR_IMGIDA_IMGUI)
        set(imgida_imgui_SOURCE_DIR "${FETCHCONTENT_SOURCE_DIR_IMGIDA_IMGUI}")
    else()
        message(FATAL_ERROR
            "The gallery needs IMGIDA_IMGUI_BACKENDS_TARGET or a matching "
            "FETCHCONTENT_SOURCE_DIR_IMGIDA_IMGUI when using host target ${IMGIDA_IMGUI_TARGET}."
        )
    endif()
elseif(IMGIDA_IMGUI_BACKENDS_TARGET OR TARGET Lucide::ImGui)
    message(FATAL_ERROR
        "Set IMGIDA_IMGUI_TARGET to the existing Dear ImGui target used by "
        "the host's backends and Lucide::ImGui adapter."
    )
else()
    FetchContent_Declare(imgida_imgui
        URL https://codeload.github.com/ocornut/imgui/tar.gz/refs/tags/v1.92.7
        URL_HASH SHA256=b21b14ce1ef6dd4d85fa54f68f8449a9be94f3b453aba7fe4ea2a9764e43a5ef)
    FetchContent_MakeAvailable(imgida_imgui)
    add_library(ImGidaGalleryImGui STATIC
        "${imgida_imgui_SOURCE_DIR}/imgui.cpp"
        "${imgida_imgui_SOURCE_DIR}/imgui_draw.cpp"
        "${imgida_imgui_SOURCE_DIR}/imgui_tables.cpp"
        "${imgida_imgui_SOURCE_DIR}/imgui_widgets.cpp")
    target_include_directories(ImGidaGalleryImGui PUBLIC "${imgida_imgui_SOURCE_DIR}")
    set(ImGida_bundled_imgui ImGidaGalleryImGui)
    set(IMGIDA_IMGUI_TARGET ${ImGida_bundled_imgui})
endif()

function(imgida_gallery_lucide)
    if(TARGET Lucide::ImGui)
        return()
    endif()

    # Use the same ImGui target for the source adapter and the installed package.
    set(LUCIDE_IMGUI_TARGET "${IMGIDA_IMGUI_TARGET}")
    set(source "${IMGIDA_LUCIDE_SOURCE_DIR}")
    if(NOT source)
        set(source "${FETCHCONTENT_SOURCE_DIR_IMGIDA_LUCIDE}")
    endif()
    if(NOT source AND NOT TARGET Lucide::Core)
        find_package(Lucide 0.1 CONFIG QUIET COMPONENTS ImGui)
        if(TARGET Lucide::ImGui)
            return()
        endif()
    endif()
    if(TARGET Lucide::Core)
        message(FATAL_ERROR
            "Lucide::Core is available without Lucide::ImGui. Enable the host adapter "
            "or select a full source checkout with IMGIDA_LUCIDE_SOURCE_DIR before package discovery."
        )
    endif()
    if(NOT source)
        # Keep the default pin out of the cache so updates also reach existing builds.
        if(NOT IMGIDA_LUCIDE_URL AND NOT IMGIDA_LUCIDE_SHA256)
            set(lucide_tag "v0.1.0")
            set(IMGIDA_LUCIDE_URL
                "https://github.com/devmuaz/lucide-cpp/releases/download/${lucide_tag}/lucide-cpp-${lucide_tag}.tar.gz")
            set(IMGIDA_LUCIDE_SHA256
                "535993d3169669c39b905776d7202e9483b0d961aae82233caa0d8982c5b8e74")
        endif()
        string(LENGTH "${IMGIDA_LUCIDE_SHA256}" hash_length)
        if(NOT IMGIDA_LUCIDE_URL OR NOT hash_length EQUAL 64
                OR NOT IMGIDA_LUCIDE_SHA256 MATCHES "^[0-9a-fA-F]+$")
            message(FATAL_ERROR
                "To override lucide-cpp, set both IMGIDA_LUCIDE_URL and a 64-digit "
                "hexadecimal IMGIDA_LUCIDE_SHA256."
            )
        endif()
        # Populate only. The explicit subdirectory below excludes Lucide's install rules.
        FetchContent_Declare(imgida_lucide URL "${IMGIDA_LUCIDE_URL}"
            URL_HASH "SHA256=${IMGIDA_LUCIDE_SHA256}" SOURCE_SUBDIR _imgida_download_only)
        FetchContent_MakeAvailable(imgida_lucide)
        set(source "${imgida_lucide_SOURCE_DIR}")
    endif()
    if(NOT EXISTS "${source}/CMakeLists.txt")
        message(FATAL_ERROR
            "Invalid lucide-cpp source directory: ${source}"
        )
    endif()
    set(LUCIDE_BUILD_IMGUI ON)
    set(LUCIDE_BUILD_TESTS OFF)
    add_subdirectory("${source}" "${CMAKE_CURRENT_BINARY_DIR}/gallery-lucide" EXCLUDE_FROM_ALL)
endfunction()
imgida_gallery_lucide()

if(NOT TARGET glfw AND NOT FETCHCONTENT_SOURCE_DIR_IMGIDA_GLFW)
    find_package(glfw3 3.4 QUIET)
endif()
if(NOT TARGET glfw)
    set(GLFW_BUILD_DOCS OFF)
    set(GLFW_BUILD_EXAMPLES OFF)
    set(GLFW_BUILD_TESTS OFF)
    set(GLFW_INSTALL OFF)
    FetchContent_Declare(imgida_glfw
        URL https://codeload.github.com/glfw/glfw/tar.gz/refs/tags/3.4
        URL_HASH SHA256=c038d34200234d071fae9345bc455e4a8f2f544ab60150765d7704e08f3dac01)
    FetchContent_MakeAvailable(imgida_glfw)
endif()
