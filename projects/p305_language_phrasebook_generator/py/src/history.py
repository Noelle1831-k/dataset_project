"""Bounded mutation journal that replays exact inverse state transitions."""

from store import restore

JOURNAL_LIMIT = 64


class Journal:
    def __init__(self, limit):
        self.entries = []
        self.limit = limit

    def push(self, pid, op, image):
        self.entries.append((pid, op, image))
        excess = len(self.entries) - self.limit
        if excess > 0:
            self.entries = self.entries[excess:]
        return len(self.entries)

    def depth(self):
        return len(self.entries)

    def pop(self):
        if len(self.entries) == 0:
            return None
        entry = self.entries.pop()
        return entry

    def clear(self):
        self.entries = []
        return 0


def record_mutation(store, journal, pid, op):
    rec = store.get(pid)
    image = None if rec is None else rec.image()
    journal.push(pid, op, image)
    return image


def undo(store, journal):
    entry = journal.pop()
    if entry is None:
        return ["ERR EMPTY"]
    pid = entry[0]
    op = entry[1]
    image = entry[2]
    restore(store, pid, image)
    return ["OK UNDO " + op]


def replay_depth(journal):
    total = journal.depth()
    count = 0
    while count < total:
        count += 1
    return count
