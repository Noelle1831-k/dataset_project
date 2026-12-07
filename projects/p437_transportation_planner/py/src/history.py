"""Undo stack: stores inverse records and replays them against the registry."""

HISTORY_CAP = 32


class History:
    def __init__(self):
        self.entries = []

    def push(self, record):
        self.entries.append(record)
        while len(self.entries) > HISTORY_CAP:
            self.entries.pop(0)

    def size(self):
        return len(self.entries)

    def pop(self):
        if not self.entries:
            return None
        return self.entries.pop()

    def describe(self):
        if not self.entries:
            return "OK HIST 0 -"
        parts = []
        index = len(self.entries) - 1
        while index >= 0:
            entry = self.entries[index]
            parts.append(entry["kind"] + ":" + entry["rid"])
            index -= 1
        return "OK HIST " + str(len(self.entries)) + " " + ",".join(parts)


def replay(state, record):
    kind = record["kind"]
    rid = record["rid"]
    if kind == "ADD":
        state.drop(rid)
        return "OK UNDO ADD " + rid
    if kind == "UPD":
        route = state.get(rid)
        if route is None:
            return "ERR NOENT"
        prev = record["prev"]
        route.apply_metrics(prev[0], prev[1], prev[2])
        state.invalidate()
        return "OK UNDO UPD " + rid
    if kind == "DEL":
        saved = record["route"]
        if saved is None:
            return "ERR NOENT"
        state.put(saved.clone())
        return "OK UNDO DEL " + rid
    return "ERR CMD"


def undo(state):
    record = state.history.pop()
    if record is None:
        return "ERR EMPTY"
    return replay(state, record)
