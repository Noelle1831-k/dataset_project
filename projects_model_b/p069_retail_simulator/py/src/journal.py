"""Snapshot history and rollback replay for the store simulation."""

from domain import DomainError, StoreState


class JournalLog:
    """A stack of immutable state snapshots plus compact transaction labels."""

    def __init__(self):
        self._states = []
        self._labels = []
        self.events = 0

    def reset(self, state, label):
        """Start a fresh lineage rooted at the supplied state."""
        self._states = [state.clone()]
        self._labels = [label]
        self.events = 1

    def record(self, state, label):
        """Append a snapshot after a successful mutating command."""
        self._states.append(state.clone())
        self._labels.append(label)
        self.events += 1

    def depth(self):
        """Return how many undo operations are currently available."""
        if not self._states:
            return 0
        return len(self._states) - 1

    def rollback(self, steps):
        """Return the state `steps` transitions back and drop newer snapshots."""
        if not self._states or steps > self.depth():
            raise DomainError("ERR HISTORY")
        index = len(self._states) - steps - 1
        restored = self._states[index].clone()
        self._states = self._states[: index + 1]
        self._labels = self._labels[: index + 1]
        self.events = len(self._states)
        return restored

    def last_label(self):
        """Return the most recent accepted transaction name."""
        if not self._labels:
            return "NONE"
        return self._labels[-1]
