"""Indexed in-memory repository for loop entities."""
from lexer import RuleError


class Registry:
    """Dictionary-backed entity store with snapshot cloning."""

    def __init__(self):
        self.loops = {}

    def add(self, loop):
        """Insert a loop, rejecting duplicate identifiers."""
        if loop.id in self.loops:
            raise RuleError("DUPLICATE")
        self.loops[loop.id] = loop

    def get(self, identifier):
        """Look up a required loop or raise a recoverable error."""
        loop = self.loops.get(identifier)
        if loop is None:
            raise RuleError("NOT_FOUND")
        return loop

    def all_loops(self):
        """Return all entities in stable identifier order."""
        return [self.loops[key] for key in sorted(self.loops)]

    def count(self):
        """Return the number of registered loops."""
        return len(self.loops)

    def snapshot(self):
        """Capture a deep copy of the complete repository state."""
        return {key: value.clone() for key, value in self.loops.items()}

    def restore(self, snapshot):
        """Replace state with an independent copy of a snapshot."""
        self.loops = {key: value.clone() for key, value in snapshot.items()}
