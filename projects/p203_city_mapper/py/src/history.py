"""Undo stack storing inverse transitions for each mutation."""

KIND_ADD = 0
KIND_UPD = 1
KIND_DEL = 2


class HistoryEntry:
    __slots__ = ("kind", "leg_id", "snapshot", "old_dist", "old_dur")

    def __init__(self, kind, leg_id, snapshot, old_dist, old_dur):
        self.kind = kind
        self.leg_id = leg_id
        self.snapshot = snapshot
        self.old_dist = old_dist
        self.old_dur = old_dur


class History:
    def __init__(self):
        self.stack = []

    def depth(self):
        return len(self.stack)

    def record_add(self, leg):
        entry = HistoryEntry(KIND_ADD, leg.leg_id, leg.copy(), leg.dist, leg.dur)
        self.stack.append(entry)

    def record_update(self, leg):
        entry = HistoryEntry(KIND_UPD, leg.leg_id, None, leg.dist, leg.dur)
        self.stack.append(entry)

    def record_delete(self, leg):
        entry = HistoryEntry(KIND_DEL, leg.leg_id, leg.copy(), leg.dist, leg.dur)
        self.stack.append(entry)

    def undo(self, store):
        """Replay the inverse of the newest mutation; None when empty."""
        if not self.stack:
            return None
        entry = self.stack.pop()
        if entry.kind == KIND_ADD:
            store.drop(entry.leg_id)
        elif entry.kind == KIND_UPD:
            store.touch(entry.leg_id, entry.old_dist, entry.old_dur)
        elif entry.kind == KIND_DEL:
            if store.find(entry.leg_id) is None and entry.snapshot is not None:
                store.restore(entry.snapshot)
        return entry.leg_id
