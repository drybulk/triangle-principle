"""Produce a standalone offline HTML player. No web server required."""
from pathlib import Path
import sys

source = Path(__file__).resolve().parent
html = (source / 'index.html').read_text(encoding='utf8')
for name in ['trace.js','trace53.js']:
    tag = f'<script src="{name}"></script>'
    assert html.count(tag) == 1
    html = html.replace(tag, '<script>' + (source/name).read_text(encoding='utf8') + '</script>')
target = Path(sys.argv[1]) if len(sys.argv)>1 else Path('Triangle-Studio.html')
target.write_text(html, encoding='utf8')
print(target.resolve())
