"""Dungeon tile entities, kinds and exact integer scoring rules."""

from dataclasses import dataclass

KIND_ROOM = "room"
KIND_CORRIDOR = "corridor"
KIND_TRAP = "trap"
KIND_TREASURE = "treasure"
KINDS = (KIND_ROOM, KIND_CORRIDOR, KIND_TRAP, KIND_TREASURE)

COSTS = {
    KIND_ROOM: 8,
    KIND_CORRIDOR: 4,
    KIND_TRAP: 6,
    KIND_TREASURE: 12,
}

BONUSES = {
    KIND_ROOM: 20,
    KIND_CORRIDOR: 10,
    KIND_TRAP: 0,
    KIND_TREASURE: 30,
}


@dataclass
class Tile:
    """One placed dungeon feature with immutable identity fields."""

    tile_id: str
    kind: str
    x: int
    y: int
    value: int
    risk: int

    def cost(self):
        """Return the build-budget cost for this kind."""
        return COSTS[self.kind]

    def score(self, links):
        """Compute the exact non-negative score including connected links."""
        base = self.value * (100 - self.risk) // 100
        return base + BONUSES[self.kind] + 4 * links


def parse_kind(text):
    """Validate a tile kind and return its canonical lowercase name."""
    kind = text.lower()
    if kind not in KINDS:
        return None
    return kind


def build_tile(tile_id, kind, x, y, value, risk):
    """Build an entity after all lexical bounds have already been checked."""
    return Tile(tile_id, kind, x, y, value, risk)


def tile_label(tile, links):
    """Render one canonical tile detail line."""
    return "{} kind={} value={} risk={} score={} links={}".format(
        tile.tile_id, tile.kind, tile.value, tile.risk,
        tile.score(links), links
    )
