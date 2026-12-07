"""Domain constants, clue entities and the hidden arithmetic rule."""

from dataclasses import dataclass

LEVEL_MIN = 1
LEVEL_MAX = 5
VALUE_MIN = -9999
VALUE_MAX = 9999
TOP_MIN = 1
TOP_MAX = 256
STEP_MAX = 8
TARGET_BASE = 300
TARGET_PER_LEVEL = 100


@dataclass
class Entry:
    """A numbered clue held by the puzzle registry."""

    ident: int
    value: int


def target_for(level):
    """Return the deterministic target for a difficulty level."""
    return TARGET_BASE + TARGET_PER_LEVEL * level


def normalize_mode(text):
    """Validate and canonicalize the transformation direction."""
    mode = text.lower()
    if mode not in ("asc", "desc"):
        return None
    return mode


def direction(mode):
    """Map a canonical mode to its integer sign."""
    return 1 if mode == "asc" else -1


def apply_rule(value, level, mode):
    """Apply one hidden-rule pass without overflow-prone multiplication."""
    return value + direction(mode) * level


def make_entry(ident, value):
    """Build a clue after enforcing the domain invariant."""
    if ident < 1 or value < VALUE_MIN or value > VALUE_MAX:
        return None
    return Entry(ident, value)


def floor_div(numerator, denominator):
    """Integer division rounded toward negative infinity."""
    if denominator <= 0:
        raise ValueError("denominator must be positive")
    if numerator >= 0:
        return numerator // denominator
    return -((-numerator + denominator - 1) // denominator)
