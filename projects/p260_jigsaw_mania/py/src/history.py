"""LIFO undo stack with recorded inverse actions and replay."""

ACTION_PLACE = "PLACE"
ACTION_ROTATE = "ROTATE"
ACTION_HINT = "HINT"


class History:
    """Bounded action journal; each entry carries enough data to invert it."""

    def __init__(self):
        self.entries = []
        self.total_records = 0
        self.last_kind = "NONE"

    def clear(self):
        """Drop every entry, keeping cumulative counters intact."""
        self.entries = []
        self.last_kind = "NONE"

    def size(self):
        return len(self.entries)

    def record_place(self, pid, old_state):
        """Push an inverse-place record onto the stack."""
        self.entries.append((ACTION_PLACE, pid, old_state))
        self.total_records += 1
        self.last_kind = ACTION_PLACE

    def record_rotate(self, pid, old_rot):
        """Push an inverse-rotate record onto the stack."""
        self.entries.append((ACTION_ROTATE, pid, old_rot))
        self.total_records += 1
        self.last_kind = ACTION_ROTATE

    def record_hint(self, pid):
        """Hints are reversible no-ops but still consume undo budget."""
        self.entries.append((ACTION_HINT, pid, None))
        self.total_records += 1
        self.last_kind = ACTION_HINT

    def pop(self):
        """Remove and return the newest entry, or None when exhausted."""
        if not self.entries:
            return None
        return self.entries.pop()

    def peek(self):
        if not self.entries:
            return None
        return self.entries[-1]

    def replay(self, board, mutations_mod, count):
        """Apply inverses up to `count` times; returns actions reverted."""
        reverted = 0
        remaining = count
        while remaining > 0:
            entry = self.pop()
            if entry is None:
                break
            kind = entry[0]
            pid = entry[1]
            payload = entry[2]
            if kind == ACTION_PLACE:
                mutations_mod.reverse_place(board, pid, payload)
            elif kind == ACTION_ROTATE:
                mutations_mod.reverse_rotate(board, pid, payload)
            elif kind == ACTION_HINT:
                pass
            else:
                continue
            reverted += 1
            remaining -= 1
        return reverted
