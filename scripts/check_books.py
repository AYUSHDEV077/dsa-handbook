#!/usr/bin/env python3
"""Check that every book PDF is in local-books/ and is the edition the page map expects.

The page offsets in books.json were measured on specific PDF files. A different scan or
edition with a different page count would make every #page=N link land on the wrong page,
so this compares the page count of each local PDF with books.json (needs `pip install pypdf`;
without it only existence is checked).

    python scripts/check_books.py
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def page_count(path: Path):
    try:
        from pypdf import PdfReader
    except ImportError:
        return None
    try:
        return len(PdfReader(str(path)).pages)
    except Exception as exc:  # corrupt or encrypted file
        return f"unreadable ({exc.__class__.__name__})"


def main() -> int:
    books = json.loads((ROOT / "books.json").read_text(encoding="utf-8"))["books"]
    problems = 0
    print(f"{'ID':6} {'file':24} {'status'}")
    for b in books:
        path = ROOT / b["base_url"]
        if not path.is_file():
            print(f"{b['id']:6} {b['base_url']:24} MISSING  (expected: {b['title']}, {b['edition']}; "
                  f"uploaded as {b['source_file']})")
            problems += 1
            continue
        n = page_count(path)
        if n is None:
            print(f"{b['id']:6} {b['base_url']:24} present  (install pypdf to verify the page count)")
        elif n != b["pdf_pages"]:
            print(f"{b['id']:6} {b['base_url']:24} WRONG FILE? {n} pages, expected {b['pdf_pages']}")
            problems += 1
        else:
            print(f"{b['id']:6} {b['base_url']:24} ok       ({n} pages)")
    if problems:
        print(f"\n{problems} problem(s). Citation links for those books will fall back to the Sources page.")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
