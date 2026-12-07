"""Indexed routine repository with versioning and snapshot support."""
from domain import clone_routine

MAX_ROUTINES = 64

class Registry:
    """Stores routines in insertion order with an id index."""

    def __init__(self):
        self.routines = []
        self.by_id = {}
        self.version = 0

    def find(self, rid):
        """Return a routine by id or None."""
        return self.by_id.get(rid)

    def contains(self, rid):
        """Check whether an id is already registered."""
        return rid in self.by_id

    def add(self, routine):
        """Insert a freshly built routine."""
        self.routines.append(routine)
        self.by_id[routine.id] = routine

    def remove(self, rid):
        """Remove a routine and rebuild the id index."""
        routine = self.by_id.pop(rid, None)
        if routine is None:
            return None
        self.routines = [item for item in self.routines if item.id != rid]
        return routine

    def bump_version(self):
        """Advance the mutation version and return it."""
        self.version += 1
        return self.version

    def count(self):
        """Return the number of live routines."""
        return len(self.routines)

    def snapshot(self):
        """Capture an immutable-enough copy of repository state."""
        return {
            "version": self.version,
            "routines": [clone_routine(item) for item in self.routines],
        }

    def restore(self, snapshot):
        """Replace state from a journal snapshot."""
        self.version = snapshot["version"]
        self.routines = [clone_routine(item) for item in snapshot["routines"]]
        self.by_id = {item.id: item for item in self.routines}
