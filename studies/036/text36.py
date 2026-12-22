"""Convert four frozen Archē documents into separate symbol streams."""
from itertools import groupby
from pathlib import Path
import sys
import unicodedata
import urllib.request

REV = '180565f3fb042e8a27f1cc6cd21a4b8e08820585'
DOCS = ['README.md','NEWS.md','worlds/INDEX.md','worlds/2026-12-20.md']
BASE = f'https://raw.githubusercontent.com/drybulk/arche/{REV}/'

def encode(text):
    x = unicodedata.normalize('NFC', text)
    ids = {' ': 0}
    symbols = (c if '가' <= c <= '힣' else ' ' for c in x
               if '가' <= c <= '힣' or c.isspace())
    return [ids.setdefault(c,len(ids)) for c,_ in groupby(symbols)]

def main():
    lines=[]
    for name in DOCS:
        if len(sys.argv)==2:
            text=(Path(sys.argv[1])/name).read_text(encoding='utf8')
        else:
            with urllib.request.urlopen(BASE+name,timeout=30) as source:
                text=source.read().decode('utf8')
        values=encode(text)
        assert all(i!=j for i,j in zip(values,values[1:]))
        print(name,len(values),len(set(values)),values.count(0))
        lines.append(' '.join(map(str,values)))
    Path(__file__).with_name('text36.txt').write_text('\n'.join(lines)+'\n',encoding='ascii')

if __name__=='__main__':
    main()
