"""Indexed repository for movable blocks."""

from domain import MAX_BLOCKS


class Registry:
    """Block store with both id and cell lookups."""

    def __init__(self):
        self.blocks = {}
        self.cells = {}
        self.next_id = 1

    def add(self, row, col):
        """Insert a block at a known-empty cell and return its stable id."""
        if len(self.blocks) >= MAX_BLOCKS or (row, col) in self.cells:
            return None
        block_id = self.next_id
        self.next_id += 1
        self.blocks[block_id] = (row, col)
        self.cells[(row, col)] = block_id
        return block_id

    def at(self, row, col):
        """Return the occupying block id, or None."""
        return self.cells.get((row, col))

    def position(self, block_id):
        """Look up a block position by id."""
        return self.blocks.get(block_id)

    def count(self):
        """Number of live blocks."""
        return len(self.blocks)

    def all_ids(self):
        """Ordered ids for deterministic reporting."""
        return sorted(self.blocks.keys())

    def move_chain(self, block_ids, dr, dc):
        """Translate a contiguous chain while rebuilding the cell index."""
        for block_id in block_ids:
            old = self.blocks[block_id]
            if old in self.cells:
                del self.cells[old]
        for block_id in block_ids:
            pos = self.blocks[block_id]
            self.blocks[block_id] = (pos[0] + dr, pos[1] + dc)
        for block_id in block_ids:
            pos = self.blocks[block_id]
            self.cells[pos] = block_id

    def snapshot(self):
        """Immutable tuple form used by the journal."""
        return (self.next_id, tuple((i, self.blocks[i]) for i in self.blocks))

    def restore(self, snap):
        """Rebuild both indexes from a prior snapshot."""
        next_id, rows = snap
        self.blocks = {}
        self.cells = {}
        self.next_id = next_id
        for block_id, pos in rows:
            self.blocks[block_id] = (pos[0], pos[1])
            self.cells[(pos[0], pos[1])] = block_id
