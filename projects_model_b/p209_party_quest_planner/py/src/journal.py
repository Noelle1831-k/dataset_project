"""Successful-command journal, snapshots, and rollback replay."""
from domain import clone_state

MAX_HISTORY = 80


class JournalLog:
    """Keep a baseline state plus one snapshot per successful mutation."""

    def __init__(self):
        self.snapshots = []
        self.entries = []
        self.seq = 0

    def reset(self, state):
        """Anchor the journal to an initial, undoable baseline."""
        self.snapshots = [clone_state(state)]
        self.entries = []
        self.seq = 0

    def record(self, state, command, note):
        """Append a successful operation and its post-state snapshot."""
        self.seq += 1
        self.entries.append({"seq": self.seq, "tick": state.tick,
                             "command": command, "note": note})
        self.snapshots.append(clone_state(state))
        if len(self.snapshots) > MAX_HISTORY:
            self.snapshots.pop(0)
            self.entries.pop(0)

    def depth(self):
        """Return how many successful operations can be undone."""
        return max(0, len(self.snapshots) - 1)

    def rollback(self, steps):
        """Restore a prior snapshot; return (state, error_code, tick)."""
        if steps < 1 or steps > self.depth():
            return None, "ROLLBACK_RANGE", 0
        keep = len(self.snapshots) - 1 - steps
        restored = clone_state(self.snapshots[keep])
        self.snapshots = self.snapshots[:keep + 1]
        self.entries = self.entries[:keep]
        self.seq = len(self.entries)
        return restored, None, restored.tick

    def history_rows(self, limit=None):
        """Return newest-last journal rows, optionally truncated."""
        rows = [dict(item) for item in self.entries]
        if limit is not None and limit < len(rows):
            rows = rows[len(rows) - limit:]
        return rows
