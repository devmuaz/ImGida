#!/usr/bin/env bash
set -euo pipefail

# Stamp the tag so CMake can resolve the version without Git history.
printf '%s\n' "$GITHUB_REF_NAME" > "$SOURCE_DIR/cmake/ArchiveVersion.txt"
tar --exclude=.git -czf "$SOURCE_DIR.tar.gz" "$SOURCE_DIR"
