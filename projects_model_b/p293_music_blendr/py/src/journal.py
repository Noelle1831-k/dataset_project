"""Bounded mutation history and deterministic rollback replay."""

HISTORY_LIMIT = 100


class JournalLog:
    """Stores one pre-mutation snapshot per successful state change."""

    def __init__(self, limit=HISTORY_LIMIT):
        self._limit = limit
        self._states = []

    def checkpoint(self, repository):
        if len(self._states) >= self._limit:
            self._states.pop(0)
        self._states.append(repository.export_state())

    def depth(self):
        return len(self._states)

    def rollback(self, repository, steps):
        """Undo up to steps mutations and return the number restored."""
        if not self._states:
            return 0
        undone = 0
        while undone < steps and self._states:
            state = self._states.pop()
            repository.restore_state(state)
            undone += 1
        return undone
