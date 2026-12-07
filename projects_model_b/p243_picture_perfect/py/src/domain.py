"""Domain entities, rotation geometry, fit scoring and state constants."""

IDLE = "idle"
PLACED = "placed"
ROT_MAX = 3
FIT_MIN = 0
FIT_MAX = 100
BOARD_LIMIT = 49
GRADE_CUTS = (25, 50, 75)
EDGE_MATCH = 25
EDGE_CLASH = -15
SIDES = ("top", "right", "bottom", "left")


class Piece:
    """One puzzle tile: a fixed slot, four edge codes and a rotation state."""

    __slots__ = ("pid", "row", "col", "edges", "rot", "placed", "fit")

    def __init__(self, pid, row, col, edges):
        self.pid = pid
        self.row = row
        self.col = col
        self.edges = tuple(edges)
        self.rot = 0
        self.placed = False
        self.fit = 0

    def state(self):
        """Canonical state token used by FILTER and INSPECT style output."""
        return PLACED if self.placed else IDLE

    def slot(self):
        """Slot tuple for registry indexing and slot sort ordering."""
        return (self.row, self.col)

    def edge_on(self, side):
        """Effective edge code after clockwise quarter turns."""
        return self.edges[(side - self.rot) % 4]


def build_piece(pid, row, col, edges):
    """Entity builder enforcing the structural domain invariants."""
    if len(edges) != 4:
        raise ValueError("edge quartet required")
    if not (1 <= pid <= 9999 and 0 <= row <= BOARD_LIMIT and 0 <= col <= BOARD_LIMIT):
        raise ValueError("piece bounds violated")
    for code in edges:
        if not 0 <= code <= 9:
            raise ValueError("edge code out of range")
    return Piece(pid, row, col, edges)


def opposite(side):
    """Opposite side index."""
    return (side + 2) % 4


def neighbour_slot(row, col, side):
    """Orthogonal neighbour slot, or None when it falls off the board."""
    if side == 0:
        row -= 1
    elif side == 1:
        col += 1
    elif side == 2:
        row += 1
    else:
        col -= 1
    if row < 0 or col < 0 or row > BOARD_LIMIT or col > BOARD_LIMIT:
        return None
    return (row, col)


def evaluate_fit(piece, lookup):
    """Score a placed tile against placed orthogonal neighbours, clamped 0..100."""
    total = 0
    for side in range(4):
        slot = neighbour_slot(piece.row, piece.col, side)
        if slot is None:
            continue
        other = lookup(slot[0], slot[1])
        if other is None or not other.placed:
            continue
        if piece.edge_on(side) == other.edge_on(opposite(side)):
            total += EDGE_MATCH
        else:
            total += EDGE_CLASH
    if total < FIT_MIN:
        return FIT_MIN
    if total > FIT_MAX:
        return FIT_MAX
    return total


def grade_of(fit):
    """Coarse policy band 0..3 for a fit score."""
    band = 0
    for cut in GRADE_CUTS:
        if fit >= cut:
            band += 1
    return band


def snapshot(piece):
    """Immutable before-image used by the journal for rollback replay."""
    return (piece.pid, piece.rot, piece.placed, piece.fit)


def restore(piece, before):
    """Re-apply a snapshot onto the live entity."""
    piece.rot = before[1]
    piece.placed = before[2]
    piece.fit = before[3]
