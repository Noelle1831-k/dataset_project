"""Indexed block repository with ordered iteration and aggregate counters."""
from domain import Block

class Registry:
    """Stores every block id, including removed tombstones."""
    def __init__(self):
        self._blocks = {}
        self._order = []

    def clear(self):
        """Drop all indexed records."""
        self._blocks = {}
        self._order = []

    def add(self, block):
        """Insert a new unique block."""
        self._blocks[block.block_id] = block
        self._order.append(block.block_id)

    def has(self, block_id):
        """Return whether an id has ever been registered."""
        return block_id in self._blocks

    def find(self, block_id):
        """Look up a block by id, or return None."""
        return self._blocks.get(block_id)

    def all(self):
        """Return blocks in insertion order."""
        return [self._blocks[bid] for bid in self._order]

    def placed(self):
        """Return only currently placed blocks."""
        return [b for b in self.all() if b.status == "placed"]

    def coverage(self):
        """Count occupied unit cells."""
        return sum(b.area for b in self.placed())

    def placed_count(self):
        """Count active blocks."""
        return sum(1 for b in self._blocks.values() if b.status == "placed")

    def removed_count(self):
        """Count tombstoned blocks."""
        return sum(1 for b in self._blocks.values() if b.status == "removed")

    def occupied(self, ignore_id=None):
        """Build the set of occupied cells, optionally excluding one block."""
        cells = set()
        for block in self.placed():
            if block.block_id == ignore_id:
                continue
            from domain import footprint
            cells.update(footprint(block.kind, block.rot, block.row, block.col))
        return cells

    def restore(self, blocks):
        """Replace the repository from a snapshot block list."""
        self._blocks = {}
        self._order = []
        for block in blocks:
            copy = Block(block.block_id, block.kind, block.rot, block.row, block.col, block.status)
            self.add(copy)
