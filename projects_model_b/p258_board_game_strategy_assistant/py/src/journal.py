"""Transactional snapshots and deterministic rollback replay."""

from dataclasses import dataclass


@dataclass
class JournalEntry:
    """A pre-mutation state image with a human-readable label."""

    label: str
    state: dict


class JournalLog:
    """Append-only history that can be rewound by whole operations."""

    def __init__(self):
        self.entries = []

    def clear(self):
        """Drop all snapshots, normally when a scenario is initialized."""
        self.entries = []

    def record(self, label, state):
        """Capture state immediately before a successful mutation."""
        self.entries.append(JournalEntry(label, state))

    def depth(self):
        """Number of currently replayable mutations."""
        return len(self.entries)

    def rewind(self, steps):
        """Return the target image and discard the replayed suffix."""
        if steps < 1 or steps > len(self.entries):
            return None
        index = len(self.entries) - steps
        entry = self.entries[index]
        del self.entries[index:]
        return entry

    def labels(self):
        """Expose the ordered mutation labels for diagnostics."""
        return [entry.label for entry in self.entries]

    def last_label(self):
        """Return the newest mutation label or None when empty."""
        if not self.entries:
            return None
        return self.entries[-1].label

    def drop_oldest(self, count=1):
        """Retain bounded memory by discarding the oldest snapshots."""
        if count <= 0:
            return
        del self.entries[:count]
