"""Music-domain entities, pitch constants and invariant checks."""

from dataclasses import dataclass

PITCH_NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]
MAJOR_INTERVALS = (0, 2, 4, 5, 7, 9, 11)
MINOR_INTERVALS = (0, 2, 3, 5, 7, 8, 10)
MAJOR_SIGNATURE = {"C": 0, "G": 1, "D": 2, "A": 3, "E": 4, "B": 5,
                   "F#": 6, "C#": 7, "F": -1, "Bb": -2, "Eb": -3, "Ab": -4,
                   "Db": -5, "Gb": -6, "Cb": -7}
MINOR_SIGNATURE = {"A": 0, "E": 1, "B": 2, "F#": 3, "C#": 4, "G#": 5,
                   "D#": 6, "A#": 7, "D": -1, "G": -2, "C": -3, "F": -4,
                   "Bb": -5, "Eb": -6, "Ab": -7}
MAX_NOTES = 64
MAX_ID = 32


@dataclass
class Track:
    """A registered symbolic melody and its latest analysis."""

    track_id: str
    notes: list
    analyzed: bool = False
    tonic: int = -1
    mode: str = ""
    confidence: int = 0
    signature: int = 0


@dataclass
class Analysis:
    """An integer-scored candidate key and its supporting evidence."""

    tonic: int
    mode: str
    score: int
    confidence: int
    signature: int
    tonic_hits: int
    unique_degrees: int


def check_track(track):
    """Check the structural invariants that every repository track obeys."""
    if not track.track_id or len(track.track_id) > MAX_ID:
        raise ValueError("track id")
    if not track.notes or len(track.notes) > MAX_NOTES:
        raise ValueError("note count")
    if any(not isinstance(pc, int) or pc < 0 or pc > 11 for pc in track.notes):
        raise ValueError("pitch class")
    return track


def build_track(track_id, notes):
    """Construct a validated, initially unanalyzed track."""
    return check_track(Track(track_id, list(notes)))


def copy_track(track):
    """Return a deep-enough snapshot suitable for an undo journal."""
    if track is None:
        return None
    return Track(track.track_id, list(track.notes), track.analyzed, track.tonic,
                 track.mode, track.confidence, track.signature)


def signature_index(tonic, mode):
    """Return the signed circle-of-fifths position for a tonic/mode pair."""
    name = PITCH_NAMES[tonic % 12]
    table = MAJOR_SIGNATURE if mode == "major" else MINOR_SIGNATURE
    return table.get(name, 0)


def format_signature(index):
    """Render a signed accidental count as the canonical wire token."""
    if index > 0:
        return str(index) + "s"
    if index < 0:
        return str(-index) + "f"
    return "0"


def scale_for(mode):
    """Expose the immutable scale-degree intervals for a mode."""
    return MAJOR_INTERVALS if mode == "major" else MINOR_INTERVALS
