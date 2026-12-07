"""Undo stack: records inverse operations for add, update and delete."""

MAX_HISTORY = 4096

KIND_ADD = "add"
KIND_UPDATE = "update"
KIND_DEL = "del"


class Entry:
    """One reversible state transition."""

    __slots__ = ("kind", "rid", "field", "old_value", "record")

    def __init__(self, kind, rid, field=None, old_value=0, record=None):
        self.kind = kind
        self.rid = rid
        self.field = field
        self.old_value = old_value
        self.record = record


class History:
    """Bounded last-in-first-out journal of mutations."""

    def __init__(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def push(self, entry):
        if len(self.entries) >= MAX_HISTORY:
            return False
        self.entries.append(entry)
        return True

    def pop(self):
        if not self.entries:
            return None
        return self.entries.pop()


def record_add(rid):
    return Entry(KIND_ADD, rid)


def record_update(rid, field, old_value):
    return Entry(KIND_UPDATE, rid, field, old_value)


def record_delete(record):
    return Entry(KIND_DEL, record.rid, record=record.copy())
