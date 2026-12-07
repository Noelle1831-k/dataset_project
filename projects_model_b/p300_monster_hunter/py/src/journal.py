"""Per-hunter transaction journal and deterministic snapshot replay."""
from lexer import LexError


class JournalLog:
    """Stores pre-mutation snapshots for all state-changing commands."""

    def __init__(self):
        self.entries = []

    def record(self, hunter, kind, score_delta=0):
        """Append a snapshot taken before the caller mutates the hunter."""
        self.entries.append(
            {
                "hunter_id": hunter["id"],
                "kind": kind,
                "delta": score_delta,
                "snapshot": dict(hunter),
            }
        )

    def count_for(self, hunter_id):
        total = 0
        for entry in self.entries:
            if entry["hunter_id"] == hunter_id:
                total += 1
        return total

    def rollback(self, hunter, steps):
        """Restore the snapshot before the selected mutation and trim history."""
        matches = [
            index
            for index, entry in enumerate(self.entries)
            if entry["hunter_id"] == hunter["id"]
        ]
        if not matches:
            raise LexError("NO_HISTORY")
        actual = min(steps, len(matches))
        target = matches[len(matches) - actual]
        snapshot = self.entries[target]["snapshot"]
        hunter.clear()
        hunter.update(snapshot)
        hunter_id = hunter["id"]
        removed = 0
        kept = []
        for index, entry in enumerate(self.entries):
            if index >= target and entry["hunter_id"] == hunter_id:
                removed += 1
                continue
            kept.append(entry)
        self.entries = kept
        return actual, removed

    def score_gains(self, hunter_id=None):
        """Return score deltas from hunt entries, optionally per hunter."""
        gains = []
        for entry in self.entries:
            if entry["kind"] != "HUNT":
                continue
            if hunter_id is not None and entry["hunter_id"] != hunter_id:
                continue
            gains.append(entry["delta"])
        return gains
