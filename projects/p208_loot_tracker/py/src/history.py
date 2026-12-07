"""Bounded undo stack that replays the exact inverse of each mutation."""

MAX_HISTORY = 200


class History:
    """LIFO journal of reversible loot mutations."""

    def __init__(self):
        self.entries = []
        self.dropped = 0

    def depth(self):
        return len(self.entries)

    def is_empty(self):
        return len(self.entries) == 0

    def clear(self):
        self.entries = []
        self.dropped = 0

    def push(self, entry):
        """Record a mutation, discarding the oldest once the cap is hit."""
        if entry is None:
            return False
        self.entries.append(entry)
        while len(self.entries) > MAX_HISTORY:
            self.entries = self.entries[1:]
            self.dropped += 1
        return True

    def pop(self):
        if len(self.entries) == 0:
            return None
        entry = self.entries[-1]
        self.entries = self.entries[:-1]
        return entry

    def restore(self, entry, store):
        """Apply the inverse transition; returns True when state was touched."""
        kind = entry.get("kind", "")
        if kind == "ADD":
            target = store.get(entry["id"])
            if target is None:
                return False
            store.drop(entry["id"])
            return True
        if kind == "UPDATE":
            before = entry["before"]
            target = store.get(before.item_id)
            if target is None:
                return False
            target.qty = before.qty
            target.value = before.value
            target.expires = before.expires
            store.revision += 1
            return True
        if kind == "REMOVE":
            snapshot = entry["item"]
            store.put(snapshot.copy())
            return True
        if kind == "TICK":
            touched = entry["touched"]
            restored = False
            for pair in touched:
                item_id = pair[0]
                target = store.get(item_id)
                if target is None:
                    continue
                target.expires = pair[1]
                restored = True
            if restored:
                store.revision += 1
            return restored
        return False

    def undo(self, store):
        """Return the OK line for the reverted mutation, or an error code."""
        entry = self.pop()
        if entry is None:
            return ("EMPTY_HISTORY", "")
        self.restore(entry, store)
        return (None, entry.get("kind", ""))
