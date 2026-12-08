"""Indexed progression repository and aggregate accessors."""


class Registry:
    """Owns live loop records keyed by identifier."""

    def __init__(self):
        self._loops = {}

    def exists(self, loop_id):
        return loop_id in self._loops

    def get(self, loop_id):
        return self._loops.get(loop_id)

    def insert(self, loop):
        """Store a newly created loop, preserving the indexed lookup."""
        self._loops[loop["id"]] = loop

    def replace(self, loop):
        """Replace a loop record after a journal replay."""
        self._loops[loop["id"]] = loop

    def all_loops(self):
        """Return every live loop in identifier order."""
        return [self._loops[key] for key in sorted(self._loops)]

    def loop_count(self):
        return len(self._loops)

    def chord_count(self):
        """Count populated slots across the repository."""
        total = 0
        for loop in self._loops.values():
            total += len(loop["chords"])
        return total
