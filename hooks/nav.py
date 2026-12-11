"""MkDocs hook: build the sidebar from syllabus.json.

Only pages that exist on disk are listed, in syllabus order (optional ★ topics stay in
their own module), so the nav grows automatically as Phase 3 adds topic pages.
"""
from __future__ import annotations

import json
import logging
import os

log = logging.getLogger("mkdocs.hooks.nav")

FIXED = [
    {"Home": "index.md"},
    {"Using this handbook": "guide.md"},
    {"Sources & books": "sources.md"},
]


def on_config(config, **kwargs):
    root = os.path.dirname(os.path.abspath(config.config_file_path))
    docs = config.docs_dir
    with open(os.path.join(root, "syllabus.json"), encoding="utf-8") as fh:
        syllabus = json.load(fh)

    nav = [item for item in FIXED if os.path.isfile(os.path.join(docs, next(iter(item.values()))))]
    written = 0
    for mod in syllabus["modules"]:
        folder = f"{mod['id']}-{mod['slug']}"
        children = []
        if os.path.isfile(os.path.join(docs, folder, "index.md")):
            children.append(f"{folder}/index.md")
        for topic in mod["topics"]:
            rel = topic["doc"].removeprefix("docs/")
            if os.path.isfile(os.path.join(docs, rel)):
                children.append(rel)
                written += 1
        if children:
            nav.append({f"{mod['id']} · {mod['title']}": children})
    config["nav"] = nav
    log.info("nav: %d topic pages written", written)
    return config
