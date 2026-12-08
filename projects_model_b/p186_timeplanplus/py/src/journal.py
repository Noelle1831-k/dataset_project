"""Snapshot journal supporting deterministic multi-step rollback."""
import copy


class JournalLog:
    def __init__(self):
        self.entries = []

    def record(self, registry):
        """Capture the complete pre-mutation state."""
        self.entries.append(copy.deepcopy(registry))

    def depth(self):
        """Current number of undoable mutations."""
        return len(self.entries)

    def undo(self, registry, steps):
        """Restore the state preceding the newest `steps` mutations."""
        if steps < 1 or steps > len(self.entries):
            return False
        for _ in range(steps):
            snapshot = self.entries.pop()
            registry.tasks = snapshot.tasks
            registry.habits = snapshot.habits
            registry.slots = snapshot.slots
        return True
