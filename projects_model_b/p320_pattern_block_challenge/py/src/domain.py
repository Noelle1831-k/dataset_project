"""Board geometry, block definitions, and normalized entity construction."""
from dataclasses import dataclass, field

LEVEL_MIN = 1
LEVEL_MAX = 18
KIND_AREA = {"tri": 1, "rhom": 2, "trap": 3, "hex": 6}
BASE_CELLS = {
    "tri": [(0, 0)],
    "rhom": [(0, 0), (0, 1)],
    "trap": [(0, 0), (0, 1), (1, 0)],
    "hex": [(0, 0), (0, 1), (0, 2), (1, 0), (1, 1), (1, 2)],
}
STATUS_VALUES = {"placed", "removed"}
SORT_VALUES = {"id", "area", "kind", "pos"}

@dataclass
class Block:
    """A registered pattern block, including removed tombstones."""
    block_id: int
    kind: str
    rot: int
    row: int
    col: int
    status: str = "placed"
    area: int = field(init=False)

    def __post_init__(self):
        self.area = KIND_AREA[self.kind]

def level_shape(level):
    """Return the rectangular target dimensions for a level."""
    rows = 4 + (level - 1) // 3
    cols = 4 + (level - 1) % 3
    return rows, cols

def normalize(cells):
    """Shift a footprint so its minimum row and column are zero."""
    min_row = min(r for r, _ in cells)
    min_col = min(c for _, c in cells)
    return [(r - min_row, c - min_col) for r, c in cells]

def rotate_offsets(kind, rot):
    """Return normalized cells after clockwise quarter turns."""
    cells = list(BASE_CELLS[kind])
    for _ in range(rot):
        max_row = max(r for r, _ in cells)
        cells = normalize([(c, max_row - r) for r, c in cells])
    return cells

def footprint(kind, rot, row, col):
    """Translate a rotated footprint to an absolute board anchor."""
    return [(row + r, col + c) for r, c in rotate_offsets(kind, rot)]

def block_area(kind):
    """Return the unit-cell area of a block kind."""
    return KIND_AREA[kind]

def make_block(block_id, kind, rot, row, col):
    """Build a placed block entity."""
    return Block(block_id, kind, rot, row, col, "placed")

def is_fit(cells, rows, cols):
    """Check that every cell remains inside the rectangular target."""
    return all(0 <= r < rows and 0 <= c < cols for r, c in cells)

def first_empty(rows, cols, occupied):
    """Find the row-major first uncovered target cell, or None."""
    for row in range(rows):
        for col in range(cols):
            if (row, col) not in occupied:
                return row, col
    return None
