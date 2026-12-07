"""Track entity, instrument tables and exact integer score computation."""
from dataclasses import dataclass

from lexer import is_name

INSTRUMENT_BONUS = {"piano": 40, "drums": 25, "guitar": 30, "bass": 20, "flute": 35}
INSTRUMENT_ORDER = ("piano", "drums", "guitar", "bass", "flute")
TEMPO_MIN, TEMPO_MAX = 40, 240
BARS_MIN, BARS_MAX = 1, 64
LEVEL_MIN, LEVEL_MAX = 1, 5
HARMONY_LOW, HARMONY_HIGH = 60, 120
MUTABLE_FIELDS = ("tempo", "bars", "level")
SORT_KEYS = ("score", "tempo", "bars", "id")


@dataclass
class Track:
    """One family member's recorded instrument part."""

    tid: str
    member: str
    instrument: str
    tempo: int
    bars: int
    level: int

    def score(self):
        """Integer harmony score built from skill, length, tempo fit and timbre."""
        fit = 120 - abs(self.tempo - 90)
        if fit < 0:
            fit = 0
        return self.level * 200 + self.bars * 3 + fit + INSTRUMENT_BONUS[self.instrument]

    def clone(self):
        """Detached copy used by journal snapshots."""
        return Track(self.tid, self.member, self.instrument, self.tempo, self.bars, self.level)

    def in_harmony_window(self):
        """True when the tempo sits in the family-friendly 60..120 bpm window."""
        return HARMONY_LOW <= self.tempo <= HARMONY_HIGH


def valid_instrument(name):
    """Case-insensitive instrument lookup returning the canonical name or None."""
    key = name.lower()
    if key in INSTRUMENT_BONUS:
        return key
    return None


def build_track(tid, member, instrument, tempo, bars, level):
    """Validate raw fields and build a Track, returning (track, error)."""
    if not is_name(tid) or not is_name(member):
        return None, "BAD_ARG"
    canonical = valid_instrument(instrument)
    if canonical is None:
        return None, "BAD_ARG"
    if not (TEMPO_MIN <= tempo <= TEMPO_MAX):
        return None, "BAD_ARG"
    if not (BARS_MIN <= bars <= BARS_MAX):
        return None, "BAD_ARG"
    if not (LEVEL_MIN <= level <= LEVEL_MAX):
        return None, "BAD_ARG"
    return Track(tid, member, canonical, tempo, bars, level), None
