#!/usr/bin/env python3
"""
Syncs the canonical MacMaster::Tokens block from design/tokens.hpp into every
.wh.cpp mod file between:
  // BEGIN MAC_MASTER_TOKENS
  ...
  // END MAC_MASTER_TOKENS
Ensuring single-file Windhawk compilation without external relative includes.
"""

from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parent.parent
TOKENS_PATH = ROOT / "design" / "tokens.hpp"
MODS = [
    ROOT / "mods" / "mac-os-unified.wh.cpp",
    ROOT / "mods" / "mac-os-genie.wh.cpp",
]

START_MARKER = "// BEGIN MAC_MASTER_TOKENS"
END_MARKER = "// END MAC_MASTER_TOKENS"


def extract_block(text: str, path: Path) -> str:
    s = text.find(START_MARKER)
    e = text.find(END_MARKER)
    if s == -1 or e == -1 or e < s:
        raise ValueError(f"Token markers missing or invalid in {path}")
    return text[s : e + len(END_MARKER)]


def main() -> int:
    token_src = TOKENS_PATH.read_text(encoding="utf-8")
    canonical = extract_block(token_src, TOKENS_PATH)

    check_only = "--check" in sys.argv
    dirty = False

    for mod_path in MODS:
        if not mod_path.exists():
            continue
        mod_src = mod_path.read_text(encoding="utf-8")
        if START_MARKER not in mod_src:
            continue
        existing = extract_block(mod_src, mod_path)
        if existing != canonical:
            if check_only:
                print(f"OUT OF SYNC: {mod_path.relative_to(ROOT)}")
                dirty = True
            else:
                updated = mod_src.replace(existing, canonical, 1)
                mod_path.write_text(updated, encoding="utf-8")
                print(f"SYNCED: {mod_path.relative_to(ROOT)}")
        else:
            print(f"UP TO DATE: {mod_path.relative_to(ROOT)}")

    return 1 if dirty else 0


if __name__ == "__main__":
    raise SystemExit(main())
