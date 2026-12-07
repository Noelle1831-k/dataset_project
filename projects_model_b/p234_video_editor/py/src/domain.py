"""Timeline domain entities, constants and invariant helpers."""
from dataclasses import dataclass

KINDS = ("video", "audio", "image", "text")
VISUAL_KINDS = ("video", "image", "text")
TRACKS = ("v1", "v2", "a1", "a2")
EFFECTS = ("none", "blur", "sepia", "sharpen")
MAX_ASSETS = 128
MAX_CLIPS = 512
MAX_HISTORY = 512
MAX_TIME = 3600000


class DomainError(Exception):
    """Domain invariant failure carrying an ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Asset:
    """An imported source media object."""
    ident: str
    kind: str
    duration: int


@dataclass
class Clip:
    """A trimmed interval placed on one timeline track."""
    ident: str
    asset: str
    track: str
    start: int
    in_ms: int
    out_ms: int
    effect: str = "none"
    strength: int = 0
    gain: int = 0

    @property
    def duration(self):
        return self.out_ms - self.in_ms


def default_track(kind):
    """Choose the conventional default track for a media kind."""
    return "a1" if kind == "audio" else "v1"


def track_for_kind(kind, track):
    """Check that a track family matches the source kind."""
    if track not in TRACKS:
        return False
    if kind == "audio":
        return track in ("a1", "a2")
    return track in ("v1", "v2")


def check_asset(kind, duration):
    """Validate media kind and duration."""
    if kind not in KINDS:
        raise DomainError("SYNTAX")
    if duration < 1 or duration > MAX_TIME:
        raise DomainError("RANGE")


def check_trim(asset, in_ms, out_ms, start):
    """Validate trim boundaries against the referenced asset."""
    if start < 0 or start > MAX_TIME:
        raise DomainError("RANGE")
    if in_ms < 0 or out_ms <= in_ms or out_ms > asset.duration:
        raise DomainError("RANGE")


def check_effect(effect, strength):
    """Validate an effect/strength pair."""
    if effect not in EFFECTS:
        raise DomainError("SYNTAX")
    if strength < 0 or strength > 100:
        raise DomainError("RANGE")
    if effect == "none" and strength != 0:
        raise DomainError("STATE")
    if effect != "none" and strength == 0:
        raise DomainError("RANGE")


def check_gain(gain):
    """Validate audio gain in basis points."""
    if gain < -1000 or gain > 1000:
        raise DomainError("RANGE")


def build_asset(ident, kind, duration):
    """Build an invariant-checked Asset."""
    check_asset(kind, duration)
    return Asset(ident, kind, duration)


def build_clip(ident, asset, track, start, in_ms, out_ms, effect, strength, gain):
    """Build an invariant-checked Clip."""
    check_trim(asset, in_ms, out_ms, start)
    if not track_for_kind(asset.kind, track):
        raise DomainError("STATE")
    check_effect(effect, strength)
    check_gain(gain)
    return Clip(ident, asset.ident, track, start, in_ms, out_ms, effect, strength, gain)
