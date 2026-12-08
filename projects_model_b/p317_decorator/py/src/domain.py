"""Decorator domain entities, constants and integer invariants."""
from dataclasses import dataclass, field

KINDS = ("PATTERN", "BORDER", "FRAME", "ORNAMENT")
MIN_INK = 0
MAX_INK = 999
MIN_SCALE = 1
MAX_SCALE = 400
MIN_SIDE = 1
MAX_SIDE = 999
MAX_MOTIFS = 1000
MAX_PANELS = 16
MAX_SLOTS = 128
JOURNAL_DEPTH = 32


class DomainError(Exception):
    """Semantic failure carrying a protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def effective(base, scale):
    """Scaled extent in cells, floored and clamped to at least one."""
    return max(1, (base * scale) // 100)


def fits(panel_w, panel_h, x, y, eff_w, eff_h):
    """True when the scaled rectangle stays fully inside the panel."""
    return x >= 0 and y >= 0 and x + eff_w <= panel_w and y + eff_h <= panel_h


@dataclass(frozen=True)
class Motif:
    ident: str
    kind: str
    width: int
    height: int
    ink: int

    def area(self):
        """Unscaled cell area of the motif."""
        return self.width * self.height


@dataclass(frozen=True)
class Placement:
    slot: int
    motif: str
    x: int
    y: int
    scale: int
    ink: int
    width: int
    height: int

    def eff_width(self):
        return effective(self.width, self.scale)

    def eff_height(self):
        return effective(self.height, self.scale)

    def area_bps(self):
        """Basis-point scaled cell area used by all metrics."""
        return self.width * self.height * self.scale * self.scale


@dataclass
class Panel:
    name: str
    width: int
    height: int
    next_slot: int = 1
    placements: list = field(default_factory=list)

    def area(self):
        return self.width * self.height

    def copy(self):
        """Detached snapshot used by the rollback journal."""
        return (self.next_slot, [p for p in self.placements])
