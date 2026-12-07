"""Undo journal: snapshots before successful mutations and replay by depth."""

from registry import Registry


class JournalLog:
    """A stack of full registry snapshots used by the ROLLBACK command."""

    def __init__(self):
        self.snapshots = []

    def record(self, registry):
        """Capture state immediately before a successful mutation."""
        self.snapshots.append(registry.clone())

    def depth(self):
        """Return the number of undoable mutations."""
        return len(self.snapshots)

    def rollback(self, steps):
        """Restore a prior snapshot, dropping the undone history tail."""
        if len(self.snapshots) < 1:
            return None
        if steps < 1 or steps > self.depth():
            return None
        target = self.snapshots[-steps]
        del self.snapshots[-steps:]
        if not isinstance(target, Registry):
            return None
        return target
