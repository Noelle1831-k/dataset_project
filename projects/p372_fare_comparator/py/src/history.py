from parser import MAX_HISTORY, parse_int


class History:
    def __init__(self):
        self.entries = []

    def size(self):
        return len(self.entries)

    def record(self, kind, ident, plan=None):
        entry = {"kind": kind, "id": ident, "plan": dict(plan) if plan else None}
        self.entries.append(entry)
        if len(self.entries) > MAX_HISTORY:
            self.entries.pop(0)

    def pop_one(self, store):
        entry = self.entries.pop()
        kind = entry["kind"]
        if kind == "ADD":
            store.remove_plan(entry["id"])
        elif kind == "TRIP":
            store.remove_trip(entry["id"])
        elif kind == "UPDATE" or kind == "DEL":
            store.put_plan(entry["plan"])
        return kind

    def undo(self, store, steps):
        if steps < 1 or steps > MAX_HISTORY:
            return "RANGE"
        if len(self.entries) < steps:
            return "UNDO_RANGE"
        restored = 0
        while restored < steps:
            self.pop_one(store)
            restored += 1
        return None


def parse_undo(tokens):
    if len(tokens) == 1:
        return 1, None
    if len(tokens) != 2:
        return None, "ARGS"
    steps = parse_int(tokens[1], 1, MAX_HISTORY)
    if steps is None:
        return None, "RANGE"
    return steps, None
