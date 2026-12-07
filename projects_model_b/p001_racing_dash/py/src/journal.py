"""Transaction snapshots and undo replay."""

from domain import race_from_record


class JournalLog:
    """Bounded-by-convention stack of complete pre-command snapshots."""

    def __init__(self):
        self.history = []

    def clear(self):
        """Discard all replay points, as required by INIT."""
        self.history = []

    def record(self, race, registry):
        """Capture race and car state before a validated mutation."""
        self.history.append({
            "race": dict(race.__dict__),
            "cars": registry.snapshot(),
        })

    def size(self):
        """Return the number of available undo steps."""
        return len(self.history)

    def undo(self, steps, race, registry):
        """Restore state preceding the last `steps` mutations."""
        if steps < 1 or steps > len(self.history):
            return race, "EMPTY_HISTORY"
        snapshot = self.history[-steps]
        del self.history[-steps:]
        registry.restore(snapshot["cars"])
        restored = race_from_record(dict(snapshot["race"]))
        return restored, None
