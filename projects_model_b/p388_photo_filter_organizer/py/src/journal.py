"""Transaction journal: snapshots, append bookkeeping and rollback replay."""

from registry import clone


class JournalLog:
    """Ordered stack of pre-images used to replay state backwards."""

    def __init__(self):
        self.entries = []

    def depth(self):
        """Return the number of replayable entries."""
        return len(self.entries)

    def record(self, fid, previous):
        """Append a pre-image snapshot before a mutation is applied."""
        self.entries.append({"fid": fid, "prev": clone(previous)})

    def replay(self, registry, steps):
        """Undo up to `steps` entries, returning the count actually applied."""
        applied = 0
        while applied < steps and self.entries:
            entry = self.entries.pop()
            registry.restore(entry["fid"], clone(entry["prev"]))
            applied += 1
        return applied

    def clear(self):
        """Drop every entry, used when state is otherwise discarded."""
        self.entries = []


def truncate(journal, limit):
    """Keep at most `limit` journal entries, discarding the oldest."""
    if limit < 0:
        return 0
    dropped = 0
    while len(journal.entries) > limit:
        journal.entries.pop(0)
        dropped += 1
    return dropped
