set(IMGIDA_VERSION_OVERRIDE "" CACHE STRING "Release tag or version supplied by the build (e.g. v0.2.0)")

# Resolve the library's own version even when a host adds it via FetchContent.
function(imgida_resolve_version source_dir)
    set(version "${IMGIDA_VERSION_OVERRIDE}")
    if(version STREQUAL "" AND EXISTS "${source_dir}/.git")
        find_package(Git QUIET)
        if(Git_FOUND)
            execute_process(
                COMMAND "${GIT_EXECUTABLE}" describe --tags --abbrev=0 --match "v[0-9]*.[0-9]*.[0-9]*"
                WORKING_DIRECTORY "${source_dir}"
                OUTPUT_VARIABLE version OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
        endif()
    endif()

    # git archive expands this placeholder when it has access to the tags.
    if(version STREQUAL "" AND EXISTS "${source_dir}/cmake/ArchiveVersion.txt")
        file(STRINGS "${source_dir}/cmake/ArchiveVersion.txt" version LIMIT_COUNT 1 REGEX "^v[0-9]")
    endif()
    if(version STREQUAL "")
        set(version "0.1.0")
    endif()

    # CMake project() needs a numeric version. Keep the suffix for C++ and consumers.
    string(REGEX REPLACE "^v" "" version "${version}")
    set(number "(0|[1-9][0-9]*)")
    set(identifier "(0|[1-9][0-9]*|[0-9]*[A-Za-z-][0-9A-Za-z-]*)")
    if(NOT version MATCHES "^(${number}[.]${number}[.]${number})(-${identifier}([.]${identifier})*)?$")
        message(FATAL_ERROR
            "Invalid ImGida version '${version}'. Expected vMAJOR.MINOR.PATCH "
            "or a prerelease such as v0.2.0-beta.1")
    endif()
    set(ImGida_VERSION_NUMBER "${CMAKE_MATCH_1}" PARENT_SCOPE)
    set(ImGida_VERSION_FULL "${version}" PARENT_SCOPE)
endfunction()
