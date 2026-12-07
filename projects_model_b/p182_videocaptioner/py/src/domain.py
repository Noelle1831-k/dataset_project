"""Caption domain entities and fixed policy constants."""

from dataclasses import dataclass, field, replace

COLORS = ("WHITE", "YELLOW", "CYAN", "GREEN", "MAGENTA")
SORTS = ("conf", "start", "end", "track")
ORDERS = ("asc", "desc")
MAX_TRACKS = 256
MAX_CUES_PER_TRACK = 64
MAX_TOTAL_CUES = 6000
MAX_DURATION_MS = 100000000
MIN_SIZE = 4
MAX_SIZE = 144
MIN_CONF = 0
MAX_CONF = 10000


@dataclass
class Cue:
    """One timed caption segment attached to a track."""

    start_ms: int
    end_ms: int
    text: str
    size: int
    color: str
    confidence: int

    def duration(self):
        """Return the non-negative cue span in milliseconds."""
        return self.end_ms - self.start_ms

    def clone(self):
        """Return an independent snapshot suitable for journaling."""
        return replace(self)


@dataclass
class Track:
    """A caption track and its start-keyed cue index."""

    track_id: str
    lang: str
    duration_ms: int
    order: int
    cues: dict = field(default_factory=dict)

    def cue_count(self):
        """Return the number of cues currently held by this track."""
        return len(self.cues)

    def average_conf(self):
        """Return the floor average confidence, or zero for an empty track."""
        if not self.cues:
            return 0
        total = 0
        for cue in self.cues.values():
            total += cue.confidence
        return total // len(self.cues)

    def total_duration(self):
        """Return the sum of all cue durations."""
        total = 0
        for cue in self.cues.values():
            total += cue.duration()
        return total


def make_track(track_id, lang, duration_ms, order):
    """Build a validated track record; scalar validation happens in ops."""
    return Track(track_id=track_id, lang=lang, duration_ms=duration_ms, order=order)


def make_cue(start_ms, end_ms, text, size, color, confidence):
    """Build a cue value object after the caller has checked bounds."""
    return Cue(
        start_ms=start_ms,
        end_ms=end_ms,
        text=text,
        size=size,
        color=color,
        confidence=confidence,
    )
