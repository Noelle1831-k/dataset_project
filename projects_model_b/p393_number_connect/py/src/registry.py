"""Indexed tile repository, path storage and aggregate counters."""
from domain import Path


class Registry:
    """Board repository keyed by tile id with path indexing."""

    def __init__(self, cap):
        self.cap = cap
        self.tiles = {}
        self.paths = []
        self.links = 0

    def reset(self, cap):
        """Clear every tile, path and derived counter."""
        self.cap = cap
        self.tiles = {}
        self.paths = []
        self.links = 0

    def is_full(self):
        """True when the board cannot accept another tile."""
        return len(self.tiles) >= self.cap

    def find(self, tid):
        """Tile lookup returning None when absent."""
        return self.tiles.get(tid)

    def insert(self, tile):
        """Store a fresh free tile."""
        self.tiles[tile.tid] = tile

    def path_of(self, tile):
        """Path owning a tile, or None for a free tile."""
        if tile is None or tile.path == 0:
            return None
        return self.paths[tile.path - 1]

    def count_paths(self):
        """Number of live chains on the board."""
        return len(self.paths)

    def snapshot(self):
        """Plain-data capture used by the undo journal."""
        tiles = [(t.tid, t.num, t.x, t.y, t.path) for t in self.tiles.values()]
        paths = [(p.head, p.gap, p.score, [t.tid for t in p.tiles]) for p in self.paths]
        return (self.cap, tiles, paths, self.links)

    def restore(self, snap):
        """Rebuild repository state from a journal snapshot."""
        cap, tiles, paths, links = snap
        self.cap = cap
        self.tiles = {}
        self.paths = []
        self.links = links
        for tid, num, x, y, slot in tiles:
            tile = _tile(tid, num, x, y)
            tile.path = slot
            self.tiles[tid] = tile
        for head, gap, score, ids in paths:
            chain = Path(head, self.tiles[ids[0]])
            chain.gap = gap
            chain.score = score
            chain.tiles = [self.tiles[i] for i in ids]
            self.paths.append(chain)
        return self


def _tile(tid, num, x, y):
    """Late import keeps domain as the single entity factory."""
    from domain import Tile
    return Tile(tid, num, x, y)
