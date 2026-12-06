"""Undo stack: record pre-states and replay inverse transitions."""

from store import MAX_ENTRIES

MAX_HISTORY = 4096


class History:
    """Bounded stack of pre-state snapshots."""

    def __init__(self):
        self.records = []

    def size(self):
        return len(self.records)

    def push(self, payload):
        if len(self.records) >= MAX_HISTORY:
            del self.records[0]
        self.records.append(payload)

    def pop(self):
        if not self.records:
            return None
        return self.records.pop()


def record(history, entry_id, prev_category, prev_minutes, had_prev):
    history.push((entry_id, prev_category, prev_minutes, had_prev))


def undo_last(store, history):
    """Restore the most recent pre-state; returns (status, restored ID)."""
    payload = history.pop()
    if payload is None:
        return "ERR EMPTY", None
    entry_id, prev_category, prev_minutes, had_prev = payload
    if had_prev:
        if store.count() >= MAX_ENTRIES and not store.contains(entry_id):
            return "ERR FULL", None
        store.put(entry_id, prev_category, prev_minutes)
        return "OK", entry_id
    store.remove(entry_id)
    return "OK", entry_id
