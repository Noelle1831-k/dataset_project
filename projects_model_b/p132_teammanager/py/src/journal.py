"""Rollback journal and snapshot replay for club mutations."""

from domain import DomainIssue, GameState


class JournalEntry:
    """A labeled state captured immediately before a mutation."""

    def __init__(self, label, state):
        self.label = label
        self.state = state.clone()


class Journal:
    """A bounded-in-practice stack of reversible state snapshots."""

    def __init__(self):
        self.entries = []

    def clear(self):
        self.entries = []

    def length(self):
        return len(self.entries)

    def record(self, label, state):
        self.entries.append(JournalEntry(label, state))

    def rewind(self, steps):
        if steps <= 0 or steps > len(self.entries):
            raise DomainIssue("NO_HISTORY")
        target = len(self.entries) - steps
        restored = self.entries[target].state.clone()
        del self.entries[target:]
        return restored

    def last_label(self):
        if not self.entries:
            return ""
        return self.entries[-1].label
