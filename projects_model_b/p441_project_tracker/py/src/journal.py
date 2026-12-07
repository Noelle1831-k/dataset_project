"""Operation history: mutation snapshots and rollback replay."""

from domain import Project


class JournalEntry:
    """One mutation together with the state that preceded it."""

    __slots__ = ("verb", "pid", "state")

    def __init__(self, verb, pid, state):
        self.verb = verb
        self.pid = pid
        self.state = state


class JournalLog:
    """Append-only list of snapshots; rollback truncates from the tail."""

    def __init__(self):
        self._entries = []

    def record(self, verb, pid, state):
        """Capture the pre-mutation state before an operation runs."""
        self._entries.append(JournalEntry(verb, pid, state))

    def depth(self):
        """Number of replayable mutations."""
        return len(self._entries)

    def last_verbs(self, count):
        """Describe the trailing entries for diagnostics."""
        tail = self._entries[max(0, len(self._entries) - count):]
        return ["%s:%s" % (entry.verb, entry.pid) for entry in tail]

    def rollback(self, count):
        """Restore the snapshot taken before the last `count` mutations."""
        if count < 1 or count > len(self._entries):
            return None
        anchor = len(self._entries) - count
        state = self._entries[anchor].state
        del self._entries[anchor:]
        return [Project(p.pid, p.title, p.owner, p.status, p.progress,
                        p.budget, p.due, p.tasks) for p in state]
