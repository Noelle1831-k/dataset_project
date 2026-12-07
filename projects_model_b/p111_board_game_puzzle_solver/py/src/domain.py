"""Board-puzzle entities, status constants, and point invariants."""

STAGED = "STAGED"
PLAYED = "PLAYED"
ANY = "ANY"

KIND_MULTIPLIERS = {"TILE": 1, "BONUS": 2, "TRAP": -1}
KINDS = tuple(KIND_MULTIPLIERS)
MAX_ID_LEN = 16


class Piece:
    """A candidate move placed at a grid coordinate."""

    def __init__(self, piece_id, x, y, value, cost, kind):
        self.piece_id = piece_id
        self.x = x
        self.y = y
        self.value = value
        self.cost = cost
        self.kind = kind
        self.status = STAGED
        self.played_tick = 0

    def points(self):
        """Return the exact integer score this piece contributes when played."""
        return self.value * KIND_MULTIPLIERS[self.kind]

    def cell(self):
        """Return the board coordinate tuple."""
        return (self.x, self.y)

    def status_code(self):
        """Return 1 for a committed piece and 0 for a staged piece."""
        return 1 if self.status == PLAYED else 0

    def field(self, name):
        """Expose a sortable field for the query engine."""
        if name == "id":
            return self.piece_id
        if name == "x":
            return self.x
        if name == "y":
            return self.y
        if name == "value":
            return self.value
        if name == "cost":
            return self.cost
        if name == "points":
            return self.points()
        if name == "status":
            return self.status_code()
        raise ValueError("unknown field")


def check_invariants(piece, rows, cols):
    """Validate entity invariants before insertion into the repository."""
    if not (0 <= piece.x < rows and 0 <= piece.y < cols):
        raise ValueError("coordinate")
    if piece.value < 1 or piece.value > 999:
        raise ValueError("value")
    if piece.cost < 1 or piece.cost > 200:
        raise ValueError("cost")
    if piece.kind not in KIND_MULTIPLIERS:
        raise ValueError("kind")


def make_piece(piece_id, x, y, value, cost, kind):
    """Build a staged piece after primitive argument validation."""
    return Piece(piece_id, x, y, value, cost, kind)
