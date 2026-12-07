"""Puzzle entities, fixed symbol sets and domain invariants."""

from dataclasses import dataclass

EMPTY = 0
SIZE = 9
BOX = 3
SYMBOLS = tuple(range(1, 10))
DIFFICULTY_GRIDS = {
    "EASY": (
        "530070000", "600195000", "098000060",
        "800060003", "400803001", "700020006",
        "060000280", "000419005", "000080079",
    ),
    "MEDIUM": (
        "000260701", "680070090", "190004500",
        "820100040", "004602900", "050003028",
        "009300074", "040050036", "703018000",
    ),
    "HARD": (
        "000000907", "000420180", "000705026",
        "800904000", "040000000", "000038000",
        "000600000", "000000000", "000000000",
    ),
}


@dataclass
class Cell:
    """A coordinate-addressed grid cell with its immutable clue flag."""

    row: int
    col: int
    value: int
    given: bool = False


def index_of(row, col):
    """Map one-based row and column coordinates to a flat index."""
    return (row - 1) * SIZE + (col - 1)


def coordinate_of(index):
    """Map a flat index back to one-based row and column coordinates."""
    return index // SIZE + 1, index % SIZE + 1


def box_of(row, col):
    """Return the zero-based 3x3 box number for a coordinate."""
    return ((row - 1) // BOX) * BOX + ((col - 1) // BOX)


def in_bounds(row, col):
    """Check that both coordinates are within 1..9."""
    return 1 <= row <= SIZE and 1 <= col <= SIZE


def valid_symbol(value):
    """Check that a symbol is one of the nine legal glyphs."""
    return 1 <= value <= SIZE


def build_cells(difficulty):
    """Construct the immutable clue layout for a difficulty preset."""
    rows = DIFFICULTY_GRIDS[difficulty]
    cells = []
    for row in range(1, SIZE + 1):
        for col in range(1, SIZE + 1):
            glyph = int(rows[row - 1][col - 1])
            cells.append(Cell(row, col, glyph, glyph != EMPTY))
    return cells
