"""Snapshot stack and transaction journal for reversible puzzle turns."""
from domain import STATUS_ACTIVE


class JournalLog:
    """Keep pre-turn snapshots paired with post-turn history entries."""

    __slots__ = ("states", "entries")

    def __init__(self):
        self.states = []
        self.entries = []

    def clear(self):
        """Discard all snapshots and history after a reset."""
        self.states = []
        self.entries = []

    def push(self, state, entry):
        """Record one successful transaction."""
        self.states.append(state)
        self.entries.append(entry)

    def can_undo(self):
        """Return true when at least one transaction is reversible."""
        return len(self.states) > 0

    def pop(self):
        """Remove and return the newest snapshot and history entry."""
        return self.states.pop(), self.entries.pop()

    def count(self):
        """Return the number of retained history transactions."""
        return len(self.entries)

    def last(self):
        """Return the newest history entry or None when empty."""
        if not self.entries:
            return None
        return self.entries[-1]


def build_entry(turn, r1, c1, r2, c2, gain, combo, score):
    """Build one canonical, immutable-by-convention history record."""
    return {
        "turn": turn,
        "r1": r1,
        "c1": c1,
        "r2": r2,
        "c2": c2,
        "gain": gain,
        "combo": combo,
        "score": score,
        "status": STATUS_ACTIVE,
    }


def render_last(entry):
    """Render the newest entry as a single protocol summary."""
    if entry is None:
        return "-"
    return (
        "move={} at={},{}>{},{} gain={} combo={} score={}".format(
            entry["turn"], entry["r1"], entry["c1"], entry["r2"],
            entry["c2"], entry["gain"], entry["combo"], entry["score"],
        )
    )
