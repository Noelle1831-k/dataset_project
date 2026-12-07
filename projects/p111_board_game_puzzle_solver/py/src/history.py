"""Undo stack storing inverse actions for SET and CLICK."""

SET_KIND = "SET"
CLICK_KIND = "CLICK"


class Entry:
    def __init__(self, kind, r, c, prev):
        self.kind = kind
        self.r = r
        self.c = c
        self.prev = prev

    def describe(self):
        return "%s %d %d" % (self.kind, self.r, self.c)


class History:
    def __init__(self):
        self.entries = []

    def clear(self):
        self.entries = []

    def size(self):
        return len(self.entries)

    def empty(self):
        return len(self.entries) == 0

    def record_set(self, r, c, prev):
        self.entries.append(Entry(SET_KIND, r, c, prev))

    def record_click(self, r, c):
        self.entries.append(Entry(CLICK_KIND, r, c, 0))

    def pop(self):
        if len(self.entries) == 0:
            return None
        return self.entries.pop()

    def undo(self, board):
        entry = self.pop()
        if entry is None:
            return None
        if entry.kind == SET_KIND:
            board.put(entry.r, entry.c, entry.prev)
        else:
            board.press(entry.r, entry.c)
        return entry.kind
