"""Exercise release tags, archive builds and notes without modifying Git history."""

import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / ".github/scripts/release"))
from release_notes import release_notes


class VersionTests(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name)
        (self.root / "cmake").mkdir()
        self.archive = self.root / "cmake/ArchiveVersion.txt"
        self.script = self.root / "version.cmake"
        self.script.write_text(
            "cmake_minimum_required(VERSION 3.24)\n"
            'include("${MODULE}")\n'
            'imgida_resolve_version("${CMAKE_CURRENT_SOURCE_DIR}")\n'
            'message(STATUS "${ImGida_VERSION_NUMBER} / ${ImGida_VERSION_FULL}")\n',
            encoding="utf-8",
        )

    def resolve(self, tag=""):
        return subprocess.run(
            [
                "cmake",
                f"-DMODULE={ROOT / 'cmake/Version.cmake'}",
                f"-DIMGIDA_VERSION_OVERRIDE={tag}",
                "-P",
                str(self.script),
            ],
            cwd=self.root,
            capture_output=True,
            text=True,
        )

    def test_versions(self):
        self.archive.write_text("$Format:%(describe:tags)$", encoding="utf-8")
        self.assertIn("0.1.0 / 0.1.0", self.resolve().stdout)
        self.archive.write_text("v2.3.1-beta.2\n", encoding="utf-8")
        self.assertIn("2.3.1 / 2.3.1-beta.2", self.resolve().stdout)
        self.assertIn("4.5.6 / 4.5.6", self.resolve("v4.5.6").stdout)
        self.assertIn("1.2.3 / 1.2.3-rc.1", self.resolve("1.2.3-rc.1").stdout)

    def test_invalid_versions(self):
        for tag in (
            "v1.0",
            "v01.0.0",
            "v1.0.0-rc.01",
            "v1.0.0-rc..1",
            "v1.0.0/other",
            "v1.0.0-",
        ):
            with self.subTest(tag=tag):
                self.assertNotEqual(self.resolve(tag).returncode, 0)
                with self.assertRaises(ValueError):
                    release_notes(self.root, tag)

    def test_release_notes(self):
        changelog = self.root / "CHANGELOG.md"
        changelog.write_text(
            "## [Unreleased]\nPending\n## [v1.2.1](url)\nNew\n## [1.2.0]\nOlder\n",
            encoding="utf-8",
        )
        self.assertEqual(release_notes(self.root, "v1.2.1"), "New")
        self.assertEqual(release_notes(self.root, "v1.2.0"), "Older")
        self.assertEqual(release_notes(self.root, "v1.2.2-rc.1"), "Pending")
        changelog.write_text("## [Unreleased]\n", encoding="utf-8")
        self.assertIn("/v1.2.2/CHANGELOG.md", release_notes(self.root, "v1.2.2"))


if __name__ == "__main__":
    unittest.main()
