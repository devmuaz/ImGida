#!/usr/bin/env bash
set -euo pipefail

workspace="${GITHUB_WORKSPACE:-$PWD}"
# Pass Windows workspace paths to CMake with forward slashes.
workspace="${workspace//\\//}"
version_ref="${IMGIDA_VERSION_REF:-}"
mode="${1:-}"

case "$mode" in
  installed)
    prefix="$workspace/build/install"
    cmake --install build/ci --config Release --prefix "$prefix"
    options=(-DCMAKE_PREFIX_PATH="$prefix")
    ;;
  from-source)
    options=(
      -DFETCHCONTENT_SOURCE_DIR_IMGIDA="$workspace"
      -DIMGIDA_VERSION_OVERRIDE="$version_ref"
    )
    ;;
  *)
    echo "Usage: $0 installed|from-source" >&2
    exit 2
    ;;
esac

build_dir="build/$mode"
cmake -S tests/consumer -B "$build_dir" \
  -DCMAKE_BUILD_TYPE=Release \
  -DIMGUI_SOURCE_DIR="$workspace/build/ci/_deps/imgida_imgui-src" \
  -DEXPECTED_TAG="$version_ref" \
  "${options[@]}"
cmake --build "$build_dir" --config Release --parallel 4
ctest --test-dir "$build_dir" -C Release --output-on-failure --no-tests=error
