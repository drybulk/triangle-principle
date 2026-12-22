"""Extract onset ticks from two frozen ASAP performances. See EXTRA.md."""
from pathlib import Path
from hashlib import sha256
import csv
import sys
import mido

SOURCES = {
    'Liszt/Sonata/Dulu07M.mid': '0f085cf187c1a889524037f7b43aa174d0ddd0087f4420b6f985650d47ef6dab',
    'Schubert/Wanderer_fantasie/Larionova05M.mid': 'c0a8a33b0a524a36df510d38900db6cf81e3b81b5e4969e65f8412fee7fdb564',
}


def extract(path, digest):
    assert sha256(path.read_bytes()).hexdigest() == digest
    midi = mido.MidiFile(path)
    assert midi.ticks_per_beat == 384 and midi.type == 1
    notes = []
    for track in midi.tracks:
        t = 0
        for event in track:
            t += event.time
            if event.type == 'set_tempo':
                assert event.tempo == 500000
            if event.type == 'note_on' and event.velocity:
                notes.append((t, event.note))
    assert len(notes) == len(set(notes))
    return sorted(notes)


if __name__ == '__main__':
    rows = []
    for source, digest in SOURCES.items():
        work = source.split('/')[0].lower()
        notes = extract(Path(sys.argv[1]) / source, digest)
        print(work, len(notes), len({t for t,p in notes}), notes[0], notes[-1])
        rows.extend((work,t,p) for t,p in notes)
    with Path(__file__).with_name('extra.csv').open('w', newline='') as f:
        writer = csv.writer(f, lineterminator='\n')
        writer.writerow(['work','t','pitch'])
        writer.writerows(rows)
