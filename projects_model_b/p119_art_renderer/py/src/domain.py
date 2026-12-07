"""Layer entities, filter vocabulary and the pure filter arithmetic."""
from dataclasses import dataclass

STATUS_LIVE = "LIVE"
STATUS_ARCHIVED = "ARCHIVED"
INTENSITY_MAX = 1000
DEFAULT_INTENSITY = 500
DEFAULT_PALETTE = 8
PALETTE_MOD = 16
DIM_MAX = 4096
STROKE_MAX = 100000
RANK_MAX = 50
SCORE_CAP = 10000
BONUS_CAP = 2000

FILTER_KINDS = ("BLUR", "SHARPEN", "POSTERIZE", "GRAIN", "EDGE")


@dataclass
class Layer:
    """A single paint layer with its stroke and filter history aggregates."""

    id: str
    cols: int
    rows: int
    palette: int = DEFAULT_PALETTE
    strokes: int = 0
    intensity: int = DEFAULT_INTENSITY
    filter_count: int = 0
    filter_total: int = 0
    status: str = STATUS_LIVE
    seq: int = 0

    def is_live(self):
        return self.status == STATUS_LIVE

    def density(self):
        """Stroke coverage in basis points, capped at 10000."""
        span = self.cols + self.rows
        value = (self.strokes * SCORE_CAP) // span
        return SCORE_CAP if value > SCORE_CAP else value

    def snapshot(self):
        return (self.strokes, self.intensity, self.palette,
                self.filter_count, self.filter_total)

    def restore(self, saved):
        (self.strokes, self.intensity, self.palette,
         self.filter_count, self.filter_total) = saved


def apply_filter(layer, kind, amount):
    """Return (intensity, palette, filter_total) after one artistic filter pass."""
    intensity = layer.intensity
    palette = layer.palette
    total = layer.filter_total
    if kind == "BLUR":
        intensity = max(0, intensity - amount // 4)
        total += amount // 3
    elif kind == "SHARPEN":
        intensity = min(INTENSITY_MAX, intensity + amount // 2)
        total += amount
    elif kind == "POSTERIZE":
        palette = (palette + amount // 50) % PALETTE_MOD
        total += amount // 2
    elif kind == "GRAIN":
        total += (amount * 2) // 3
    else:
        total += amount + amount // 4
    return intensity, palette, total
