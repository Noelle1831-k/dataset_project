"""Indexed repository for skill records."""


class Repository:
    """Primary-key map with aggregate counters and state snapshots."""

    def __init__(self):
        self.items = {}

    def add(self, record):
        self.items[record.sid] = record

    def get(self, sid):
        return self.items.get(sid)

    def remove(self, sid):
        self.items.pop(sid, None)

    def all(self):
        return list(self.items.values())

    def count(self):
        return len(self.items)

    def snapshot(self):
        """Collect deep entity copies for the journal."""
        return {sid: record.copy() for sid, record in self.items.items()}

    def restore(self, state):
        """Replace repository contents from a copied snapshot."""
        self.items = {sid: record.copy() for sid, record in state.items()}
