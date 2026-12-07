"""Undo stack recording inverse state for every mutating command."""

from store import MAX_HISTORY


class History:
    def __init__(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def push(self, entry):
        """Record one inverse operation, dropping the oldest when full."""
        self.entries.append(entry)
        while len(self.entries) > MAX_HISTORY:
            self.entries.pop(0)

    def pop(self):
        if not self.entries:
            return None
        return self.entries.pop()

    def clear(self):
        self.entries = []


def undo(store, history):
    """Replay the newest inverse operation; return its kind or None."""
    entry = history.pop()
    if entry is None:
        return None
    kind = entry["kind"]
    if kind == "ATHLETE":
        store.remove_athlete(entry["aid"])
    elif kind == "EXERCISE":
        store.remove_exercise(entry["eid"])
    elif kind == "INJURY":
        store.remove_injury(entry["iid"])
    elif kind == "PROGRESS":
        record = store.get_injury(entry["iid"])
        if record is not None:
            record.recovery = entry["recovery"]
    elif kind == "ROUTINE":
        athlete = store.get_athlete(entry["aid"])
        if athlete is not None:
            athlete.plan_secs = entry["plan_secs"]
            athlete.plan_value = entry["plan_value"]
    return kind


def restore_entry(kind, store, record):
    """Build the inverse payload for a mutation that just succeeded."""
    if kind == "ATHLETE":
        return {"kind": "ATHLETE", "aid": record.aid}
    if kind == "EXERCISE":
        return {"kind": "EXERCISE", "eid": record.eid}
    if kind == "INJURY":
        return {"kind": "INJURY", "iid": record.iid}
    return {"kind": kind}
