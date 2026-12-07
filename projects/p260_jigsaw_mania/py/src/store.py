"""Core entity containers and board indexing for Jigsaw Mania."""

EMPTY_ID = 0


class Piece:
    """A single jigsaw piece with identity, home slot and placement state."""

    __slots__ = ("pid", "home_r", "home_c", "rot", "placed", "locked")

    def __init__(self, pid, home_r, home_c):
        self.pid = pid
        self.home_r = home_r
        self.home_c = home_c
        self.rot = 0
        self.placed = -1
        self.locked = 0

    def is_correct(self):
        """Correct means home slot and unrotated orientation."""
        if self.placed < 0:
            return False
        if self.rot != 0:
            return False
        return True

    def at_home(self, rows, cols):
        """True when the piece currently sits on its own target slot."""
        if self.placed < 0:
            return False
        return self.placed == self.home_r * cols + self.home_c


class Board:
    """Board geometry plus piece table and slot occupancy index."""

    def __init__(self, rows, cols):
        self.rows = rows
        self.cols = cols
        self.total = rows * cols
        self.slots = [EMPTY_ID] * self.total
        self.pieces = []
        self._build()

    def _build(self):
        """Materialize the piece table in row-major home order."""
        pid = 1
        row = 0
        while row < self.rows:
            col = 0
            while col < self.cols:
                self.pieces.append(Piece(pid, row, col))
                pid += 1
                col += 1
            row += 1

    def index_of(self, row, col):
        """Flat slot index for a coordinate pair, or -1 when out of range."""
        if row < 0 or col < 0:
            return -1
        if row >= self.rows or col >= self.cols:
            return -1
        return row * self.cols + col

    def get_piece(self, pid):
        """Lookup by id; returns None for unknown ids."""
        if pid < 1 or pid > self.total:
            return None
        return self.pieces[pid - 1]

    def slot_owner(self, row, col):
        """Piece id occupying the slot, or 0 when empty/out of range."""
        idx = self.index_of(row, col)
        if idx < 0:
            return 0
        return self.slots[idx]

    def is_empty_slot(self, row, col):
        """Occupancy predicate used by placement validation."""
        return self.slot_owner(row, col) == EMPTY_ID

    def placed_count(self):
        """Number of pieces currently sitting somewhere on the board."""
        count = 0
        for piece in self.pieces:
            if piece.placed >= 0:
                count += 1
        return count

    def correct_count(self):
        """Number of pieces that are home and unrotated."""
        count = 0
        for piece in self.pieces:
            if piece.is_correct():
                count += 1
        return count

    def rotation_sum(self):
        """Sum of all rotation values, used by STATS reporting."""
        total = 0
        for piece in self.pieces:
            total += piece.rot
        return total

    def detach(self, pid):
        """Clear a piece from its slot, keeping the piece record intact."""
        piece = self.get_piece(pid)
        if piece is None:
            return False
        if piece.placed >= 0:
            self.slots[piece.placed] = EMPTY_ID
            piece.placed = -1
        return True

    def attach(self, pid, row, col):
        """Bind a piece to a slot after the caller validated occupancy."""
        piece = self.get_piece(pid)
        idx = self.index_of(row, col)
        if piece is None or idx < 0:
            return False
        self.detach(pid)
        piece.placed = idx
        self.slots[idx] = pid
        return True
