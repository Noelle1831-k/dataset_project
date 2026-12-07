"""LIFO undo stack storing pre-image snapshots of every mutation."""

MAX_HISTORY = 5000


class HistoryEntry:
    """One reversible mutation: id, pre-image (or None) and the op label."""

    def __init__(self, op, track_id, snapshot):
        self.op = op
        self.track_id = track_id
        self.snapshot = snapshot

    def describe(self):
        return self.op + " " + self.track_id


class History:
    """Append-only stack; record_* capture the state BEFORE the mutation."""

    def __init__(self):
        self.entries = []
        self.records = 0

    def record_add(self, track_id, pre_image):
        self._push(HistoryEntry("ADD", track_id, pre_image))

    def record_set(self, track_id, pre_image):
        self._push(HistoryEntry("SET", track_id, pre_image))

    def record_del(self, track_id, pre_image):
        self._push(HistoryEntry("DEL", track_id, pre_image))

    def _push(self, entry):
        if len(self.entries) >= MAX_HISTORY:
            trimmed = []
            for index in range(1, len(self.entries)):
                trimmed.append(self.entries[index])
            self.entries = trimmed
        self.entries.append(entry)
        self.records += 1

    def depth(self):
        return len(self.entries)

    def empty(self):
        return len(self.entries) == 0

    def pop(self):
        """Remove and return the newest entry, or None when the stack is empty."""
        if self.empty():
            return None
        entry = self.entries[len(self.entries) - 1]
        self.entries = self.entries[:-1]
        return entry

    def peek(self):
        if self.empty():
            return None
        return self.entries[len(self.entries) - 1]

    def op_counts(self):
        counts = {}
        for entry in self.entries:
            if entry.op in counts:
                counts[entry.op] += 1
            else:
                counts[entry.op] = 1
        return counts
