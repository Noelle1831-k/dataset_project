"""Mutation journal and snapshot replay support."""


class JournalLog:
    """Keeps the pre-image of every successful mutation."""

    def __init__(self):
        self.entries = []

    def record(self, snapshot, action):
        """Record one pre-mutation registry image."""
        self.entries.append({"before": snapshot, "action": action})

    def size(self):
        return len(self.entries)

    def rewind(self, steps):
        """Remove the last steps and return the image before that batch."""
        if steps < 1 or steps > len(self.entries):
            return None
        target = self.entries[-steps]["before"]
        del self.entries[-steps:]
        return target

    def actions(self):
        """Expose compact action labels for diagnostics and tests."""
        return [entry["action"] for entry in self.entries]
