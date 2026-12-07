"""Create, append, replace and delete state transitions with undo recording."""

from parser import MODES, canonical_chord, parse_chord, parse_int, parse_note, valid_id
from store import MAX_CHORDS, MAX_TRACKS, Track


def _parse_chords(tokens):
    """All-or-nothing chord parsing; returns None when any token is invalid."""
    chords = []
    for token in tokens:
        chord = parse_chord(token)
        if chord is None:
            return None
        chords.append(chord)
    return chords


def execute_load(store, hist, args):
    """Validate and upsert a complete track definition."""
    if len(args) < 5:
        return ["ERR ARG"]
    tid = args[0]
    if not valid_id(tid):
        return ["ERR ID"]
    key_root = parse_note(args[1])
    if key_root < 0:
        return ["ERR KEY"]
    mode = args[2]
    if mode not in MODES:
        return ["ERR KEY"]
    tempo = parse_int(args[3])
    if tempo is None:
        return ["ERR ARG"]
    if tempo < 40 or tempo > 240:
        return ["ERR TEMPO"]
    chords = _parse_chords(args[4:])
    if chords is None:
        return ["ERR CHORD"]
    if len(chords) > MAX_CHORDS:
        return ["ERR CAPACITY"]
    existing = store.get(tid)
    if existing is None and store.count() >= MAX_TRACKS:
        return ["ERR CAPACITY"]
    hist.record(tid, existing.clone() if existing is not None else None)
    track = Track(tid, key_root, mode, tempo, chords)
    store.put(track)
    return ["OK LOAD %s %d" % (tid, track.length())]


def execute_append(store, hist, args):
    """Extend a track's progression within the 24-chord capacity."""
    if len(args) < 2:
        return ["ERR ARG"]
    tid = args[0]
    if not valid_id(tid):
        return ["ERR ID"]
    track = store.get(tid)
    if track is None:
        return ["ERR ID"]
    chords = _parse_chords(args[1:])
    if chords is None:
        return ["ERR CHORD"]
    if track.length() + len(chords) > MAX_CHORDS:
        return ["ERR CAPACITY"]
    hist.record(tid, track.clone())
    track.chords.extend(chords)
    return ["OK APPEND %s %d" % (tid, track.length())]


def execute_set(store, hist, args):
    """Replace one chord by 0-based index."""
    if len(args) < 3:
        return ["ERR ARG"]
    tid = args[0]
    if not valid_id(tid):
        return ["ERR ID"]
    index = parse_int(args[1])
    if index is None:
        return ["ERR ARG"]
    track = store.get(tid)
    if track is None:
        return ["ERR ID"]
    if index < 0 or index >= track.length():
        return ["ERR RANGE"]
    chord = parse_chord(args[2])
    if chord is None:
        return ["ERR CHORD"]
    hist.record(tid, track.clone())
    track.chords[index] = chord
    return ["OK SET %s %d %s" % (tid, index, canonical_chord(chord))]


def execute_del(store, hist, args):
    """Delete an inclusive index range, never emptying the progression."""
    if len(args) < 3:
        return ["ERR ARG"]
    tid = args[0]
    if not valid_id(tid):
        return ["ERR ID"]
    lo = parse_int(args[1])
    hi = parse_int(args[2])
    if lo is None or hi is None:
        return ["ERR ARG"]
    track = store.get(tid)
    if track is None:
        return ["ERR ID"]
    if lo < 0 or lo > hi or hi >= track.length():
        return ["ERR RANGE"]
    remaining = track.length() - (hi - lo + 1)
    if remaining < 1:
        return ["ERR EMPTY"]
    hist.record(tid, track.clone())
    del track.chords[lo : hi + 1]
    return ["OK DEL %s %d %d" % (tid, hi - lo + 1, track.length())]
