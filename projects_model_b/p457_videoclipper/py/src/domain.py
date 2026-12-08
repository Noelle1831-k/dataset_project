"""Clip entities, protocol constants, and field invariants."""

from dataclasses import dataclass, replace

MAX_POSITION_MS = 86_400_000
MAX_CLIP_MS = 3_600_000
MAX_PRIORITY = 9
MAX_SCORE_BP = 10_000
LONG_CLIP_MS = 300_000

ERR_ARG = "ARG"
ERR_RANGE = "RANGE"


@dataclass(frozen=True)
class Clip:
    ident: str
    source: str
    start_ms: int
    end_ms: int
    priority: int
    score_bp: int

    @property
    def length_ms(self):
        return self.end_ms - self.start_ms

    @property
    def is_long(self):
        return self.length_ms > LONG_CLIP_MS

    def clone(self):
        return replace(self)


def validate_fields(start_ms, end_ms, priority, score_bp):
    """Return None when values satisfy all numeric invariants."""
    if start_ms < 0 or end_ms > MAX_POSITION_MS:
        return ERR_RANGE
    if end_ms <= start_ms:
        return ERR_RANGE
    if end_ms - start_ms > MAX_CLIP_MS:
        return ERR_RANGE
    if priority < 0 or priority > MAX_PRIORITY:
        return ERR_ARG
    if score_bp < 0 or score_bp > MAX_SCORE_BP:
        return ERR_ARG
    return None


def build_clip(ident, source, start_ms, end_ms, priority, score_bp):
    """Build a validated clip or return (None, error code)."""
    error = validate_fields(start_ms, end_ms, priority, score_bp)
    if error is not None:
        return None, error
    return Clip(ident, source, start_ms, end_ms, priority, score_bp), None
