"""Bounded transaction history with snapshot recording and rewind."""
from domain import DomainError, HISTORY_LIMIT, ST_EMPTY, ST_BAD_ARG


class JournalLog:
    """A bounded stack of complete pre-mutation simulation snapshots."""

    def __init__(self, capacity=HISTORY_LIMIT):
        self._entries = []
        self._capacity = capacity

    def record(self, bodies, meta):
        """Push a snapshot, dropping the oldest once capacity is reached."""
        entry = {"bodies": list(bodies), "meta": dict(meta)}
        self._entries.append(entry)
        if len(self._entries) > self._capacity:
            del self._entries[0]

    def size(self):
        """Number of snapshots currently retained."""
        return len(self._entries)

    def rewind(self, count):
        """Pop and return the snapshot before the nth last mutation."""
        if count < 1 or count > HISTORY_LIMIT:
            raise DomainError(ST_BAD_ARG, "bad rollback count")
        if count > len(self._entries):
            raise DomainError(ST_EMPTY, "journal empty")
        index = len(self._entries) - count
        entry = self._entries[index]
        del self._entries[index:]
        return entry
