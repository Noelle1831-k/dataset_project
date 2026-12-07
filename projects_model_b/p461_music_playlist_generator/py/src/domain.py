"""Song entity, vocabulary constants, and entity-level invariants."""
from dataclasses import dataclass, replace

GENRES = ("pop", "rock", "hiphop", "jazz", "electronic", "classical")
MOODS = ("happy", "sad", "energetic", "calm", "focus")
LABEL_LIMIT = 32


class DomainError(Exception):
    """A domain constraint failure surfaced as a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def valid_identifier(value):
    """Identifiers are bounded portable slugs."""
    if len(value) < 1 or len(value) > 24:
        return False
    for char in value:
        if not (char.isascii() and (char.isalnum() or char in "_-")):
            return False
    return True


def valid_label(value):
    """Display labels are single tokens with bounded length."""
    if len(value) < 1 or len(value) > LABEL_LIMIT:
        return False
    return not any(char in value for char in "|= \t")


def checked_song(values):
    """Build a validated immutable song from already-decoded fields."""
    if not valid_identifier(values["id"]):
        raise DomainError("BAD_ARG")
    if not valid_label(values["title"]) or not valid_label(values["artist"]):
        raise DomainError("BAD_ARG")
    if values["genre"] not in GENRES or values["mood"] not in MOODS:
        raise DomainError("BAD_ARG")
    if not 40 <= values["bpm"] <= 200:
        raise DomainError("BAD_ARG")
    if not 10 <= values["duration"] <= 600:
        raise DomainError("BAD_ARG")
    if not 0 <= values["energy"] <= 100:
        raise DomainError("BAD_ARG")
    if not 0 <= values["rating"] <= 100:
        raise DomainError("BAD_ARG")
    return Song(**values)


@dataclass(frozen=True)
class Song:
    """A catalog recording with a stable integer ranking score."""

    id: str
    title: str
    artist: str
    genre: str
    mood: str
    bpm: int
    duration: int
    energy: int
    rating: int

    def score(self):
        """Integer affinity score; no float rounding is involved."""
        gap = self.bpm - 120
        if gap < 0:
            gap = -gap
        return self.rating * 3 + self.energy + (100 - gap)

    def row(self):
        """Canonical whitespace row used by FILTER output."""
        return "%s %s %s %s %s %d %d %d %d" % (
            self.id, self.title, self.artist, self.genre, self.mood,
            self.bpm, self.duration, self.energy, self.rating,
        )

    def edited(self, field, value):
        """Return a copy after one validated UPDATE field."""
        if field in ("title", "artist"):
            if not valid_label(value):
                raise DomainError("BAD_ARG")
        elif field == "genre" and value not in GENRES:
            raise DomainError("BAD_ARG")
        elif field == "mood" and value not in MOODS:
            raise DomainError("BAD_ARG")
        elif field == "bpm" and not 40 <= value <= 200:
            raise DomainError("BAD_ARG")
        elif field == "duration" and not 10 <= value <= 600:
            raise DomainError("BAD_ARG")
        elif field in ("energy", "rating") and not 0 <= value <= 100:
            raise DomainError("BAD_ARG")
        return replace(self, **{field: value})
