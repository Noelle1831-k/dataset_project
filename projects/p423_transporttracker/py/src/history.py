"""Bounded undo stack storing inverse mutation snapshots."""

HISTORY_LIMIT = 32
ACTIONS = ("ADD", "UPDATE", "DEL")


class History:
    def __init__(self, limit=HISTORY_LIMIT):
        self.entries = []
        self.limit = limit

    def depth(self):
        return len(self.entries)

    def clear(self):
        self.entries = []

    def record(self, action, vehicle):
        if action not in ACTIONS:
            return False
        snapshot = None if vehicle is None else dict(vehicle)
        entry = {"action": action, "vehicle": snapshot}
        if len(self.entries) >= self.limit:
            self.entries.pop(0)
        self.entries.append(entry)
        return True

    def undo(self, store):
        if not self.entries:
            return "ERR EMPTY_HISTORY"
        entry = self.entries.pop()
        action = entry["action"]
        vehicle = entry["vehicle"]
        if action == "ADD":
            store.remove(vehicle["id"])
            return "OK UNDO ADD " + vehicle["id"]
        if action == "UPDATE":
            store.replace(vehicle)
            return "OK UNDO UPDATE " + vehicle["id"]
        if action == "DEL":
            if not store.add(vehicle):
                return "ERR CAPACITY"
            return "OK UNDO DEL " + vehicle["id"]
        return "ERR EMPTY_HISTORY"
