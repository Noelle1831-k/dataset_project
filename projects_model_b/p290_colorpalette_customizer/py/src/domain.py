"""Palette entities, invariants, and integer color arithmetic."""

from dataclasses import dataclass

MIN_CHANNEL = 0
MAX_CHANNEL = 100
MAX_HUE = 359
DEFAULT_CONTRAST = 50
ID_LIMIT = 16
METRIC_NAMES = ("vibrancy", "sat", "light", "hue", "contrast")


class DomainError(Exception):
    """A domain invariant failure surfaced as a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass(frozen=True)
class Color:
    """One immutable HSL swatch in the palette library."""

    ident: str
    hue: int
    sat: int
    light: int
    contrast: int


def valid_id(text):
    """Allow short ASCII identifiers made of letters, digits, dash, underscore."""
    if len(text) < 1 or len(text) > ID_LIMIT:
        return False
    for ch in text:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9")):
            if ch != "_" and ch != "-":
                return False
    return True


def checked_id(text):
    """Validate an identifier or raise BAD_ARG."""
    if not valid_id(text):
        raise DomainError("BAD_ARG")
    return text


def clamp(value, low=MIN_CHANNEL, high=MAX_CHANNEL):
    """Clamp a non-negative integer channel into its accepted interval."""
    if value < low:
        return low
    if value > high:
        return high
    return value


def make_color(ident, hue, sat, light, contrast=DEFAULT_CONTRAST):
    """Build a validated immutable color entity."""
    checked_id(ident)
    if hue < 0 or hue > MAX_HUE:
        raise DomainError("RANGE")
    for value in (sat, light, contrast):
        if value < MIN_CHANNEL or value > MAX_CHANNEL:
            raise DomainError("RANGE")
    return Color(ident, hue, sat, light, contrast)


def adjust_color(color, hue_delta=0, sat_delta=0, light_delta=0, contrast_delta=0):
    """Apply wrapped hue and clamped channel deltas, preserving identity."""
    hue = (color.hue + hue_delta) % 360
    sat = clamp(color.sat + sat_delta)
    light = clamp(color.light + light_delta)
    contrast = clamp(color.contrast + contrast_delta)
    return Color(color.ident, hue, sat, light, contrast)


def vibrancy(color):
    """Integer vibrancy score balancing saturation, contrast, and mid-light."""
    return 2 * color.sat + color.contrast + (100 - abs(color.light - 50))


def validate_metric(metric):
    """Reject unsupported metric names even when the registry is empty."""
    if metric not in METRIC_NAMES:
        raise DomainError("BAD_ARG")


def metric_value(color, metric):
    """Map a leaderboard metric name to its integer value."""
    validate_metric(metric)
    if metric == "vibrancy":
        return vibrancy(color)
    if metric == "sat":
        return color.sat
    if metric == "light":
        return color.light
    if metric == "hue":
        return color.hue
    if metric == "contrast":
        return color.contrast
    raise DomainError("BAD_ARG")
