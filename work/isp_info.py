"""Collect symbol/string/load-command/function-start inventories from extracted Mach-O dylibs."""
import subprocess
import sys
from pathlib import Path

IPSW = Path(__file__).parent / "ipsw.exe"
OUT = Path(__file__).parent / "analysis"
OUT.mkdir(exist_ok=True)

FLAGS = {
    "header": ["--header"],
    "loads": ["--loads"],
    "symbols": ["--symbols", "--demangle"],
    "strings": ["--strings"],
    "starts": ["--starts"],
}

for macho in sys.argv[1:]:
    p = Path(macho)
    tag = f"{p.parent.name}_{p.stem}"
    for kind, flags in FLAGS.items():
        cmd = [str(IPSW), "macho", "info", str(p.resolve()), *flags, "--no-color"]
        r = subprocess.run(cmd, capture_output=True, text=True, errors="replace")
        text = r.stdout + ("\n[STDERR]\n" + r.stderr if r.stderr else "")
        dest = OUT / f"{tag}.{kind}.txt"
        dest.write_text(text, encoding="utf-8")
        print(f"{dest.name}: {len(text.splitlines())} lines, rc={r.returncode}")
