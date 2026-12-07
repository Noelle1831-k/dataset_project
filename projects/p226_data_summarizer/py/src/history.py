"""Undo log: inverse-state entries replayed by the history module."""

from parser import parse_uint

MAX_HISTORY = 4096


class History:
    """Single global stack of reversible mutations."""

    def __init__(self):
        self.entries = []

    def size(self):
        return len(self.entries)

    def push(self, entry):
        if len(self.entries) >= MAX_HISTORY:
            self.entries.pop(0)
        self.entries.append(entry)
        return entry

    def pop(self):
        if len(self.entries) == 0:
            return None
        return self.entries.pop()

    def clear(self):
        self.entries = []


def undo_once(store, history):
    """Replay one inverse mutation and describe it, or return None."""
    entry = history.pop()
    if entry is None:
        return None
    kind = entry["kind"]
    dataset = store.find(entry["ds"])
    if dataset is None:
        return ("missing", entry["ds"])
    if kind == "add":
        index = store.row_index(dataset, entry["rid"])
        if index >= 0:
            store.remove_at(dataset, index)
        dataset.next_id = entry["prev_next_id"]
        return ("add", entry["rid"])
    if kind == "del":
        store.insert_at(dataset, entry["record"], entry["pos"])
        return ("del", entry["rid"])
    index = store.row_index(dataset, entry["rid"])
    if index >= 0:
        record = dataset.records[index]
        if entry["field"] == "name":
            record.name = entry["old"]
        elif entry["field"] == "group":
            record.group = entry["old"]
        else:
            record.value = entry["old"]
    return (entry["field"], entry["rid"])


def do_undo(store, tokens, history):
    """Roll back the newest mutations, newest first, in one batch."""
    if len(tokens) != 1 and len(tokens) != 2:
        return "ERR SYNTAX"
    count = 1
    if len(tokens) == 2:
        count = parse_uint(tokens[1])
        if count is None or count == 0:
            return "ERR BAD_ARG"
    if history.size() == 0:
        return "ERR NO_HISTORY"
    lines = []
    done = 0
    while done < count:
        result = undo_once(store, history)
        if result is None:
            break
        field = result[0]
        rid = result[1]
        if field == "missing":
            continue
        lines.append("UNDO %d %s" % (rid, field))
        done += 1
    lines.insert(0, "OK UNDO %d" % done)
    return "\n".join(lines)
