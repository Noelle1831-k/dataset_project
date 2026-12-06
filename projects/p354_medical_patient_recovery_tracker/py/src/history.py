"""LIFO undo stack that replays the inverse of every applied mutation."""

from store import make_patient


MAX_DEPTH = 4096


class History:
    """Bounded stack of inverse operations, newest entry on top."""

    def __init__(self):
        self.stack = []
        self.dropped = 0

    def depth(self):
        return len(self.stack)

    def push(self, entry):
        """Record an inverse operation, evicting the oldest past MAX_DEPTH."""
        if entry is None:
            return False
        if len(self.stack) >= MAX_DEPTH:
            self.stack.pop(0)
            self.dropped += 1
        self.stack.append(entry)
        return True

    def peek(self):
        if not self.stack:
            return None
        return self.stack[-1]

    def pop(self):
        if not self.stack:
            return None
        return self.stack.pop()

    def clear(self):
        count = len(self.stack)
        self.stack = []
        return count

    def undo(self, store):
        """Apply the newest inverse operation. Returns an error code or None."""
        entry = self.pop()
        if entry is None:
            return "ERR EMPTY"
        kind = entry["kind"]
        pid = entry["id"]
        record = entry["record"]
        if kind == "add":
            store.remove(pid)
            return None
        if kind == "del":
            if record is not None:
                restored = make_patient(
                    record["id"],
                    record["name"],
                    record["age"],
                    record["plan"],
                    record["adh"],
                    record["phy"],
                    record["fol"],
                )
                store.insert(restored)
            return None
        if kind == "set":
            current = store.get(pid)
            if current is None:
                return "ERR NOENT"
            if record is None:
                return "ERR NOENT"
            for key in ("name", "age", "plan", "adh", "phy", "fol"):
                current[key] = record[key]
            return None
        return "ERR EMPTY"

    def replay(self, store, times):
        """Undo up to `times` operations, reporting how many actually applied."""
        applied = 0
        while applied < times:
            code = self.undo(store)
            if code is not None:
                break
            applied += 1
        return applied
