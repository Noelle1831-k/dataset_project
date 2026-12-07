"""Track entities, symbolic genre vocabulary, and value invariants."""
from dataclasses import dataclass, replace

GENRES = ("rock", "pop", "jazz", "electronic", "hiphop", "classical", "folk", "ambient")
HIGH_CONFIDENCE = 8500
MEDIUM_CONFIDENCE = 6500
MIN_TEMPO = 40
MAX_TEMPO = 300


@dataclass
class Track:
    """A symbolic audio-analysis result."""
    ident: str
    genre: str
    confidence: int
    energy: int
    tempo: int

    def keyed(self):
        """Compact dictionary used by inspect output."""
        return {
            "id": self.ident,
            "genre": self.genre,
            "confidence": self.confidence,
            "energy": self.energy,
            "tempo": self.tempo,
            "tier": tier_for(self.confidence),
        }


def genre_valid(value):
    """Whether a token belongs to the fixed genre vocabulary."""
    return value in GENRES


def ranges_valid(confidence, energy, tempo):
    """Validate the three numeric feature domains."""
    return 0 <= confidence <= 10000 and 0 <= energy <= 100 and MIN_TEMPO <= tempo <= MAX_TEMPO


def make_track(ident, genre, confidence, energy, tempo):
    """Build a track after the caller has validated all values."""
    return Track(ident, genre, confidence, energy, tempo)


def with_updates(track, changes):
    """Return an updated copy without mutating the registered entity."""
    confidence = changes.get("confidence", track.confidence)
    energy = changes.get("energy", track.energy)
    tempo = changes.get("tempo", track.tempo)
    return replace(track, confidence=confidence, energy=energy, tempo=tempo)


def tier_for(confidence):
    """Map confidence into a stable categorical tier."""
    if confidence >= HIGH_CONFIDENCE:
        return "high"
    if confidence >= MEDIUM_CONFIDENCE:
        return "medium"
    return "low"
