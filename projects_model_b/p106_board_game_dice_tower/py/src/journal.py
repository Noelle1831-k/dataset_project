"""Transaction snapshots and rollback replay."""


class JournalLog:
    """LIFO snapshots taken immediately before each ROLL."""

    def __init__(self):
        self.snapshots = []

    def clear(self):
        self.snapshots = []

    def record(self, registry, sequence, next_roll):
        """Capture the active shape without cloning immutable roll objects."""
        snapshot = {
            "ordered": list(registry.ordered),
            "players": dict(registry.players),
            "next_player": registry.next_player,
            "sequence": sequence,
            "next_roll": next_roll,
        }
        self.snapshots.append(snapshot)
        return len(self.snapshots)

    def rollback(self, count, registry):
        """Remove count recent snapshots and restore the prior state."""
        removed = 0
        sequence = 0
        next_roll = 1
        while removed < count and self.snapshots:
            snapshot = self.snapshots.pop()
            sequence = snapshot["sequence"]
            next_roll = snapshot["next_roll"]
            registry.restore(
                snapshot["ordered"],
                snapshot["players"],
                snapshot["next_player"],
                sequence,
                next_roll,
            )
            removed += 1
        return removed, sequence, next_roll

    def depth(self):
        return len(self.snapshots)
