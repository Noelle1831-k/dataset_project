"""Undo stack with inverse-state replay for FamilyMusicJam."""

from parser import ERR_EMPTY

MAX_UNDO = 64


class History:
    def __init__(self):
        self.records = []

    def push(self, record):
        self.records.append(record)
        if len(self.records) > MAX_UNDO:
            self.records.pop(0)

    def pop(self):
        if not self.records:
            return None
        return self.records.pop()

    def size(self):
        return len(self.records)


def apply_inverse(store, record):
    op = record["op"]
    if op == "ADD":
        store.remove(record["id"])
        return True
    if op == "SET":
        track = store.get(record["id"])
        if track is None:
            return False
        track[record["field"]] = record["prev"]
        return True
    if op == "DEL":
        return store.add(record["track"])
    return False


def do_undo(store, hist, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    record = hist.pop()
    if record is None:
        return ["ERR " + ERR_EMPTY]
    apply_inverse(store, record)
    return ["OK UNDO"]
