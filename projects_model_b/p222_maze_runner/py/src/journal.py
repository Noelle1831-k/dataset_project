"""Transaction journal storing per-event snapshots for deterministic rollback."""

MOVE_EVENT = "move"
COLLECT_EVENT = "collect"


class JournalLog:
    """Append-only event log; rollback replays prior snapshots in LIFO order."""

    def __init__(self):
        self.events = []

    def clear(self):
        """Drop all history, used whenever INIT rebuilds the board."""
        self.events = []

    def size(self):
        """Number of rollbackable events currently retained."""
        return len(self.events)

    def record_move(self, row, col, steps, finished):
        """Snapshot the runner BEFORE a successful step."""
        self.events.append({
            "kind": MOVE_EVENT,
            "row": row,
            "col": col,
            "steps": steps,
            "finished": finished,
        })

    def record_collect(self, row, col, stars, distance):
        """Snapshot star counters BEFORE a successful pickup."""
        self.events.append({
            "kind": COLLECT_EVENT,
            "row": row,
            "col": col,
            "stars": stars,
            "distance": distance,
        })

    def pop_last(self):
        """Remove and return the newest event, or None when empty."""
        if not self.events:
            return None
        return self.events.pop()

    def peek_kinds(self, count):
        """Return the kinds of the newest `count` events without mutating."""
        if count <= 0 or count > len(self.events):
            return []
        return [entry["kind"] for entry in self.events[-count:]]
