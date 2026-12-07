"""Track entities, harmony styles, and integer-only invariant logic."""

from dataclasses import dataclass

MAX_NOTES = 16
MAX_HARMONY = 80
MAJOR = 0
BAD_ARG = 1
NOT_FOUND = 2
EMPTY = 3

STYLE_PATTERNS = {
    "CLASSIC": (3, 7, 12, 16, 19),
    "JAZZ": (4, 7, 11, 14, 18),
    "FOLK": (2, 5, 9, 12, 16),
    "CINEMA": (5, 8, 12, 17, 21),
}
STYLE_NAMES = tuple(STYLE_PATTERNS)


@dataclass
class Track:
    """A registered motif plus its latest deterministic harmony rendering."""

    track_id: str
    key: int
    style: str
    level: int
    notes: list
    harmony: list
    total_interval: int
    span: int
    tension: int
    score: int

    def clone(self):
        """Return a deep-enough copy for immutable snapshot storage."""
        return Track(
            self.track_id, self.key, self.style, self.level,
            list(self.notes), list(self.harmony), self.total_interval,
            self.span, self.tension, self.score,
        )


def normalize_style(token):
    """Return a canonical style name or None."""
    value = token.upper()
    return value if value in STYLE_PATTERNS else None


def build_track(track_id, key, style, level, notes):
    """Build a valid track and immediately attach computed harmony fields."""
    track = Track(track_id, key, style, level, list(notes), [], 0, 0, 0, 0)
    compute_harmony(track)
    return track


def compute_harmony(track):
    """Recompute harmony, tension, span, and score using integer arithmetic."""
    pattern = STYLE_PATTERNS[track.style]
    voices = 2 + track.level // 30
    harmony = []
    total = 0
    tension = 0
    for index, base in enumerate(track.notes):
        for voice in range(voices):
            raw = base + pattern[voice] + ((track.key + 2 * index + track.level) % 3) - 1
            if raw < 0 or raw > 127:
                tension += 1
            note = 0 if raw < 0 else (127 if raw > 127 else raw)
            harmony.append(note)
            total += raw - base
    track.harmony = harmony
    track.total_interval = total
    track.tension = tension
    track.span = max(harmony) - min(harmony) if harmony else 0
    track.score = (total * 5 + len(harmony) * 11 + track.level * 7 + len(track.notes) * 13) // 10
    return track


def apply_edits(track, key, style, level, notes):
    """Return a recomputed clone with selected fields replaced."""
    return build_track(track.track_id, key, style, level, notes)
