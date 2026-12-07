"""Entity containers, slot indexing and engine state for Picture Perfect."""


class Piece:
    """One scrambled tile with a target slot, orientation and tone."""

    __slots__ = ("pid", "trow", "tcol", "base", "rot", "tone", "pr", "pc")

    def __init__(self, pid, trow, tcol, base, tone):
        self.pid = pid
        self.trow = trow
        self.tcol = tcol
        self.base = base
        self.rot = base
        self.tone = tone
        self.pr = -1
        self.pc = -1

    def snapshot(self):
        """Capture the full mutable record for history replay."""
        return (self.pid, self.trow, self.tcol, self.base,
                self.rot, self.tone, self.pr, self.pc)


class Store:
    """Board dimensions, piece map, slot occupancy and undo stack."""

    def __init__(self):
        self.rows = 0
        self.cols = 0
        self.initialized = False
        self.pieces = {}
        self.slots = {}
        self.history = []
        self.init_count = 0

    def reset(self):
        """Drop every piece, slot marker and pending action."""
        self.rows = 0
        self.cols = 0
        self.initialized = False
        self.pieces = {}
        self.slots = {}
        self.history = []
        self.init_count = 0

    def capacity(self):
        """The image has exactly rows*cols tile slots."""
        return self.rows * self.cols

    def slot_key(self, row, col):
        return row * 64 + col

    def occupant(self, row, col):
        return self.slots.get(self.slot_key(row, col))

    def is_free(self, row, col):
        return self.slot_key(row, col) not in self.slots

    def in_bounds(self, row, col):
        return 0 <= row < self.rows and 0 <= col < self.cols

    def attach(self, piece):
        self.pieces[piece.pid] = piece

    def detach(self, pid):
        piece = self.pieces.get(pid)
        if piece is None:
            return None
        if piece.pr >= 0:
            self.slots.pop(self.slot_key(piece.pr, piece.pc), None)
            piece.pr = -1
            piece.pc = -1
        del self.pieces[pid]
        return piece

    def place_at(self, piece, row, col):
        self.slots[self.slot_key(row, col)] = piece.pid
        piece.pr = row
        piece.pc = col

    def unplace(self, piece):
        if piece.pr >= 0:
            self.slots.pop(self.slot_key(piece.pr, piece.pc), None)
            piece.pr = -1
            piece.pc = -1

    def restore_piece(self, snap):
        """Rebuild a removed piece from its snapshot tuple."""
        piece = Piece(snap[0], snap[1], snap[2], snap[3], snap[5])
        piece.rot = snap[4]
        self.attach(piece)
        if snap[6] >= 0 and self.is_free(snap[6], snap[7]):
            self.place_at(piece, snap[6], snap[7])
        return piece
