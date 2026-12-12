"""Regression checks for partial C matches in the progress report."""
import json
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
from report import DATA, report_version  # noqa: E402


class PartialCMatches(unittest.TestCase):
    def test_condition_call_leaves_assembly_stub_unmatched(self):
        with tempfile.TemporaryDirectory(dir=Path(__file__).resolve().parents[1]) as scratch:
            root = Path(scratch)
            version = "us-2.0"
            version_dir = root / "versions" / version
            version_dir.mkdir(parents=True)
            (version_dir / "units.tsv").write_text(
                "path\tobject\tname\tsection\tstart\tend\n"
                "stats.c\t0\tstats\t.text\t100\t130\n"
            )
            (version_dir / "symbol_addrs.txt").write_text(
                "StatsGetMax = 0x100; // type:func size:0x20\n"
                "StatsGet = 0x120; // type:func size:0x10\n"
            )
            (root / "src").mkdir()
            (root / "src" / "stats.c").write_text(r'''
float StatsGet(int stat, int player);
int StatsGetMax(int stat, int player) {
    if (StatsGet(stat, player) > 0.0f) {
        return player;
    }
    return -1;
}
__asm__(".include \"asm/fn/StatsGet.s\"");
'''.lstrip())
            rom = root / "program"
            rom.touch()
            sections = {name: SimpleNamespace(offset=0, size=0) for name in DATA}
            sections[".text"] = SimpleNamespace(addr=0x100, offset=0x80, size=0x30)
            elf = SimpleNamespace(data=bytes(0x100), phnum=1, entry=0x100,
                                  shnum=len(sections), by_name=sections)
            cfg = {"version": {version: {"disc_id": "TEST_000.00", "region": "US"}}}

            with patch("report.find_rom", return_value=rom), patch("report.Elf", return_value=elf):
                cart = report_version(root, cfg, version)

            self.assertEqual(cart["functions"], {"matched": 1, "asm": 0, "total": 2})
            self.assertEqual(cart["code"], {"matched": 0x20, "asm": 0, "total": 0x30})
            function_map = json.loads((root / "docs" / f"map-{version}.json").read_text())
            self.assertEqual(function_map["fns"], [
                ["StatsGetMax", 0x80, 0x20, 100.0, "src/stats.c", 2],
                ["StatsGet", 0xA0, 0x10, 0.0, None, None],
            ])


if __name__ == "__main__":
    unittest.main()
