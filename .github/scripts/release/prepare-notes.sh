#!/usr/bin/env bash
set -euo pipefail

notes=$(python3 .github/scripts/release/release_notes.py "$GITHUB_REF_NAME")

# Keep multiline Markdown intact when passing notes to the publish job.
delimiter=$(openssl rand -hex 16)
printf 'notes<<%s\n%s\n%s\n' "$delimiter" "$notes" "$delimiter" >> "$GITHUB_OUTPUT"
