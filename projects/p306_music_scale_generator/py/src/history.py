"""Inverse-action journal so every state transition can be rolled back."""

from parser import MAX_HISTORY
from store import Scale


class History:
    """Bounded stack of inverse operations, newest entry on top."""

    def __init__(self, limit=MAX_HISTORY):
        self.limit = limit
        self.entries = []

    def depth(self):
        return len(self.entries)

    def push(self, entry):
        if len(self.entries) >= self.limit:
            self.entries.pop(0)
        self.entries.append(entry)

    def record_create(self, scale_id):
        self.push(("create", scale_id))

    def record_update(self, scale_id, root, pattern):
        self.push(("update", scale_id, root, list(pattern)))

    def record_delete(self, scale_id, root, pattern):
        self.push(("delete", scale_id, root, list(pattern)))

    def undo(self, steps, store):
        """Replay up to `steps` inverse actions, newest first."""
        done = 0
        while done < steps:
            if not self.entries:
                break
            entry = self.entries.pop()
            kind = entry[0]
            if kind == "create":
                store.remove(entry[1])
            elif kind == "update":
                target = store.get(entry[1])
                if target is not None:
                    target.root = entry[2]
                    target.pattern = list(entry[3])
            else:
                store.put(Scale(entry[1], entry[2], list(entry[3])))
            done += 1
        return done
