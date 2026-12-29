if(MSVC OR CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC"
        OR NOT CMAKE_CXX_COMPILER_ID MATCHES "^(AppleClang|Clang|GNU)$")
    message(FATAL_ERROR
        "IMGIDA_ENABLE_SANITIZERS requires GCC or Clang with ASan and UBSan support."
    )
endif()

include(CheckCXXSourceCompiles)
include(CMakePushCheckState)

set(ImGida_sanitizers -fsanitize=address,undefined)
set(ImGida_sanitizer_flags ${ImGida_sanitizers} -fno-omit-frame-pointer -fno-sanitize-recover=undefined)
cmake_push_check_state(RESET)
list(JOIN ImGida_sanitizer_flags " " CMAKE_REQUIRED_FLAGS)
set(CMAKE_REQUIRED_LINK_OPTIONS "${ImGida_sanitizers}")
check_cxx_source_compiles("int main() { return 0; }" IMGIDA_HAS_ASAN_UBSAN)
cmake_pop_check_state()
if(NOT IMGIDA_HAS_ASAN_UBSAN)
    message(FATAL_ERROR
        "Cannot compile and link with ASan and UBSan. Check the compiler and sanitizer runtimes."
    )
endif()

set(ImGida_instrumented_targets ImGida)
if(IMGIDA_BUILD_TESTS)
    list(APPEND ImGida_instrumented_targets ImGidaInteractionTests)
endif()
if(IMGIDA_BUILD_GALLERY)
    list(APPEND ImGida_instrumented_targets ImGidaGallery ${ImGida_bundled_imgui})
endif()
foreach(target IN LISTS ImGida_instrumented_targets)
    target_compile_options(${target} PRIVATE ${ImGida_sanitizer_flags})
endforeach()

# ImGida is a static archive. Each executable using it needs the runtimes at final link.
target_link_options(ImGida INTERFACE "$<BUILD_INTERFACE:${ImGida_sanitizers}>")
