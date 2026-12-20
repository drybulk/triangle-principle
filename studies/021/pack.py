"""Offline page, optional target path."""

from pathlib import Path
import sys

here = Path(__file__).resolve().parent
text = (here / "listen.html").read_text(encoding="utf8")
tag = '<script src="listen.js"></script>'
assert text.count(tag) == 1
out = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("Triangle-21.html")
out.write_text(
    text.replace(
        tag, "<script>" + (here / "listen.js").read_text(encoding="utf8") + "</script>"
    ),
    encoding="utf8",
)
