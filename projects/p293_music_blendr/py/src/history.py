"""Inverse-operation history stack supporting multi-step rollback."""

HISTORY_LIMIT = 64
UNDO_MAX = 32


class History(object):
    def __init__(self, limit=HISTORY_LIMIT):
        self.limit = limit
        self.records = []

    def size(self):
        return len(self.records)

    def record_add(self, track):
        self.push({"kind": "add", "track": track.copy()})

    def record_remove(self, track):
        self.push({"kind": "remove", "track": track.copy()})

    def record_set(self, track, field, old_value):
        self.push({
            "kind": "set",
            "track": track.copy(),
            "field": field,
            "old": old_value,
        })

    def push(self, record):
        if len(self.records) >= self.limit:
            self.records.pop(0)
        self.records.append(record)

    def pop(self):
        if not self.records:
            return None
        return self.records.pop()


def invert(store, history, record):
    """Replay one inverse record against the store."""
    if record["kind"] == "add":
        store.remove(record["track"].id)
        return
    if record["kind"] == "remove":
        store.put(record["track"].copy())
        return
    track = store.get(record["track"].id)
    if track is None:
        store.put(record["track"].copy())
        track = store.get(record["track"].id)
    track.set_field(record["field"], record["old"])


def undo(store, history, steps):
    """Undo up to `steps` transitions; all-or-nothing when short."""
    if steps < 1 or steps > UNDO_MAX:
        return ("ERR RANGE", 0)
    if history.size() < steps:
        return ("ERR NOHIST", 0)
    done = 0
    while done < steps:
        record = history.pop()
        if record is None:
            break
        invert(store, history, record)
        done += 1
    return (None, done)


def parse_steps(args):
    from parser import parse_int
    if len(args) == 0:
        return 1
    if len(args) != 1:
        return None
    value = parse_int(args[0])
    if value is None:
        return None
    return value
