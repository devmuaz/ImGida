# These targets are explicit developer commands, independent of the default build.
find_program(IMGIDA_CLANG_FORMAT NAMES clang-format)
if(IMGIDA_CLANG_FORMAT)
    file(GLOB_RECURSE format_sources CONFIGURE_DEPENDS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}"
        "include/ImGida/*.hpp" "src/*.hpp" "src/*.cpp"
        "gallery/*.hpp" "gallery/*.cpp" "tests/*.hpp" "tests/*.cpp")
    list(JOIN format_sources "\n" format_lines)
    set(format_list "${CMAKE_CURRENT_BINARY_DIR}/imgida-format-files.txt")
    file(CONFIGURE OUTPUT "${format_list}" CONTENT "${format_lines}\n" @ONLY)

    add_custom_target(imgida-format-check
        COMMAND "${IMGIDA_CLANG_FORMAT}" --dry-run --Werror "--files=${format_list}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        COMMENT "Checking ImGida formatting" VERBATIM)
    add_custom_target(imgida-format
        COMMAND "${IMGIDA_CLANG_FORMAT}" -i "--files=${format_list}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        COMMENT "Formatting ImGida sources in place" VERBATIM)
else()
    message(STATUS "clang-format unavailable, skipping ImGida formatting targets")
endif()

find_program(IMGIDA_CLANG_TIDY NAMES clang-tidy)
if(NOT IMGIDA_CLANG_TIDY)
    message(STATUS "clang-tidy unavailable, skipping imgida-tidy")
elseif(NOT CMAKE_GENERATOR MATCHES "Ninja|Makefiles")
    message(STATUS "imgida-tidy requires a Ninja or Makefile compilation database")
else()
    # Symbolic outputs let the build tool schedule one check per translation unit
    # in parallel and rerun every check on each explicit invocation.
    set(tidy_checks)
    foreach(target IN ITEMS ImGida ImGidaGallery ImGidaInteractionTests)
        if(NOT TARGET ${target})
            continue()
        endif()
        set_property(TARGET ${target} PROPERTY EXPORT_COMPILE_COMMANDS ON)
        get_target_property(source_dir ${target} SOURCE_DIR)
        get_target_property(sources ${target} SOURCES)
        foreach(source IN LISTS sources)
            cmake_path(ABSOLUTE_PATH source BASE_DIRECTORY "${source_dir}" NORMALIZE)
            file(RELATIVE_PATH relative "${CMAKE_CURRENT_SOURCE_DIR}" "${source}")
            if(NOT relative MATCHES "^(src|gallery|tests)/.*[.]cpp$")
                continue()
            endif()
            set(check "${CMAKE_CURRENT_BINARY_DIR}/imgida-tidy/${relative}.check")
            set_source_files_properties("${check}" PROPERTIES SYMBOLIC TRUE)
            add_custom_command(OUTPUT "${check}"
                COMMAND "${IMGIDA_CLANG_TIDY}" --quiet "--warnings-as-errors=*"
                    -p "${CMAKE_BINARY_DIR}" "${source}"
                COMMENT "Checking ${relative}" VERBATIM)
            list(APPEND tidy_checks "${check}")
        endforeach()
    endforeach()
    add_custom_target(imgida-tidy DEPENDS ${tidy_checks})
endif()
