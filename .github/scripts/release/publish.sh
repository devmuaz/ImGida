#!/usr/bin/env bash
set -euo pipefail

if [[ -z "$NOTES" ]]; then
  echo "::error::Release notes are empty."
  exit 1
fi

current=$(gh api "repos/$GITHUB_REPOSITORY/commits/tags/$GITHUB_REF_NAME" --jq .sha)
if [[ -z "$TESTED_COMMIT" || "$current" != "$TESTED_COMMIT" ]]; then
  echo "::error::The release tag no longer points to the tested commit."
  exit 1
fi

args=(release create "$GITHUB_REF_NAME" "$SOURCE_DIR.tar.gz" --repo "$GITHUB_REPOSITORY")
if [[ "$GITHUB_REF_NAME" == *-* ]]; then
  args+=(--prerelease --latest=false)
fi

gh "${args[@]}" --verify-tag --title "ImGida $GITHUB_REF_NAME" --notes "$NOTES"
