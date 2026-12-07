"""Undo stack recording mutation actions and their inverse payloads."""

MAX_ENTRIES = 2000


class History:
    """Append-only action log with a per-entry inverse snapshot slot."""

    def __init__(self):
        self.entries = []
        self.seq = 0

    def record(self, kind, a, b, num):
        self.seq += 1
        entry = {"seq": self.seq, "kind": kind, "a": a, "b": b, "num": num}
        self.entries.append(entry)
        if len(self.entries) > MAX_ENTRIES:
            self.entries = self.entries[1:]
        return entry

    def attach(self, entry, payload):
        if entry is not None:
            entry["snapshot"] = payload

    def pop(self):
        if len(self.entries) == 0:
            return None
        return self.entries.pop()

    def size(self):
        return len(self.entries)

    def copy_entries(self):
        result = []
        for entry in self.entries:
            result.append(entry)
        return result


def render(history, limit):
    entries = history.copy_entries()
    total = len(entries)
    if limit < total:
        total = limit
    lines = []
    index = len(entries) - 1
    count = 0
    while index >= 0 and count < total:
        entry = entries[index]
        kind = entry["kind"]
        a = entry["a"]
        b = entry["b"]
        if kind == "FRAME" or kind == "DELETE" or kind == "CATEGORY":
            b = "-"
        lines.append("EV " + str(entry["seq"]) + " " + kind + " " + a + " " + b)
        index -= 1
        count += 1
    return "HISTORY " + str(len(entries)), lines
