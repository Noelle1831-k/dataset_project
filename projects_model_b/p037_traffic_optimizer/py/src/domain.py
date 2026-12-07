"""Domain entity, constants and invariant-preserving builders."""
from dataclasses import dataclass

CAPACITY_PER_LANE = 1800
MAX_CONGESTION_BPS = 20000
ALERT_BPS = 7500
OPEN = "open"
CLOSED = "closed"


@dataclass
class Road:
    """A directed road segment with mutable traffic state."""
    road_id: str
    source: str
    target: str
    distance: int
    base: int
    lanes: int
    flow: int = 0
    accidents: int = 0
    closed: bool = False

    def capacity(self):
        """Hourly vehicle capacity."""
        return self.lanes * CAPACITY_PER_LANE

    def congestion_bps(self):
        """Congestion in basis points, saturated for extreme flow."""
        raw = self.flow * 10000 // self.capacity()
        return min(raw, MAX_CONGESTION_BPS)

    def minutes(self):
        """Congestion- and incident-adjusted integer travel minutes."""
        return self.base + self.base * self.congestion_bps() // 10000 + self.accidents * 8

    def status(self):
        """Canonical open/closed status token."""
        return CLOSED if self.closed else OPEN

    def alert(self):
        """Policy alert level derived from congestion."""
        return "HIGH" if self.congestion_bps() >= ALERT_BPS else "LOW"


def build_road(values):
    """Construct a road and assert domain invariants."""
    road = Road(*values)
    if min(road.distance, road.base, road.lanes) <= 0:
        raise ValueError("ARG")
    if road.flow < 0 or road.accidents < 0:
        raise ValueError("ARG")
    return road


def clone_road(road):
    """Copy all fields so journal snapshots are isolated."""
    return Road(road.road_id, road.source, road.target, road.distance,
                road.base, road.lanes, road.flow, road.accidents, road.closed)
