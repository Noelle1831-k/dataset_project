"""Bounded undo journal plus inverse state replay."""

from parser import MAX_HISTORY


class History:
    """LIFO log of reversible mutations, capped at MAX_HISTORY entries."""

    def __init__(self, limit=MAX_HISTORY):
        self.entries = []
        self.limit = limit
        self.dropped = 0

    def size(self):
        return len(self.entries)

    def push(self, entry):
        self.entries.append(entry)
        if len(self.entries) > self.limit:
            self.entries.pop(0)
            self.dropped += 1

    def peek(self):
        if len(self.entries) == 0:
            return None
        return self.entries[-1]

    def pop(self):
        if len(self.entries) == 0:
            return None
        entry = self.entries.pop()
        return entry

    def restore(self, entry):
        if len(self.entries) >= self.limit:
            self.entries.pop(0)
            self.dropped += 1
        self.entries.append(entry)

    def clear(self):
        self.entries = []


def needs_capacity(entry):
    """Undo of a delete restores rows, undo of an add just frees a slot."""
    return entry["kind"] in ("DEL", "PURGE")


def replay(store, history):
    """Undo the most recent mutation and report what was reversed."""
    entry = history.peek()
    if entry is None:
        return "ERR EMPTY_HISTORY"
    if needs_capacity(entry) and store.is_full():
        return "ERR CAPACITY"
    history.pop()
    kind = entry["kind"]
    if kind == "ADD":
        store.drop(entry["id"])
        return "OK UNDO ADD %d" % entry["id"]
    if kind == "UPDATE":
        record = store.find(entry["id"])
        if record is None:
            return "ERR NOT_FOUND"
        record.size = entry["before"]
        return "OK UNDO UPDATE %d %d" % (entry["id"], record.size)
    if kind == "DEL":
        store.insert(entry["record"].clone())
        return "OK UNDO DEL %d %d" % (entry["id"], entry["record"].size)
    owner = entry["owner"]
    restored = 0
    for record in entry["records"]:
        store.insert(record.clone())
        restored += 1
    return "OK UNDO PURGE %s %d" % (owner, restored)
