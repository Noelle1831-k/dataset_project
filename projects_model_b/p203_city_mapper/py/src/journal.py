"""Snapshot journal used by the transactional rollback command."""
from domain import CityError

MAX_DEPTH = 1200


class JournalLog:
    """Bounded stack of full registry snapshots."""

    def __init__(self):
        self._states = []

    def reset(self, state):
        self._states = [state]

    def record(self, state):
        self._states.append(state)
        if len(self._states) > MAX_DEPTH:
            del self._states[0]

    def depth(self):
        return len(self._states) - 1

    def rollback(self, steps):
        """Restore the snapshot N mutations back and return it."""
        if steps < 1 or steps > self.depth():
            raise CityError("EMPTY")
        target = self._states[-steps - 1]
        del self._states[-steps:]
        return target
