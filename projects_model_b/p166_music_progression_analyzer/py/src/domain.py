"""Chord entities, note decoding and harmonic metric invariants."""
from dataclasses import dataclass

from lexer import EngineError

NOTES = {
    "C": 0, "C#": 1, "DB": 1, "D": 2, "D#": 3, "EB": 3,
    "E": 4, "F": 5, "F#": 6, "GB": 6, "G": 7, "G#": 8,
    "AB": 8, "A": 9, "A#": 10, "BB": 10, "B": 11,
}
QUALITIES = {
    "maj": (0, 0), "min": (1, 1), "7": (2, 2), "maj7": (3, 2),
    "min7": (4, 2), "dim": (5, 4), "aug": (6, 5),
}
MOVEMENT = (0, 4, 3, 1, 2, 1, 4, 0, 3, 1, 2, 4)
QUALITY_ORDER = ("maj", "min", "dim", "aug", "7", "maj7", "min7")


@dataclass(frozen=True)
class Chord:
    root: str
    pitch: int
    quality: str


@dataclass(frozen=True)
class Track:
    ident: str
    key: str
    mode: str
    chords: tuple
    tension: int
    complexity: int
    density: int

    @property
    def length(self):
        return len(self.chords)


def note_name(raw):
    """Canonicalize a note spelling and return (name, pitch class)."""
    if len(raw) not in (1, 2) or raw[0].upper() not in "ABCDEFG":
        raise EngineError("BAD_ARG")
    name = raw[0].upper()
    if len(raw) == 2:
        if raw[1] not in "#b":
            raise EngineError("BAD_ARG")
        name += raw[1]
    pitch = NOTES.get(name.upper())
    if pitch is None:
        raise EngineError("BAD_ARG")
    return name, pitch


def chord_text(chord):
    """Render a chord in canonical form."""
    return chord.root + ":" + chord.quality


def progression_text(chords):
    """Render a chord list with comma separators."""
    return ",".join(chord_text(item) for item in chords)


def parse_chords(raw):
    """Validate and decode 1..16 chord symbols."""
    pieces = raw.split(",")
    if len(pieces) < 1 or len(pieces) > 16 or any(not p for p in pieces):
        raise EngineError("BAD_ARG")
    chords = []
    for piece in pieces:
        if piece.count(":") > 1:
            raise EngineError("BAD_ARG")
        if ":" in piece:
            root_text, quality = piece.split(":", 1)
        else:
            root_text, quality = piece, "maj"
        root, pitch = note_name(root_text)
        if quality not in QUALITIES:
            raise EngineError("BAD_ARG")
        chords.append(Chord(root, pitch, quality))
    return tuple(chords)


def build_track(ident, key_raw, mode, chords):
    """Build an immutable track and derive all harmonic scores."""
    if not valid_id(ident):
        raise EngineError("BAD_ARG")
    key, _ = note_name(key_raw)
    if mode not in ("major", "minor"):
        raise EngineError("BAD_ARG")
    total = 0
    for chord in chords:
        total += QUALITIES[chord.quality][1]
    for index in range(1, len(chords)):
        interval = (chords[index].pitch - chords[index - 1].pitch) % 12
        total += MOVEMENT[interval]
    length = len(chords)
    complexity = min(10000, total * 1000 // length)
    distinct = len({chord.pitch for chord in chords})
    density = distinct * 10000 // length
    return Track(ident, key, mode, chords, total, complexity, density)


def valid_id(ident):
    """Check the identifier grammar without regular expressions."""
    if not ident or len(ident) > 24 or not ident[0].isalpha():
        return False
    if not ident.isascii():
        return False
    for ch in ident[1:]:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return False
    return True
