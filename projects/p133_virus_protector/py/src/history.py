"""Undo journal holding pre-mutation snapshots."""

from parser import STATUS_REMOVED


class History:
    def __init__(self):
        self.entries = []

    def size(self):
        return len(self.entries)

    def record_create(self, ident):
        self.entries.append({"kind": "CREATE", "ident": ident, "before": None})

    def record_change(self, threat):
        self.entries.append({
            "kind": "CHANGE",
            "ident": threat.ident,
            "before": threat.copy(),
        })

    def can_undo(self, count):
        return count >= 1 and len(self.entries) >= count

    def undo(self, store, count):
        if not self.can_undo(count):
            return False
        done = 0
        while done < count and len(self.entries) > 0:
            entry = self.entries.pop()
            if entry["kind"] == "CREATE":
                store.drop(entry["ident"])
            else:
                before = entry["before"]
                store.restore(before)
            done += 1
        return True

    def clear(self):
        self.entries = []

    def active_count(self, store):
        active = 0
        for threat in store.values():
            if threat.status != STATUS_REMOVED:
                active += 1
        return active
