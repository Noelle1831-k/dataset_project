"""Bounded undo stack storing inverse transition snapshots."""


class History:
    def __init__(self, limit=256):
        self.stack = []
        self.limit = limit

    def record(self, action, ident, before, after):
        entry = {
            "action": action,
            "ident": ident,
            "before": before.clone() if before is not None else None,
            "after": after.clone() if after is not None else None,
        }
        self.stack.append(entry)
        if len(self.stack) > self.limit:
            self.stack.pop(0)

    def empty(self):
        return len(self.stack) == 0

    def undo(self, store):
        if not self.stack:
            return None
        entry = self.stack.pop()
        action = entry["action"]
        ident = entry["ident"]
        if action == "ADD":
            store.remove(ident)
        elif action == "UPDATE":
            store.replace(entry["before"].clone())
        elif action == "DEL":
            store.insert(entry["before"].clone())
        return (action, ident)
