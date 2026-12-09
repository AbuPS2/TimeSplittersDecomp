"""Unit test of the code word count of tools/split.py: python3 -I tools/test_split.py"""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from split import code_words, vu_words  # noqa: E402


class CodeWords(unittest.TestCase):
    def test_counts_code_words_by_section(self):
        lines = ["glabel:", "\taddiu\t$sp,$sp,-16", "\t.word\t0x4a0003bc", "\t.word\t0x000002ff", "\tjr\t$ra"]
        linemap = {2: (".text", 0x100), 3: (".text", 0x104), 4: (".vutext", 0x0), 5: (".text", 0x108)}
        self.assertEqual(code_words(lines, linemap), {".text": 1, ".vutext": 1})

    def test_data_words_are_not_counted(self):
        lines = ["\t.word\t0x00000001, 0x00000002", "\tnop"]
        linemap = {2: (".text", 0x0)}
        self.assertEqual(code_words(lines, linemap), {})

    def test_no_word_gives_zero(self):
        self.assertEqual(sum(code_words(["\tnop"], {1: (".text", 0)}).values()), 0)


class VuWords(unittest.TestCase):
    def test_counts_every_word_of_vutext_alone(self):
        pieces = [(".text", ".text", 0x0, 0x40), (".vutext", ".vutext", 0x0, 0x20),
                  (".vutext.p1", ".vutext", 0x0, 0x8), (".data", ".data", 0x0, 0x10)]
        self.assertEqual(vu_words(pieces), 10)


if __name__ == "__main__":
    unittest.main()
