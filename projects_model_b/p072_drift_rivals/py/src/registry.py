"""Indexed in-memory repository for drift rivals."""

from lexer import CommandError


class Registry:
    """A small identifier-indexed store with aggregate counters."""

    def __init__(self):
        self.rivals = {}

    def add(self, rival):
        """Insert a new rival, rejecting an existing identifier."""
        key = rival["id"]
        if key in self.rivals:
            raise CommandError("DUPLICATE")
        self.rivals[key] = rival

    def find(self, rival_id):
        """Return a rival or raise NOT_FOUND."""
        rival = self.rivals.get(rival_id)
        if rival is None:
            raise CommandError("NOT_FOUND")
        return rival

    def remove(self, rival_id):
        """Delete a rival, preserving the not-found policy."""
        self.find(rival_id)
        del self.rivals[rival_id]

    def snapshot(self):
        """Copy every entity so journal snapshots remain isolated."""
        return {key: dict(value) for key, value in self.rivals.items()}

    def restore(self, snapshot):
        """Replace current state with a previously captured snapshot."""
        self.rivals = {key: dict(value) for key, value in snapshot.items()}

    def size(self):
        return len(self.rivals)

    def run_total(self):
        return sum(rival["runs"] for rival in self.rivals.values())

    def score_total(self):
        return sum(rival["total"] for rival in self.rivals.values())
