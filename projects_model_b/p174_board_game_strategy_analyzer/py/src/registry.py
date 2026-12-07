"""Indexed repository for strategy entities."""
class Registry:
    """Dictionary-backed repository with immutable snapshots."""
    def __init__(self):
        self.items = {}
    def get(self, sid):
        """Look up a strategy or return None."""
        return self.items.get(sid)
    def put(self, item):
        """Insert or replace a validated strategy."""
        self.items[item["id"]] = item
    def remove(self, sid):
        """Delete a known strategy."""
        del self.items[sid]
    def all(self):
        """Return records in deterministic id order."""
        return [self.items[k] for k in sorted(self.items)]
    def count(self):
        return len(self.items)
    def snapshot(self):
        """Copy full state for journal retention."""
        return [dict(item) for item in self.all()]
    def restore(self, rows):
        """Replace state with a prior snapshot."""
        self.items = {}
        for row in rows:
            self.items[row["id"]] = dict(row)
    def totals(self):
        """Aggregate game and win counters."""
        games = sum(item["games"] for item in self.items.values())
        wins = sum(item["wins"] for item in self.items.values())
        return games, wins
