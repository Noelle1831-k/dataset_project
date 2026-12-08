"""Board entities, target patterns and matching invariants."""

SHAPES = ("SQUARE", "TRIANGLE", "CIRCLE")
MAX_ROWS = 6
MAX_COLS = 6
EXACT_POINTS = 100
PARTIAL_POINTS = 45


class DomainError(Exception):
    """A recoverable domain violation carrying a protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class Piece:
    """A placeable geometric tile."""

    __slots__ = ("id", "shape", "x", "y", "rot")

    def __init__(self, ident, shape, x, y, rot):
        self.id = ident
        self.shape = shape
        self.x = x
        self.y = y
        self.rot = rot

    def clone(self):
        """Return an independent copy for snapshots."""
        return Piece(self.id, self.shape, self.x, self.y, self.rot)


class Puzzle:
    """The immutable-size target board for one game."""

    def __init__(self, rows, cols, cells):
        if rows < 1 or cols < 1 or rows > MAX_ROWS or cols > MAX_COLS:
            raise DomainError("ARG")
        if len(cells) != rows * cols:
            raise DomainError("ARG")
        self.rows = rows
        self.cols = cols
        self.slot_shape = [None] * (rows * cols)
        self.slot_rot = [0] * (rows * cols)
        self.slots = 0
        for idx, (shape, rot) in enumerate(cells):
            if shape is None:
                continue
            if shape not in SHAPES or rot < 0 or rot > 3:
                raise DomainError("PATTERN")
            self.slot_shape[idx] = shape
            self.slot_rot[idx] = rot
            self.slots += 1

    def target_at(self, x, y):
        """Return (shape, rotation), or None for an empty target cell."""
        if x < 0 or y < 0 or x >= self.cols or y >= self.rows:
            return None
        idx = y * self.cols + x
        shape = self.slot_shape[idx]
        if shape is None:
            return None
        return shape, self.slot_rot[idx]

    def clone(self):
        """Copy the board and its target slots."""
        copy = Puzzle.__new__(Puzzle)
        copy.rows = self.rows
        copy.cols = self.cols
        copy.slot_shape = list(self.slot_shape)
        copy.slot_rot = list(self.slot_rot)
        copy.slots = self.slots
        return copy


def capacity(puzzle):
    """Maximum live pieces allowed on a board."""
    return puzzle.rows * puzzle.cols + 8


def valid_id(ident):
    """Check the 1..12 character identifier rule."""
    if not 1 <= len(ident) <= 12:
        return False
    return all(ch.isalnum() or ch == "_" for ch in ident)


def build_piece(ident, shape, x, y, rot, puzzle):
    """Validate coordinates and construct a piece."""
    if not valid_id(ident):
        raise DomainError("ID")
    if shape not in SHAPES:
        raise DomainError("SHAPE")
    if x < 0 or x >= puzzle.cols or y < 0 or y >= puzzle.rows:
        raise DomainError("BOUNDS")
    if rot < 0 or rot > 3:
        raise DomainError("ARG")
    return Piece(ident, shape, x, y, rot)


def classify(piece, puzzle):
    """Return the (points, class) fit of a piece against the target."""
    target = puzzle.target_at(piece.x, piece.y)
    if target is None:
        return 0, "OFF"
    shape, rot = target
    if shape != piece.shape:
        return 0, "MISMATCH"
    if rot == piece.rot:
        return EXACT_POINTS, "EXACT"
    return PARTIAL_POINTS, "PARTIAL"


def board_state(piece_count, exact, slots):
    """Classify the whole board as EMPTY, SOLVED or ACTIVE."""
    if piece_count == 0:
        return "EMPTY"
    if exact == slots and piece_count == slots:
        return "SOLVED"
    return "ACTIVE"
