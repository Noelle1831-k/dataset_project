"""Fixed-capacity mutation journal with snapshot replay support."""

from domain import JOURNAL_CAP


class JournalLog:
    """Records pre-mutation snapshots; oldest entries fall out when full."""

    def __init__(self):
        self.entries = []

    def clear(self):
        """Forget all recorded snapshots (used by INIT)."""
        self.entries = []

    def record(self, snapshot):
        """Append a pre-mutation snapshot, evicting the oldest when saturated."""
        if len(self.entries) >= JOURNAL_CAP:
            self.entries.pop(0)
        self.entries.append(snapshot)

    def available(self):
        """Number of rollback steps currently supported."""
        return len(self.entries)

    def read_back(self, steps):
        """Return the snapshot `steps` mutations back without popping."""
        if steps <= 0 or steps > len(self.entries):
            return None
        return self.entries[len(self.entries) - steps]

    def discard(self, steps):
        """Drop the newest `steps` entries after a successful rollback."""
        if steps <= 0 or steps > len(self.entries):
            return
        del self.entries[len(self.entries) - steps:]


def apply_rollback(repo, journal, n):
    """Restore the snapshot n mutations back and report the new turn count."""
    avail = journal.available()
    if n > avail:
        return "ERR ROLLBACK_RANGE n={0} available={1}".format(n, avail)
    snap = journal.read_back(n)
    if snap is None:
        return "ERR ROLLBACK_RANGE n={0} available={1}".format(n, avail)
    repo.restore(snap)
    journal.discard(n)
    return "OK ROLLBACK n={0} reverted={1} turns={2}".format(n, n, repo.turns)
