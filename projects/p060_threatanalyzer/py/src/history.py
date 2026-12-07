"""LIFO action journal and exact inverse-state replay for undo support."""

from store import make_threat


class History:
    """Records enough state to reverse every successful mutation once."""

    def __init__(self):
        self.actions = []

    def record(self, kind, snapshot):
        self.actions.append((kind, dict(snapshot)))

    def empty(self):
        return len(self.actions) == 0

    def size(self):
        return len(self.actions)

    def peek(self):
        if self.empty():
            return None
        return self.actions[-1]

    def undo(self, store):
        """Pop one action and apply its inverse; return the affected ID."""
        if self.empty():
            return None
        kind, snapshot = self.actions.pop()
        threat_id = snapshot["id"]
        if kind == "ADD":
            store.remove(threat_id)
        elif kind == "UPDATE":
            store.replace(threat_id, make_threat(
                snapshot["id"], snapshot["severity"], snapshot["confidence"],
                snapshot["source"], snapshot["status"]))
        elif kind == "TRIAGE":
            current = store.find(threat_id)
            if current is not None:
                current["status"] = snapshot["status"]
        elif kind == "REMOVE":
            if store.full():
                self.actions.append((kind, snapshot))
                return ""
            store.insert(make_threat(
                snapshot["id"], snapshot["severity"], snapshot["confidence"],
                snapshot["source"], snapshot["status"]))
        return threat_id

    def clear(self):
        self.actions = []
