#!/usr/bin/env bash
set -euo pipefail

case "$RUNNER_OS" in
  Linux)
    sudo apt-get update
    sudo apt-get install -y \
      libgl1-mesa-dev xorg-dev libwayland-dev libxkbcommon-dev wayland-protocols

    python3 -m venv "$RUNNER_TEMP/format"
    "$RUNNER_TEMP/format/bin/pip" install clang-format==23.1.8
    echo "$RUNNER_TEMP/format/bin" >> "$GITHUB_PATH"
    ;;
  macOS)
    # The runner already has the required tools.
    ;;
  Windows)
    echo 'CL=/utf-8' >> "$GITHUB_ENV"
    ;;
  *)
    echo "Unsupported runner: $RUNNER_OS" >&2
    exit 1
    ;;
esac
