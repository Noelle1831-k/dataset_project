"""Undo stack: action recording and inverse state replay."""

MAX_HISTORY = 4096


class History:
    """LIFO log of inverse operations for progression mutations."""

    def __init__(self):
        self.stack = []

    def depth(self):
        return len(self.stack)

    def clear(self):
        self.stack = []

    def record_load(self, pid):
        if len(self.stack) >= MAX_HISTORY:
            self.stack.pop(0)
        self.stack.append({"kind": "load", "id": pid, "chords": []})

    def record_edit(self, pid, chords):
        if len(self.stack) >= MAX_HISTORY:
            self.stack.pop(0)
        self.stack.append({"kind": "edit", "id": pid, "chords": list(chords)})

    def undo(self, store):
        """Replay the newest inverse action; returns a label or None."""
        if len(self.stack) == 0:
            return None
        entry = self.stack.pop()
        if entry["kind"] == "load":
            store.remove(entry["id"])
            return "LOAD " + entry["id"]
        if store.set_chords(entry["id"], entry["chords"]):
            return "EDIT " + entry["id"]
        return None
