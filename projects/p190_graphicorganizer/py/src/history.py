"""LIFO undo journal holding inverse mutation state."""


class History:
    """A compact stack of operation records; snapshots are copied on write."""

    def __init__(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def record_add(self, ident):
        self.entries.append({"op": "ADD", "id": ident, "item": None})

    def record_update(self, item):
        self.entries.append({"op": "UPDATE", "id": item["id"],
                             "item": dict(item)})

    def record_delete(self, item):
        self.entries.append({"op": "DELETE", "id": item["id"],
                             "item": dict(item)})

    def pop_entry(self):
        if not self.entries:
            return None
        return self.entries.pop()

    def clear(self):
        self.entries = []
