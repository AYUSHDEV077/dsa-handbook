"""MkDocs hook: resolve book citation links.

Docs write citations as   [CLRS Ch. 12 §12.3, p. 294]({{CLRS_URL}}#page=315)
and this hook rewrites ``{{CLRS_URL}}`` per page:

1. If the PDF named by ``base_url`` in books.json exists (e.g. ``local-books/CLRS.pdf``),
   it is copied into the built site and the link becomes a relative path to it, keeping
   ``#page=N`` so the browser's PDF viewer opens on the exact page (``mkdocs serve`` too).
2. Else, if ``public_url`` is set in books.json, that URL is used (with ``#page=N``).
3. Else (e.g. on GitHub Pages, where ``local-books/`` is git-ignored) the link points to
   the book's entry on the Sources page, so nothing on the public site is a broken link.

Placeholders inside inline code and fenced code blocks are left untouched.
Unknown book IDs and out-of-range page numbers are reported as warnings, which fail
``mkdocs build --strict``.
"""
from __future__ import annotations

import json
import logging
import os
import posixpath
import re

from mkdocs.structure.files import File

log = logging.getLogger("mkdocs.hooks.books")

PLACEHOLDER = re.compile(r"\{\{\s*([A-Z][A-Z0-9_]*)_URL\s*\}\}(#page=(\d+))?")
INLINE_CODE = re.compile(r"(`+)(.+?)\1")
FENCE = re.compile(r"^\s*(`{3,}|~{3,})")

_books: dict[str, dict] = {}


def _is_url(s: str) -> bool:
    return bool(re.match(r"^[a-zA-Z][a-zA-Z0-9+.-]*://", s))


def on_config(config, **kwargs):
    root = os.path.dirname(os.path.abspath(config.config_file_path))
    with open(os.path.join(root, "books.json"), encoding="utf-8") as fh:
        data = json.load(fh)
    _books.clear()
    found = []
    for book in data["books"]:
        base = book.get("base_url") or ""
        abs_path = os.path.join(root, base) if base and not _is_url(base) else None
        book["_local"] = bool(abs_path and os.path.isfile(abs_path))
        book["_abs"] = abs_path
        _books[book["id"]] = book
        if book["_local"]:
            found.append(book["id"])
    missing = [b for b in _books if b not in found]
    log.info("books: local PDFs found for %s", ", ".join(found) or "none")
    if missing:
        log.info("books: no local PDF for %s (links fall back to public_url or the Sources page)",
                 ", ".join(missing))
    return config


def on_files(files, config, **kwargs):
    for book in _books.values():
        if book["_local"]:
            files.append(File.generated(config, book["base_url"], abs_src_path=book["_abs"]))
    return files


def _target(book_id: str, page: str | None, src_uri: str) -> str:
    here = posixpath.dirname(src_uri) or "."
    book = _books.get(book_id)
    if book is None:
        log.warning("books: unknown book id '%s' in %s", book_id, src_uri)
        return posixpath.relpath("sources.md", here)
    if page is not None:
        n = int(page)
        if not 1 <= n <= int(book.get("pdf_pages", 10**9)):
            log.warning("books: %s#page=%s in %s is outside the PDF (1–%s)",
                        book_id, page, src_uri, book.get("pdf_pages"))
    frag = f"#page={page}" if page is not None else ""
    if book["_local"]:
        return posixpath.relpath(book["base_url"], here) + frag
    if book.get("public_url"):
        return book["public_url"] + frag
    return posixpath.relpath("sources.md", here) + f"#book-{book_id.lower()}"


def _sub_text(text: str, src_uri: str) -> str:
    def repl(m: re.Match) -> str:
        return _target(m.group(1), m.group(3), src_uri)

    out, pos = [], 0
    for m in INLINE_CODE.finditer(text):          # keep `inline code` verbatim
        out.append(PLACEHOLDER.sub(repl, text[pos:m.start()]))
        out.append(m.group(0))
        pos = m.end()
    out.append(PLACEHOLDER.sub(repl, text[pos:]))
    return "".join(out)


def on_page_markdown(markdown, page, config, files, **kwargs):
    if "_URL" not in markdown:
        return markdown
    src_uri = page.file.src_uri
    lines, buf, fence = [], [], None
    for line in markdown.splitlines(keepends=True):
        m = FENCE.match(line)
        if fence is None and m:
            lines.append(_sub_text("".join(buf), src_uri)); buf = []
            fence = m.group(1)[0] * len(m.group(1))
            lines.append(line)
        elif fence is not None:
            lines.append(line)
            if line.strip().startswith(fence) and line.strip().strip(fence[0]) == "":
                fence = None
        else:
            buf.append(line)
    lines.append(_sub_text("".join(buf), src_uri))
    return "".join(lines)
