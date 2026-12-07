"""Subtitle alignment entities, status constants, and integer scoring."""

STATUS_SYNCED = "SYNCED"
STATUS_REVIEW = "REVIEW"
STATUS_CRITICAL = "CRITICAL"
MIN_CUES = 1
MAX_CUES = 50000
MIN_OFFSET = -200000
MAX_OFFSET = 200000
MIN_CONFIDENCE = 0
MAX_CONFIDENCE = 10000
FIELD_ORDER = ("lang", "cues", "offset", "confidence")


class Track:
    """A mutable subtitle synchronization record."""
    __slots__ = ("track_id", "lang", "cues", "offset", "confidence")

    def __init__(self, track_id, lang, cues, offset, confidence):
        self.track_id = track_id
        self.lang = lang
        self.cues = cues
        self.offset = offset
        self.confidence = confidence

    def score(self):
        """Compute the deterministic integer synchronization score."""
        penalty = min(4000, abs(self.offset) // 10)
        bonus = min(1000, self.cues // 10)
        value = self.confidence + bonus - penalty
        return max(0, min(10000, value))

    def status(self):
        """Classify the score into the three sync states."""
        score = self.score()
        if score >= 8000:
            return STATUS_SYNCED
        if score >= 5000:
            return STATUS_REVIEW
        return STATUS_CRITICAL

    def copy(self):
        """Return an independent value copy."""
        return Track(self.track_id, self.lang, self.cues, self.offset, self.confidence)

    def as_dict(self):
        """Serialize the entity for journal snapshots."""
        return {
            "id": self.track_id,
            "lang": self.lang,
            "cues": self.cues,
            "offset": self.offset,
            "confidence": self.confidence,
        }

    @classmethod
    def from_dict(cls, item):
        """Rebuild an entity from a snapshot dictionary."""
        return cls(item["id"], item["lang"], item["cues"], item["offset"], item["confidence"])


def build_track(track_id, lang, cues, offset, confidence):
    """Build a track after callers have validated every field."""
    return Track(track_id, lang, cues, offset, confidence)


def invariant(track):
    """Check all entity bounds and the identifier contract."""
    if not (MIN_CUES <= track.cues <= MAX_CUES):
        return False
    if not (MIN_OFFSET <= track.offset <= MAX_OFFSET):
        return False
    if not (MIN_CONFIDENCE <= track.confidence <= MAX_CONFIDENCE):
        return False
    return bool(track.track_id) and track.lang.isalpha() and track.lang.islower()
