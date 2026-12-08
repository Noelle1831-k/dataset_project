"""Domain entities, status codes and integer scoring invariants."""

ST_OK = "OK"
ST_BAD_ARG = "ERR SYNTAX"
ST_RANGE = "ERR RANGE"
ST_NOT_FOUND = "ERR NOENT"
ST_DUP = "ERR DUP"
ST_FULL = "ERR FULL"
ST_CHAIN = "ERR CHAIN"
ST_USED = "ERR USED"
ST_SELF = "ERR SELF"
ST_EMPTY = "ERR EMPTY"
ST_STATE = "ERR STATE"

MAX_CAP = 4096
SCORE_BASE = 1000
SCORE_STEP = 40


class Tile:
    """One numbered board tile with its integer grid position."""

    __slots__ = ("tid", "num", "x", "y", "path")

    def __init__(self, tid, num, x, y):
        self.tid = tid
        self.num = num
        self.x = x
        self.y = y
        self.path = 0


class Path:
    """Ordered chain of tiles; head is the first registered tile."""

    __slots__ = ("head", "tiles", "gap", "score")

    def __init__(self, head, first):
        self.head = head
        self.tiles = [first]
        self.gap = 0
        self.score = 0

    def length(self):
        """Number of tiles currently in the chain."""
        return len(self.tiles)

    def last(self):
        """Tail tile of the chain."""
        return self.tiles[-1]

    def extend(self, tile):
        """Append a tile and recompute the deterministic integer score."""
        prev = self.tiles[-1]
        self.gap += abs(tile.x - prev.x) + abs(tile.y - prev.y)
        self.tiles.append(tile)
        self.score = score_of(len(self.tiles), self.gap)
        return self.score


def score_of(length, gap):
    """Exact non-negative integer score for a chain of length/gap."""
    steps = length - 1
    if steps <= 0:
        return 0
    raw = SCORE_BASE * steps + SCORE_STEP * steps * steps - gap
    if raw < 0:
        return 0
    return raw


def chain_ok(prev_num, next_num):
    """Consecutive numbers must differ by exactly one."""
    return next_num == prev_num + 1


def tile_key(tile):
    """Total order for tiles: id ascending."""
    return (tile.tid,)


def path_key(path):
    """Leaderboard total order: score desc, head asc, length desc."""
    return (-path.score, path.head, -len(path.tiles))
