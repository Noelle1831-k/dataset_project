"""Transaction journal: entries, snapshots and rollback bookkeeping."""


class JournalLog:
    """Append-only decision history with a parallel snapshot stack."""

    def __init__(self):
        self._entries = []
        self._stack = []
        self._seq = 0

    def record(self, kind, team, match, weight):
        """Append one history entry describing a command outcome."""
        self._seq += 1
        entry = {
            "seq": self._seq,
            "kind": kind,
            "team": team,
            "mode": match.mode if match is not None else None,
            "tick": match.tick if match is not None else 0,
            "weight": weight,
        }
        self._entries.append(entry)
        return entry

    def push(self, snapshot, kind):
        """Store a pre-mutation snapshot tagged with its origin command."""
        self._stack.append({"kind": kind, "snap": snapshot})
        return len(self._stack)

    def pop(self):
        """Remove and return the newest snapshot, or None when empty."""
        if not self._stack:
            return None
        frame = self._stack.pop()
        return frame["snap"]

    def depth(self):
        """Number of rollback frames still available."""
        return len(self._stack)

    def entries(self):
        """Read-only view of recorded entries."""
        return list(self._entries)

    def size(self):
        """Total number of journal entries."""
        return len(self._entries)

    def by_kind(self, kind):
        """Project entries matching one command kind."""
        return [entry for entry in self._entries if entry["kind"] == kind]

    def last(self):
        """Most recent entry or None."""
        if not self._entries:
            return None
        return self._entries[-1]

    def reset(self):
        """Clear all entries and frames (fresh session)."""
        self._entries = []
        self._stack = []
        self._seq = 0
