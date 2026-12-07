"""Scene entities and invariant checks."""

from dataclasses import dataclass

MIN_START = 0
MAX_END = 1_000_000_000
MIN_SCORE = 0
MAX_SCORE = 10000
OUTLIER_DISTANCE = 2000


@dataclass
class Scene:
    """One recognized video segment."""

    ident: str
    start: int
    end: int
    score: int
    label: str

    @property
    def duration(self):
        """Length of the scene in milliseconds."""
        return self.end - self.start


def validate_scene(scene):
    """Return None when invariants hold, otherwise a range error code."""
    if scene.start < MIN_START or scene.end <= scene.start or scene.end > MAX_END:
        return "RANGE"
    if scene.score < MIN_SCORE or scene.score > MAX_SCORE:
        return "RANGE"
    return None


def build_scene(ident, start, end, score, label):
    """Construct a scene after all scalar values have been decoded."""
    return Scene(ident=ident, start=start, end=end, score=score, label=label)


def scene_record(scene):
    """Create an immutable primitive snapshot of a scene."""
    return (scene.start, scene.end, scene.score, scene.label)


def scene_from_record(ident, record):
    """Rebuild a scene from its snapshot tuple."""
    start, end, score, label = record
    return Scene(ident=ident, start=start, end=end, score=score, label=label)


def score_band(score):
    """Classify a recognition score for policy-aware callers."""
    if score >= 8500:
        return "HIGH"
    if score >= 5000:
        return "MEDIUM"
    return "LOW"
