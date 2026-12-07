"""Undo stack: action recording and inverse state replay."""

ACTIONS = ("ADD", "UPDATE", "DEL")


class History:
    def __init__(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def clear(self):
        self.entries = []

    def record(self, action, fid, size, path):
        if action not in ACTIONS:
            return False
        self.entries.append(
            {"action": action, "id": fid, "size": size, "path": path}
        )
        return True

    def can_undo(self, steps):
        return steps >= 0 and len(self.entries) >= steps

    def undo(self, store, steps):
        if not self.can_undo(steps):
            return None
        lines = []
        for _ in range(steps):
            entry = self.entries.pop()
            fid = entry["id"]
            action = entry["action"]
            if action == "ADD":
                removed = store.remove(fid)
                size = removed["size"] if removed is not None else entry["size"]
                lines.append("ADD %s %d" % (fid, size))
            elif action == "UPDATE":
                restored = store.update_size(fid, entry["size"])
                size = entry["size"] if restored is not None else 0
                lines.append("UPDATE %s %d" % (fid, size))
            else:
                store.restore(fid, entry["size"], entry["path"])
                lines.append("DEL %s %d" % (fid, entry["size"]))
        return lines

    def peak(self):
        if not self.entries:
            return None
        entry = self.entries[-1]
        return "%s %s %d" % (entry["action"], entry["id"], entry["size"])


def new_history():
    return History()


def describe(history):
    return "depth=%d top=%s" % (history.depth(), str(history.peak()))
