"""Undo stack holding inverse snapshots of every state transition."""

from store import clone_task

MAX_DEPTH = 256


class History:
    """A bounded LIFO of inverse operations."""

    def __init__(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def clear(self):
        self.entries = []

    def record(self, kind, task):
        """kind is 'del' (undo an ADD) or 'restore' (undo an edit/delete)."""
        if len(self.entries) >= MAX_DEPTH:
            del self.entries[0]
        self.entries.append({"kind": kind, "task": clone_task(task)})

    def undo(self, store, count):
        """Replay up to count inverses; returns how many were applied."""
        applied = 0
        remaining = count
        while remaining > 0 and len(self.entries) > 0:
            entry = self.entries.pop()
            task = entry["task"]
            if entry["kind"] == "del":
                store.remove(task["id"])
            else:
                if store.has(task["id"]):
                    store.remove(task["id"])
                store.add(clone_task(task))
            applied += 1
            remaining -= 1
        return applied

    def undo_arg(self, args):
        """UNDO with an optional positive repeat count."""
        if len(args) == 0:
            return 1
        if len(args) != 1:
            raise_undo_arg()
        text = args[0]
        valid = len(text) > 0
        body = text[1:] if len(text) > 0 and text[0] in "+-" else text
        for ch in body:
            if ch < "0" or ch > "9":
                valid = False
        if not valid or body == "":
            raise_undo_arg()
        value = int(text)
        if value < 1:
            raise_undo_arg()
        return value


def raise_undo_arg():
    from parser import CommandError
    raise CommandError("E_ARG")
