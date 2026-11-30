import hashlib
from datetime import datetime, timezone
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

import generate


class GenerateTests(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory(prefix="xcpc-test-")
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name).resolve() / "test notebook"
        self.code = self.root / "code"
        self.code.mkdir(parents=True)

    def source(self, name, content=b""):
        path = self.code / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(content)
        return path

    def index(self):
        return generate.generate(self.root).read_text(encoding="utf-8")

    def staged(self, source):
        relative = source.relative_to(self.code).as_posix()
        digest = hashlib.sha256(relative.encode("utf-8")).hexdigest()
        return self.root / "build" / "snippets" / (digest + source.suffix.lower())

    def test_nested_headings_degrade_with_parent_context(self):
        self.source("01-第一层/2-第二层/3-第三层/4-第四层/5-第五层/6-第六层/7-片段.hpp")
        headings = re.findall(r"\\NotebookHeading\{(\w+)\}\{(.*?)\}", self.index())
        self.assertEqual(headings, [
            ("section", "第一层"),
            ("subsection", "第二层"),
            ("subsubsection", "第三层"),
            ("paragraph", "第四层"),
            ("subparagraph", "第五层"),
            ("subparagraph", "第五层 / 第六层"),
            ("subparagraph", "第五层 / 第六层 / 片段"),
        ])

    def test_natural_mixed_sort_and_anchored_prefix(self):
        self.source("10-第十/01-片段.hpp")
        self.source("2-第二.hpp")
        self.source("1-第一/2-prefix-name.cpp")
        self.source("1-第一/sort-10.cpp")
        self.source("1-第一/sort-2.cpp")
        self.source("1-第一/scan-01.cpp")
        index = self.index()
        headings = re.findall(r"\\NotebookHeading\{\w+\}\{(.*?)\}", index)
        self.assertEqual(headings, [
            "第一", "prefix-name", "scan-01", "sort-2", "sort-10", "第二", "第十", "片段",
        ])

    def test_special_paths_escape_titles_and_use_safe_external_paths(self):
        source = self.source("04-树_论 & #/01-区 间%{}^~$.HPP", b"case 0:\n")
        index = self.index()
        self.assertIn(r"\NotebookHeading{section}{树\_论 \& \#}", index)
        self.assertIn(r"区 间\%\{\}\textasciicircum{}\textasciitilde{}\$", index)
        self.assertIn(r"斜杠\textbackslash{}", generate.heading(("斜杠\\",)))
        path = self.staged(source).relative_to(self.root).as_posix()
        self.assertIn(r"\lstinputlisting[language={C++}]{" + path + "}", index)
        self.assertNotIn("case 0:", index)
        self.assertEqual(self.staged(source).read_bytes(), source.read_bytes())

    def test_hidden_temporary_unsupported_and_empty_directories_are_ignored(self):
        (self.code / "完全空目录").mkdir()
        for name in (
            "保留空目录/.gitkeep", ".隐藏目录/片段.cpp", "目录/.隐藏.cpp",
            "目录/~$编辑器.cpp", "目录/#交换.cpp#", "目录/备份.hpp~",
            "目录/中途.tmp.hpp", "目录/交换.swp", "目录/image.png",
        ):
            self.source(name)
        tests = self.root / "tests"
        tests.mkdir()
        (tests / "independent.cpp").touch()
        index = self.index()
        self.assertNotIn(r"\NotebookHeading", index)
        self.assertIn("当前尚无模板", index)

    def test_zero_byte_source_has_a_heading_without_a_listing(self):
        self.source("01-待填写.hpp")
        index = self.index()
        self.assertIn(r"\NotebookHeading{section}{待填写}", index)
        self.assertNotIn(r"\lstinputlisting", index)

    def test_all_source_types_use_external_imports_and_preserve_bytes(self):
        contents = {
            "a.hpp": "    // 中文注释  保留空格\r\n\tif (enabled) {\r\n",
            "b.h": "#define VALUE 1\n",
            "c.inc": "    case 1:\n",
            "d.cpp": "    for (auto value : values)\n",
            "e.c": "int value;\n",
            "f.py": "    print('中文')\n",
            "g.sh": "echo '中文'\n",
            "h.txt": "    纯文本  % & { }\n",
            "i.tex": r"\[x^2+y^2=r^2\]",
        }
        sources = [self.source(name, content.encode("utf-8")) for name, content in contents.items()]
        index = self.index()
        for language, count in (("C++", 4), ("C", 1), ("Python", 1), ("bash", 1)):
            self.assertEqual(index.count(r"\lstinputlisting[language={" + language + "}]"), count)
        self.assertRegex(index, r"\\NotebookText\{build/snippets/[0-9a-f]+\.txt\}")
        self.assertRegex(index, r"\\input\{build/snippets/[0-9a-f]+\.tex\}")
        for source in sources:
            self.assertEqual(source.read_bytes(), contents[source.name].encode("utf-8"))
            self.assertEqual(self.staged(source).read_bytes(), source.read_bytes())

    def test_section_notes_come_first_without_own_heading(self):
        root = self.source("00-说明.tex", b"root note")
        note = self.source("2-章节/00-说明.tex", b"section note")
        self.source("2-章节/0-通常说明.tex", br"\emph{body}")
        self.source("2-章节/1-片段.inc")
        index = self.index()
        self.assertLess(index.index(self.staged(root).name), index.index("{章节}"))
        self.assertLess(index.index("{章节}"), index.index(self.staged(note).name))
        self.assertLess(index.index(self.staged(note).name), index.index("{通常说明}"))
        self.assertNotIn("{说明}", index)

    def test_unchanged_runs_are_deterministic(self):
        self.source("2-一组/10-片段.txt", b"hello")
        self.source("2-一组/2-片段.txt", b"world")
        self.source("另一组/公式.tex", br"\(x\)")
        index = generate.generate(self.root)
        first = index.read_bytes()
        stamp = index.stat().st_mtime_ns
        self.assertEqual(self.index(), first.decode("utf-8"))
        self.assertEqual(index.stat().st_mtime_ns, stamp)
        shutil.rmtree(index.parent)
        self.assertEqual(generate.generate(self.root).read_bytes(), first)

    def test_build_id_tracks_source_bytes_and_layout_without_git(self):
        source = self.source("01-片段.hpp", b"first")
        config = self.root / "config.tex"
        config.write_bytes(b"layout")
        path = self.root / "build/version.tex"
        with patch.object(generate, "git_commit", return_value=""):
            index = self.index()
            first = path.read_bytes()
            self.assertRegex(first, rb"\\NotebookVersion\}\{[0-9a-f]{12}\}")
            self.assertIn(rb"\NotebookCommit}{}", first)
            self.index()
            self.assertEqual(path.read_bytes(), first)
            source.write_bytes(b"other")
            self.assertEqual(self.index(), index)
            second = path.read_bytes()
            self.assertNotEqual(second, first)
            config.write_bytes(b"layout update")
            self.index()
            self.assertNotEqual(path.read_bytes(), second)

    def test_git_commit_is_recorded_without_changing_the_build_id(self):
        self.source("source.hpp", b"example")
        path = self.root / "build/version.tex"
        with patch.object(generate, "git_commit", return_value="0123456789ab"):
            self.index()
        first = path.read_text(encoding="ascii").splitlines()
        with patch.object(generate, "git_commit", return_value="abcdef012345"):
            self.index()
        second = path.read_text(encoding="ascii").splitlines()
        self.assertEqual(first[1], second[1])
        self.assertIn(r"\NotebookCommit}{0123456789ab}", first[2])
        self.assertIn(r"\NotebookCommit}{abcdef012345}", second[2])

    def test_build_date_uses_utc_plus_eight_without_changing_the_id(self):
        self.source("source.hpp", b"example")
        path = self.root / "build/version.tex"
        before = datetime(2026, 11, 30, 15, 59, tzinfo=timezone.utc)
        after = datetime(2026, 11, 30, 16, 0, tzinfo=timezone.utc)
        with patch.object(generate, "datetime") as clock:
            clock.now.side_effect = [before.astimezone(generate.BUILD_TIMEZONE),
                                     after.astimezone(generate.BUILD_TIMEZONE)]
            self.index()
            first = path.read_text(encoding="ascii").splitlines()
            self.index()
            second = path.read_text(encoding="ascii").splitlines()
            clock.now.assert_called_with(generate.BUILD_TIMEZONE)
        self.assertEqual(first[1], second[1])
        self.assertIn(r"\newcommand{\NotebookDate}{2026-11-30}", first)
        self.assertIn(r"\newcommand{\NotebookDate}{2026-12-01}", second)

    def test_added_moved_deleted_and_edited_sources_are_reflected(self):
        original = self.source("A/old.cpp", b"first")
        initial = self.index()
        old_copy = self.staged(original)
        added = self.source("C/new.inc", b"second")
        self.assertNotEqual(initial, self.index())
        moved = self.code / "B" / "moved.cpp"
        moved.parent.mkdir()
        original.rename(moved)
        added.unlink()
        updated = self.index()
        self.assertIn("{B}", updated)
        self.assertIn("{moved}", updated)
        self.assertNotIn("{A}", updated)
        self.assertNotIn("{C}", updated)
        self.assertFalse(old_copy.exists())
        self.assertFalse(self.staged(added).exists())
        moved.write_bytes(b"edited")
        self.assertEqual(self.index(), updated)
        self.assertEqual(self.staged(moved).read_bytes(), b"edited")

    def test_watch_snapshot_changes_only_for_notebook_inputs(self):
        for source in ("main.tex", "config.tex"):
            (self.root / source).touch()
        before = generate.snapshot(self.root)
        self.index()
        self.assertEqual(generate.snapshot(self.root), before)
        self.source("source.cpp", b"example")
        self.assertNotEqual(generate.snapshot(self.root), before)

    def test_cli_resolves_its_root_and_clean_preserves_sources(self):
        script = self.root / "generate.py"
        shutil.copyfile(generate.__file__, script)
        source = self.source("片段.inc", b"break;")
        for args in ([], ["--clean"]):
            result = subprocess.run(
                [sys.executable, str(script), *args], cwd=self.root.parent, capture_output=True,
            )
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual((self.root / "build/contents.tex").is_file(), not args)
        self.assertEqual(source.read_bytes(), b"break;")

    def test_invalid_utf8_names_the_source_and_exits_nonzero(self):
        script = self.root / "generate.py"
        shutil.copyfile(generate.__file__, script)
        self.source("invalid.hpp", b"\xff")
        result = subprocess.run(
            [sys.executable, str(script)], cwd=self.root.parent,
            capture_output=True, env={**os.environ, "PYTHONIOENCODING": "utf-8"},
        )
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("文件须使用 UTF-8 编码", result.stderr.decode("utf-8"))
        self.assertIn("invalid.hpp", result.stderr.decode("utf-8"))

    def test_missing_tex_tools_fail_fast_for_build_and_watch(self):
        script = self.root / "generate.py"
        shutil.copyfile(generate.__file__, script)
        for mode in ("--build", "--watch"):
            with self.subTest(mode=mode):
                result = subprocess.run(
                    [sys.executable, str(script), mode], cwd=self.root.parent,
                    capture_output=True, timeout=5,
                    env={**os.environ, "PATH": "", "PYTHONIOENCODING": "utf-8"},
                )
                self.assertNotEqual(result.returncode, 0)
                self.assertIn("找不到 latexmk", result.stderr.decode("utf-8"))


if __name__ == "__main__":
    unittest.main()
