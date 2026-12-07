"""Snapshot journal and exact rollback replay support."""

import copy


class JournalEntry:
    """One immutable revision of the complete engine state."""

    def __init__(self, step, label, registry, parties):
        self.step = step
        self.label = label
        self.registry = registry
        self.parties = parties


class Journal:
    """A linear revision log whose snapshots can be restored exactly."""

    def __init__(self):
        self.entries = []

    def record(self, registry, parties, label):
        """Capture the post-operation state at the next revision number."""
        if self.entries:
            step = self.entries[-1].step + 1
        else:
            step = 0
        snapshot = JournalEntry(
            step, label, copy.deepcopy(registry), copy.deepcopy(parties)
        )
        self.entries.append(snapshot)
        return step

    def restore(self, step):
        """Restore a revision and discard all later history."""
        for index, entry in enumerate(self.entries):
            if entry.step == step:
                del self.entries[index + 1:]
                return copy.deepcopy(entry.registry), copy.deepcopy(entry.parties)
        raise ValueError("missing snapshot")

    def current_step(self):
        """Latest recorded revision number."""
        return self.entries[-1].step if self.entries else 0

    def size(self):
        """Number of retained snapshots."""
        return len(self.entries)
