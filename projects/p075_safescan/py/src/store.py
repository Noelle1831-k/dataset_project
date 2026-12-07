"""Artifact registry, global counters and the bounded undo stack."""

DEFAULT_THRESHOLD = 60
MAX_HISTORY = 200


class Store:
    def __init__(self):
        self.items = {}
        self.threshold = DEFAULT_THRESHOLD
        self.alerts = 0
        self.history = []

    def new_item(self, item_id, kind, size, digest, severity):
        return {
            "id": item_id,
            "kind": kind,
            "size": size,
            "hash": digest,
            "severity": severity,
            "score": 0,
            "status": "NEW",
            "tampered": 0,
            "findings": 0,
            "alerts": 0,
        }

    def put(self, item):
        self.items[item["id"]] = item
        return item

    def get(self, item_id):
        if item_id in self.items:
            return self.items[item_id]
        return None

    def remove(self, item_id):
        if item_id in self.items:
            del self.items[item_id]
            return True
        return False

    def count(self):
        return len(self.items)

    def sorted_items(self):
        keys = sorted(self.items.keys())
        rows = []
        for key in keys:
            rows.append(self.items[key])
        return rows

    def push(self, action, snapshot, extra):
        self.history.append({"action": action, "item": snapshot, "extra": extra})
        while len(self.history) > MAX_HISTORY:
            self.history.pop(0)
        return len(self.history)

    def tail(self):
        if self.history:
            return self.history[-1]
        return None

    def pop(self):
        if not self.history:
            return None
        return self.history.pop()


def clone_item(item):
    if item is None:
        return None
    copy = {}
    for key in item:
        copy[key] = item[key]
    return copy
