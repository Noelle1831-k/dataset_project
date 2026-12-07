"""Undo / redo journal built from full-tile snapshots."""

MAX_DEPTH = 512


class Entry(object):
    """A single reversible step: either a removal or a change."""

    def __init__(self, kind, before, after):
        self.kind = kind
        self.before = before
        self.after = after

    def invert(self):
        return Entry(self.kind, self.after, self.before)


class History(object):
    """Two stacks so that UNDO can itself be undone."""

    def __init__(self):
        self.undo_stack = []
        self.redo_stack = []

    def record(self, kind, before, after):
        """Push a new reversible entry and invalidate the redo stack."""
        if len(self.undo_stack) >= MAX_DEPTH:
            self.undo_stack = self.undo_stack[1:]
        self.undo_stack.append(Entry(kind, before, after))
        self.redo_stack = []
        return True

    def can_undo(self):
        return len(self.undo_stack) > 0

    def take_undo(self):
        """Pop the newest entry; return the inverse that must be applied."""
        if not self.undo_stack:
            return None
        entry = self.undo_stack.pop()
        self.redo_stack.append(entry)
        return entry.invert()

    def take_redo(self):
        """Pop a redo entry and return it for re-application."""
        if not self.redo_stack:
            return None
        entry = self.redo_stack.pop()
        self.undo_stack.append(entry)
        return entry

    def clear(self):
        self.undo_stack = []
        self.redo_stack = []

    def depth(self):
        return len(self.undo_stack)
