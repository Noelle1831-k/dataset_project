"""Indexed tile repository with link tracking and aggregate counters."""

from domain import COSTS


class Registry:
    """Mutable map state guarded by the operation engine."""

    def __init__(self):
        self.active = False
        self.width = 0
        self.height = 0
        self.budget = 0
        self.used = 0
        self.tiles = {}
        self.links = set()

    def reset(self, width, height, budget):
        """Install a fresh, empty board."""
        self.active = True
        self.width = width
        self.height = height
        self.budget = budget
        self.used = 0
        self.tiles = {}
        self.links = set()

    def get(self, tile_id):
        """Look up a tile by its exact identifier."""
        return self.tiles.get(tile_id)

    def remaining(self):
        """Return unspent build budget."""
        return self.budget - self.used

    def add(self, tile):
        """Index a validated tile and charge its cost."""
        self.tiles[tile.tile_id] = tile
        self.used += COSTS[tile.kind]

    @staticmethod
    def pair_key(first, second):
        """Canonicalize an undirected edge endpoint pair."""
        return (first, second) if first <= second else (second, first)

    def link(self, first, second):
        """Create a canonical undirected edge."""
        self.links.add(self.pair_key(first, second))

    def has_link(self, first, second):
        """Return whether a canonical edge already exists."""
        return self.pair_key(first, second) in self.links

    def degree(self, tile_id):
        """Count incident edges for one tile."""
        total = 0
        for first, second in self.links:
            if first == tile_id or second == tile_id:
                total += 1
        return total

    def remove(self, tile_id):
        """Remove one tile and return (refund, removed_link_count)."""
        tile = self.tiles.pop(tile_id)
        kept = set()
        removed = 0
        for pair in self.links:
            if pair[0] == tile_id or pair[1] == tile_id:
                removed += 1
            else:
                kept.add(pair)
        self.links = kept
        cost = COSTS[tile.kind]
        self.used -= cost
        return cost, removed

    def snapshot(self):
        """Capture a shallow immutable-enough copy for journal replay."""
        return (self.width, self.height, self.budget, self.used,
                dict(self.tiles), set(self.links))

    def restore(self, state):
        """Restore a snapshot produced by snapshot()."""
        (self.width, self.height, self.budget, self.used,
         tiles, links) = state
        self.active = True
        self.tiles = tiles
        self.links = links

    def all_tiles(self):
        """Return tiles in ascending id order for stable traversal."""
        return [self.tiles[key] for key in sorted(self.tiles)]
