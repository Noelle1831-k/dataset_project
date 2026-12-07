"""Indexed road repository and aggregate counters."""
from domain import clone_road


class Registry:
    """Dictionary-backed road store with stable ordered views."""

    def __init__(self):
        self.roads = {}

    def add(self, road):
        """Insert a road, rejecting duplicate ids."""
        if road.road_id in self.roads:
            raise ValueError("EXISTS")
        self.roads[road.road_id] = road

    def get(self, road_id):
        """Look up a road or raise NOT_FOUND."""
        road = self.roads.get(road_id)
        if road is None:
            raise ValueError("NOT_FOUND")
        return road

    def remove(self, road_id):
        """Delete a road or raise NOT_FOUND."""
        if road_id not in self.roads:
            raise ValueError("NOT_FOUND")
        del self.roads[road_id]

    def ordered(self):
        """Return roads sorted by identifier."""
        return [self.roads[key] for key in sorted(self.roads)]

    def snapshot(self):
        """Deep-copy the repository for rollback."""
        return {key: clone_road(road) for key, road in self.roads.items()}

    def restore(self, state):
        """Replace contents from a snapshot."""
        self.roads = {key: clone_road(road) for key, road in state.items()}

    def counts(self):
        """Return total, open and closed road counts."""
        total = len(self.roads)
        closed = sum(1 for road in self.roads.values() if road.closed)
        return total, total - closed, closed
