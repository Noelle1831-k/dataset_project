"""Range scans, roman-numeral labelling and interval pattern detection."""

from parser import canonical_chord
from store import MAJOR_SCALE, MINOR_SCALE, QUALITY_TENSION

ROMAN_MAJOR = ("I", "bII", "II", "bIII", "III", "IV", "bV", "V", "bVI", "VI", "bVII", "VII")
ROMAN_MINOR = ("I", "bII", "II", "III", "#III", "IV", "#IV", "V", "VI", "#VI", "VII", "#VII")
LOWER_QUALITIES = (1, 2, 5)


def chord_tension(pc, qual, key_root, mode):
    """Quality tension plus a two-point penalty for non-diatonic roots."""
    scale = MAJOR_SCALE if mode == "maj" else MINOR_SCALE
    offset = (pc - key_root) % 12
    base = QUALITY_TENSION[qual]
    if offset not in scale:
        return base + 2
    return base


def roman_numeral(pc, key_root, mode, qual):
    """Scale-degree label, lowercased for minor-flavoured qualities."""
    offset = (pc - key_root) % 12
    table = ROMAN_MAJOR if mode == "maj" else ROMAN_MINOR
    label = table[offset]
    if qual in LOWER_QUALITIES:
        return label.lower()
    return label


def chord_rows(track, lo=0, hi=None):
    """Build CHORD output rows for an inclusive index window."""
    end = track.length() - 1 if hi is None else hi
    rows = []
    index = lo
    while index <= end:
        if index < 0 or index >= track.length():
            index += 1
            continue
        pc, qual = track.chords[index]
        rows.append(
            "CHORD %d %s %s %d"
            % (
                index,
                canonical_chord((pc, qual)),
                roman_numeral(pc, track.root, track.mode, qual),
                chord_tension(pc, qual, track.root, track.mode),
            )
        )
        index += 1
    return rows


def interval_pattern(chords):
    """Most frequent two-interval window: (count, first, second)."""
    if len(chords) < 3:
        return (0, 0, 0)
    deltas = []
    for i in range(len(chords) - 1):
        deltas.append((chords[i + 1][0] - chords[i][0] + 12) % 12)
    counts = {}
    for i in range(len(deltas) - 1):
        key = (deltas[i], deltas[i + 1])
        counts[key] = counts.get(key, 0) + 1
    best = (0, 0, 0)
    for key in sorted(counts):
        tally = counts[key]
        if tally > best[0]:
            best = (tally, key[0], key[1])
    return best
