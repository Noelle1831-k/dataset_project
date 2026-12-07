"""Undo journal that records transitions and replays their inverses."""

MAX_HISTORY = 512


class History(object):
    def __init__(self):
        self.records = []

    def depth(self):
        return len(self.records)

    def push(self, op, snapshot, previous):
        if len(self.records) >= MAX_HISTORY:
            self.records.pop(0)
        entry = {"op": op, "room": snapshot, "previous": previous}
        self.records.append(entry)
        return entry

    def pop(self):
        if not self.records:
            return None
        return self.records.pop()

    def apply_undo(self, store):
        entry = self.pop()
        if entry is None:
            return None
        op = entry["op"]
        snap = entry["room"]
        if op == "add":
            store.drop(snap["id"])
            return snap["id"]
        if op == "occ":
            room = store.get(snap["id"])
            if room is None:
                return None
            room.occupancy = entry["previous"]
            return snap["id"]
        if op == "del":
            store.restore(snap)
            return snap["id"]
        return None


def undo_line(history, store):
    if history.depth() == 0:
        return "ERR EMPTY"
    rid = history.apply_undo(store)
    if rid is None:
        return "ERR EMPTY"
    return "OK UNDO " + rid
