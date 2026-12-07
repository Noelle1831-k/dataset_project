"""Transaction history of pre-link board snapshots.""" 

from domain import Board


class Journal:
    """LIFO journal enabling exact undo of committed links."""

    def __init__(self):
        self.records = []

    def clear(self):
        self.records = []

    def depth(self):
        return len(self.records)

    def has_history(self):
        """Report whether at least one undo transaction exists."""
        return bool(self.records)

    def latest_chain_id(self):
        """Peek at the chain id attached to the newest snapshot."""
        if not self.records:
            return "NONE"
        return self.records[-1]["chain_id"]

    def record(self, board, chain_id):
        """Store an untouched board clone and the chain created later."""
        self.records.append({"board": board.clone(), "chain_id": chain_id})

    def replay(self, registry):
        """Restore the newest snapshot and retire its chain record."""
        entry = self.records.pop()
        registry.remove_last(entry["chain_id"])
        return entry["board"]
