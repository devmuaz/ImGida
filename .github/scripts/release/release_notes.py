"""Preview GitHub release notes for a tag, without querying Git or publishing."""

import argparse
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
NUMBER = r"(?:0|[1-9][0-9]*)"
IDENTIFIER = rf"(?:{NUMBER}|[0-9]*[A-Za-z-][0-9A-Za-z-]*)"
TAG = re.compile(rf"v{NUMBER}\.{NUMBER}\.{NUMBER}(?:-{IDENTIFIER}(?:\.{IDENTIFIER})*)?")


def release_notes(root, tag):
    if not TAG.fullmatch(tag):
        raise ValueError(f"Invalid tag {tag!r}. Use vMAJOR.MINOR.PATCH or a prerelease such as v0.2.0-beta.1")

    # Accept both [0.1.0] and [v0.1.0](...) headings, even for a maintenance release.
    changelog = (root / "CHANGELOG.md").read_text(encoding="utf-8")
    pending = ""
    for entry in re.split(r"^##[ \t]+", changelog, flags=re.MULTILINE)[1:]:
        heading, _, body = entry.partition("\n")
        if heading.startswith((f"[{tag}]", f"[{tag[1:]}]")) and body.strip():
            return body.strip()
        if heading.strip() in ("[Unreleased]", "Unreleased"):
            pending = body.strip()

    return pending or f"See the [changelog](https://github.com/devmuaz/ImGida/blob/{tag}/CHANGELOG.md)."


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("tag", help="Release tag, such as v0.2.0")
    args = parser.parse_args()
    try:
        print(release_notes(ROOT, args.tag))
    except ValueError as error:
        parser.error(str(error))
