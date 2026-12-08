"""Gradient entities, stop invariants and canonical renderers."""
from dataclasses import dataclass, field

TYPE_LINEAR = "linear"
TYPE_RADIAL = "radial"
TYPES = (TYPE_LINEAR, TYPE_RADIAL)
MAX_STOPS = 16
ALPHA_MAX = 255


def format_color(rgb):
    """Render a channel triplet as uppercase RRGGBB."""
    return "%02X%02X%02X" % (rgb[0], rgb[1], rgb[2])


@dataclass
class Stop:
    """A single colour stop pinned to a basis-point position."""

    pos: int
    rgb: tuple
    alpha: int


@dataclass
class Gradient:
    """A named gradient with an ordered set of stops."""

    gid: str
    gtype: str
    angle: int
    opacity: int = 100
    stops: list = field(default_factory=list)

    def find(self, pos):
        """Return the stop pinned at pos, or None."""
        for stop in self.stops:
            if stop.pos == pos:
                return stop
        return None

    def put_stop(self, stop):
        """Upsert a stop; return True when a new position was inserted."""
        existing = self.find(stop.pos)
        if existing is not None:
            existing.rgb = stop.rgb
            existing.alpha = stop.alpha
            return False
        self.stops.append(stop)
        self.stops.sort(key=lambda item: item.pos)
        return True

    def drop_stop(self, pos):
        """Remove the stop at pos, reporting whether it existed."""
        existing = self.find(pos)
        if existing is None:
            return False
        self.stops.remove(existing)
        return True

    def describe(self):
        """Return the canonical ROW payload for listings."""
        return "id=%s type=%s angle=%d stops=%d opacity=%d" % (
            self.gid,
            self.gtype,
            self.angle,
            len(self.stops),
            self.opacity,
        )
