"""Indexed repository for road entities and lookup helpers."""
from domain import Road


class Repository:
    """Dictionary-backed store with a rebuilt outgoing-edge index."""

    def __init__(self):
        self._roads = {}
        self._outgoing = {}

    def _reindex(self):
        index = {}
        for road in self._roads.values():
            index.setdefault(road.src, []).append(road)
        for edges in index.values():
            edges.sort(key=lambda road: road.rid)
        self._outgoing = index

    def find(self, rid):
        return self._roads.get(rid)

    def insert(self, road):
        """Insert a new edge, refusing duplicate ids."""
        if road.rid in self._roads:
            return False
        self._roads[road.rid] = road
        self._reindex()
        return True

    def remove(self, rid):
        if rid not in self._roads:
            return None
        road = self._roads.pop(rid)
        self._reindex()
        return road

    def replace(self, road):
        """Replace the mutable numeric fields of an existing edge."""
        if road.rid not in self._roads:
            return False
        self._roads[road.rid] = road
        self._reindex()
        return True

    def outgoing(self, node):
        return self._outgoing.get(node, [])

    def all_roads(self):
        return sorted(self._roads.values(), key=lambda road: road.rid)

    def node_count(self):
        names = set()
        for road in self._roads.values():
            names.add(road.src)
            names.add(road.dst)
        return len(names)

    def __len__(self):
        return len(self._roads)


def clone_road(road):
    """Explicit clone used by mutation journals."""
    return Road(road.rid, road.src, road.dst, road.distance,
                road.traffic, road.quality)
