"""Indexed tile repository with slot uniqueness and aggregate counters."""
from domain import PLACED


class Repository:
    """Primary store keyed by piece id and by picture slot."""

    def __init__(self):
        self.by_id = {}
        self.by_slot = {}
        self.count = 0
        self.placed_count = 0

    def add(self, piece):
        """Insert a piece, returning an error code or None on success."""
        if piece.pid in self.by_id:
            return "DUPLICATE_ID"
        if piece.slot() in self.by_slot:
            return "SLOT_TAKEN"
        self.by_id[piece.pid] = piece
        self.by_slot[piece.slot()] = piece
        self.count += 1
        if piece.placed:
            self.placed_count += 1
        return None

    def get(self, pid):
        """Lookup by id, None when absent."""
        return self.by_id.get(pid)

    def at(self, row, col):
        """Lookup by slot, None when vacant."""
        return self.by_slot.get((row, col))

    def lookup(self):
        """Neighbour accessor compatible with domain.evaluate_fit."""
        return self.at

    def ids(self):
        """Ids in ascending order for deterministic traversal."""
        return sorted(self.by_id)

    def pieces(self):
        """All pieces ordered by id."""
        return [self.by_id[pid] for pid in self.ids()]

    def mark(self, piece, flag):
        """Set the placed flag while keeping the placed counter consistent."""
        if piece.placed != flag:
            self.placed_count += 1 if flag else -1
        piece.placed = flag

    def placed(self):
        """Pieces currently on the board, ordered by id."""
        return [p for p in self.pieces() if p.placed]

    def recount(self):
        """Recompute counters after a rollback replay."""
        self.placed_count = sum(1 for p in self.pieces() if p.placed)
        self.count = len(self.by_id)

    def counters(self):
        """Aggregate counts used by REPORT."""
        idle = self.count - self.placed_count
        return {"pieces": self.count, "placed": self.placed_count, "idle": idle}
