"""Domain tiles, players and integer scoring rules for Tile Placer."""

from dataclasses import dataclass, field

TILE_ORDER = ("RUBY", "TOPAZ", "EMERALD", "AMBER", "ONYX")
BASE_POINTS = {"ONYX": 1, "AMBER": 3, "EMERALD": 5, "TOPAZ": 7, "RUBY": 9}
MIN_SIDE = 2
MAX_SIDE = 12
MAX_PLAYERS = 6
MAX_TARGET = 1000


@dataclass(frozen=True)
class Placement:
    """A scored tile stored at one board coordinate."""

    player: int
    tile: str
    row: int
    col: int
    points: int


@dataclass
class PlayerState:
    """Mutable aggregate owned by one player."""

    pid: int
    score: int = 0
    placements: int = 0
    best: int = 0
    tiles: dict = field(default_factory=dict)


def normalize_tile(raw):
    """Return a canonical tile name or raise a domain tile error."""
    name = raw.upper()
    if name not in BASE_POINTS:
        raise ValueError("TILE")
    return name


def base_points(tile):
    """Look up the fixed base value of a canonical tile."""
    return BASE_POINTS[tile]


def tile_rank(tile):
    """Return the canonical ordering index used by reports."""
    return TILE_ORDER.index(tile)


def in_bounds(row, col, rows, cols):
    """Check a zero-based coordinate against the initialized board."""
    return 0 <= row < rows and 0 <= col < cols


def player_default(pid):
    """Construct a completely empty player accumulator."""
    return PlayerState(pid=pid)


def adjacency_points(tile, adjacent):
    """Score matching and contrasting orthogonally adjacent placements."""
    same = sum(1 for item in adjacent if item.tile == tile)
    other = len(adjacent) - same
    return same * 3 + other


def pattern_points(horizontal_run, vertical_run):
    """Award a line bonus for each completed run of three equal tiles."""
    bonus = 8 if horizontal_run >= 3 else 0
    bonus += 8 if vertical_run >= 3 else 0
    return bonus


def placement_points(tile, adjacent, horizontal_run, vertical_run):
    """Combine base, adjacency and line components deterministically."""
    return base_points(tile) + adjacency_points(tile, adjacent) + pattern_points(
        horizontal_run, vertical_run
    )


def tile_text(tiles):
    """Format per-player tile counts in canonical tile order."""
    parts = []
    for tile in TILE_ORDER:
        count = tiles.get(tile, 0)
        if count:
            parts.append(f"{tile}:{count}")
    return ",".join(parts) if parts else "NONE"
