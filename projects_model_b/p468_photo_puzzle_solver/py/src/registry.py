"""Indexed piece repository and aggregate counters."""
import copy


class Registry:
    """Dictionary-backed pieces with a slot occupancy index."""

    def __init__(self):
        self.pieces = {}
        self.by_slot = {}

    def add(self, piece):
        """Insert a fresh piece and return it."""
        self.pieces[piece.id] = piece
        if piece.slot:
            self.by_slot[piece.slot] = piece.id
        return piece

    def find(self, pid):
        """Look up a piece by exact id."""
        return self.pieces.get(pid)

    def occupant(self, slot):
        """Return the piece currently occupying a slot, if any."""
        pid = self.by_slot.get(slot)
        return self.pieces.get(pid) if pid is not None else None

    def place(self, piece, slot, rot):
        """Move a piece, keeping the occupancy index coherent."""
        if piece.slot in self.by_slot and self.by_slot[piece.slot] == piece.id:
            del self.by_slot[piece.slot]
        piece.slot, piece.rot = slot, rot
        piece.moves += 1
        self.by_slot[slot] = piece.id
        return piece

    def snapshot(self):
        """Copy the entire collection for the undo journal."""
        return copy.deepcopy(list(self.pieces.values()))

    def restore(self, snapshot):
        """Replace the collection from a snapshot."""
        self.pieces = {p.id: copy.deepcopy(p) for p in snapshot}
        self.by_slot = {p.slot: p.id for p in self.pieces.values() if p.slot}

    def size(self):
        """Return the number of registered pieces."""
        return len(self.pieces)
