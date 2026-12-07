"""Bounded per-document snapshot history used for deterministic undo."""

MAX_HISTORY = 64


class JournalLog:
    """Stores detached pre-mutation documents keyed by entity id."""

    def __init__(self):
        self._history = {}

    def record(self, document):
        """Append a frozen snapshot and evict the oldest overflow entry."""
        bucket = self._history.setdefault(document.ident, [])
        bucket.append(document.clone())
        if len(bucket) > MAX_HISTORY:
            bucket.pop(0)
        return len(bucket)

    def rewind(self, ident, steps):
        """Pop exactly `steps` entries and return the final restoration target."""
        bucket = self._history.get(ident, [])
        if steps < 1 or len(bucket) < steps:
            raise ValueError("range")
        target = None
        for _ in range(steps):
            target = bucket.pop()
        return target

    def depth(self, ident):
        """Number of snapshots currently available for an id."""
        return len(self._history.get(ident, []))

    def forget(self, ident):
        """Clear history when an identifier is freshly registered."""
        self._history.pop(ident, None)
