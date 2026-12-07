"""Road entity, field bounds and canonical render helpers."""
from dataclasses import dataclass

from lexer import valid_name

ROAD_FIELDS = ("distance", "traffic", "quality")
BOUNDS = {"distance": (1, 100000), "traffic": (0, 100), "quality": (0, 100)}
MODES = ("distance", "time", "quality")
RANK_MODES = ("quality", "speed", "efficiency")


@dataclass
class Road:
    """Immutable-by-convention directed road edge; replace fields via clone."""
    rid: str
    src: str
    dst: str
    distance: int
    traffic: int
    quality: int

    def clone(self):
        return Road(self.rid, self.src, self.dst, self.distance,
                    self.traffic, self.quality)

    def same_fields(self, other):
        return (self.distance == other.distance and
                self.traffic == other.traffic and
                self.quality == other.quality)


def road_is_valid(road):
    """Check identifiers and all numeric invariants."""
    if not (valid_name(road.rid) and valid_name(road.src) and valid_name(road.dst)):
        return False
    for field in ROAD_FIELDS:
        low, high = BOUNDS[field]
        value = getattr(road, field)
        if value < low or value > high:
            return False
    return True


def make_road(rid, src, dst, distance, traffic, quality):
    """Build a canonical Road; callers validate raw tokens first."""
    return Road(rid, src, dst, int(distance), int(traffic), int(quality))


def render_road(road):
    """Render one stable ROAD line (without prefix)."""
    return (f"{road.rid} {road.src} {road.dst} {road.distance} "
            f"{road.traffic} {road.quality}")
