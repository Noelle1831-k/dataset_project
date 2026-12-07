"""Undo stack storing pre-mutation vault snapshots."""

from parser import parse_int


class HistoryRecord:
    def __init__(self, ident, before):
        self.ident = ident
        self.before = None if before is None else before.copy()


class History:
    def __init__(self):
        self.records = []

    def record(self, ident, before):
        self.records.append(HistoryRecord(ident, before))

    def size(self):
        return len(self.records)

    def pop(self):
        return self.records.pop() if self.records else None


def rollback(vault, history, tokens):
    if len(tokens) > 2:
        return "ERR SYNTAX"
    requested = 1
    if len(tokens) == 2:
        requested = parse_int(tokens[1], 1, 1000000)
        if requested is None:
            return "ERR ARG"
    applied = 0
    while applied < requested:
        record = history.pop()
        if record is None:
            break
        if record.before is None:
            vault.remove(record.ident)
        else:
            vault.put(record.before.copy())
        applied += 1
    if applied == 0:
        return "ERR NO_HISTORY"
    return f"OK UNDO {applied}"
