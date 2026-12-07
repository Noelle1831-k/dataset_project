"""Domain entities, bounds and integer playback arithmetic."""

from dataclasses import dataclass

MIN_DURATION_MS = 100
MAX_DURATION_MS = 60000
MIN_MOTION = 0
MAX_MOTION = 1000
MIN_GRID = 1
MAX_GRID = 12
MAX_CELLS = 144
MAX_CLIPS = 200
MIN_SPEED_BP = 100
MAX_SPEED_BP = 40000
SPEED_UNIT = 10000
TAG_ANY = "*"

STATUS_OK = "OK"
STATUS_EMPTY = "EMPTY"
STATUS_ERR = "ERR"


@dataclass(frozen=True)
class Clip:
    """An immutable imported clip entry."""

    clip_id: str
    duration_ms: int
    motion: int
    tag: str


def make_clip(clip_id, duration_ms, motion, tag):
    """Build a clip only after the caller has validated every field."""
    return Clip(clip_id=clip_id, duration_ms=duration_ms, motion=motion, tag=tag)


def capacity(rows, cols):
    """Number of playable mosaic cells for a grid shape."""
    return rows * cols


def effective_ms(duration_ms, speed_bp):
    """Playback-scaled duration in integer milliseconds (floor division)."""
    return (duration_ms * SPEED_UNIT) // speed_bp


def motion_band(motion):
    """Coarse motion band used by render summaries."""
    if motion >= 700:
        return "high"
    if motion >= 300:
        return "mid"
    return "low"


def fits_grid(rows, cols):
    """Grid shape invariant: both axes bounded and capacity within budget."""
    if rows < MIN_GRID or rows > MAX_GRID:
        return False
    if cols < MIN_GRID or cols > MAX_GRID:
        return False
    return capacity(rows, cols) <= MAX_CELLS


def average(total, count):
    """Non-negative integer mean, guarding the empty case."""
    if count <= 0:
        return 0
    return total // count
