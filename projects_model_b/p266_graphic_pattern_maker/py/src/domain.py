"""Integer-only pattern entities, invariant checks, and policy labels."""
from dataclasses import dataclass, replace

MOTIFS = ("dot", "stripe", "wave", "grid")
BLENDS = ("normal", "multiply", "screen")
MODES = ("DEFINE", "UPDATE", "REMOVE", "ROLLBACK")
HIGH_SCORE = 3600
LOW_OPACITY = 1000


def pattern_score(scale, rotation, opacity, tiles):
    """Compute the canonical non-negative integer impact score."""
    return scale * 4 + abs(rotation) * 2 + opacity // 50 + tiles * 25


def alert_label(score, opacity):
    """Describe policy thresholds without any floating-point arithmetic."""
    labels = []
    if score >= HIGH_SCORE:
        labels.append("high_impact")
    if opacity < LOW_OPACITY:
        labels.append("low_opacity")
    return "+".join(labels) if labels else "none"


@dataclass(frozen=True)
class Pattern:
    """An immutable pattern layer with its revision and score."""
    pid: str
    motif: str
    scale: int
    rotation: int
    opacity: int
    blend: str
    tiles: int
    rev: int
    score: int

    @classmethod
    def build(cls, fields, rev=1):
        """Build a validated entity from decoded integer fields."""
        score = pattern_score(fields["scale"], fields["rotation"], fields["opacity"], fields["tiles"])
        return cls(fields["pid"], fields["motif"], fields["scale"], fields["rotation"],
                   fields["opacity"], fields["blend"], fields["tiles"], rev, score)

    def changed(self):
        """Return a copy with a recomputed score and incremented revision."""
        score = pattern_score(self.scale, self.rotation, self.opacity, self.tiles)
        return replace(self, rev=self.rev + 1, score=score)

    def as_dict(self):
        """Return a plain mapping used by journal snapshots."""
        return dict(self.__dict__)
