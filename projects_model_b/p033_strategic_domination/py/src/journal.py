"""Post-mutation snapshot log and bounded rollback replay."""
from domain import MAX_HISTORY, clone_territory


class JournalLog:
    """Stores complete campaign states, oldest-first, bounded to 64 entries."""

    def __init__(self):
        self.snapshots = []

    def push(self, items, round_number):
        saved = [clone_territory(item) for item in items]
        self.snapshots.append((round_number, saved))
        if len(self.snapshots) > MAX_HISTORY:
            self.snapshots.pop(0)

    def size(self):
        return len(self.snapshots)

    def rollback(self, steps):
        """Restore the snapshot `steps` back and discard later snapshots."""
        if steps < 1 or steps >= len(self.snapshots):
            return None
        index = len(self.snapshots) - 1 - steps
        round_number, items = self.snapshots[index]
        restored = [clone_territory(item) for item in items]
        self.snapshots = self.snapshots[:index + 1]
        return round_number, restored
