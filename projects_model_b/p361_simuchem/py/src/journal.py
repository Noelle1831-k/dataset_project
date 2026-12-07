"""Undo journal with full-state snapshots and generation tracking."""

import copy


class JournalLog:
    """LIFO snapshot history used by the ROLLBACK command."""

    def __init__(self):
        self._entries = []
        self.revision = 0

    def record(self, registry):
        """Capture state before a successful mutation."""
        self._entries.append((self.revision, registry.clone()))
        self.revision += 1

    def depth(self):
        """Number of undoable mutations."""
        return len(self._entries)

    def can_rollback(self, steps):
        """Whether at least steps snapshots are available."""
        return steps >= 1 and steps <= len(self._entries)

    def rollback(self, steps):
        """Pop N snapshots and return the oldest restored state."""
        if not self.can_rollback(steps):
            return None, 0
        state = None
        for _ in range(steps):
            revision, state = self._entries.pop()
            self.revision = revision
        return copy.deepcopy(state), steps

    def last_action(self):
        """Revision of the newest snapshot, or minus one."""
        if not self._entries:
            return -1
        return self._entries[-1][0]
