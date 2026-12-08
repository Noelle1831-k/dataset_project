"""Per-hero transaction history and deterministic snapshot replay."""

from domain import copy_hero

MAX_HISTORY = 512


class JournalLog:
    """Append-only pre-action snapshots indexed by hero identifier."""

    def __init__(self):
        self.entries = {}
        self.recorded = 0

    def record(self, hero):
        """Capture a shallow copy before a successful action mutates the hero."""
        bucket = self.entries.setdefault(hero["id"], [])
        bucket.append(copy_hero(hero))
        if len(bucket) > MAX_HISTORY:
            del bucket[0]
        self.recorded += 1

    def depth(self, hero_id):
        """Return the number of replayable snapshots for a hero."""
        return len(self.entries.get(hero_id, []))

    def replay(self, hero_id, steps):
        """Pop `steps` snapshots and return the oldest popped state."""
        bucket = self.entries.get(hero_id, [])
        if steps <= 0 or steps > len(bucket):
            return None
        index = len(bucket) - steps
        snapshot = copy_hero(bucket[index])
        del bucket[index:]
        return snapshot

    def clear(self, hero_id):
        """Drop history for one hero without touching other heroes."""
        self.entries.pop(hero_id, None)
