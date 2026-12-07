"""Domain entities: directions, arrows, status constants and invariants."""

DIRS = ("U", "R", "D", "L")
DX = (0, 1, 0, -1)
DY = (-1, 0, 1, 0)
MIN_SIZE = 2
MAX_SIZE = 16
MAX_ARROWS = 64
RUNNING = "RUNNING"
COMPLETE = "COMPLETE"
STUCK = "STUCK"


class Arrow:
    """A single rotatable direction token pinned to one grid cell."""

    __slots__ = ("ident", "x", "y", "dir")

    def __init__(self, ident, x, y, dir_index):
        self.ident = ident
        self.x = x
        self.y = y
        self.dir = dir_index

    def cell(self):
        return (self.x, self.y)

    def delta(self):
        return (DX[self.dir], DY[self.dir])

    def key(self):
        return (self.ident,)


def dir_index(raw):
    """Map a direction token to its 0..3 index, or None."""
    for idx, name in enumerate(DIRS):
        if raw == name:
            return idx
    return None


def dir_name(index):
    """Map a 0..3 index back to its canonical direction token."""
    return DIRS[index % 4]


def rotate_index(index, steps):
    """Rotate a direction clockwise by a non-negative step count."""
    return (index + steps) % 4


def valid_cell(size, x, y):
    """True when (x, y) lies inside a size x size board."""
    return 0 <= x < size and 0 <= y < size


def manhattan(ax, ay, bx, by):
    """Non-negative taxi-cab distance between two cells."""
    return abs(ax - bx) + abs(ay - by)


def build_arrow(ident, x, y, dir_index):
    """Entity builder with an explicit invariant guard."""
    if not 0 <= dir_index < 4:
        return None
    return Arrow(ident, x, y, dir_index)
