"""Mutation history and deterministic reverse replay."""


class JournalLog:
    """Stores before/after route snapshots for successful mutations."""

    def __init__(self):
        self._entries = []

    def record(self, before, after):
        self._entries.append((before, after))

    def size(self):
        return len(self._entries)

    def rollback(self, registry, steps):
        """Replay up to steps entries in reverse order."""
        done = 0
        while done < steps and self._entries:
            before, after = self._entries.pop()
            if before is None:
                registry.remove(after.route_id)
            else:
                registry.put(before)
            done += 1
        return done
