"""Bounded transaction journal and reverse snapshot replay."""


class Journal:
    """Stores before-images of successful mutations, newest last."""

    LIMIT = 64

    def __init__(self, limit=LIMIT):
        self._entries = []
        self._limit = limit

    def record(self, trip_id, before):
        if len(self._entries) >= self._limit:
            self._entries.pop(0)
        self._entries.append((trip_id, before))

    def size(self):
        return len(self._entries)

    def last_id(self):
        if not self._entries:
            return None
        return self._entries[-1][0]

    def rollback(self, count, registry):
        """Restore the last count before-images in reverse order."""
        if count <= 0:
            raise ValueError("RANGE")
        if count > len(self._entries):
            raise ValueError("EMPTY")
        for _ in range(count):
            trip_id, before = self._entries.pop()
            if before is None:
                registry.remove(trip_id)
            else:
                registry.put(before)
        return count
