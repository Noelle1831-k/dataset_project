"""Undo stack, inverse replay and action history for the registry."""

from parser import parse_pos_id, parse_int
from store import MAX_TAGS

UNDO_CAP = 64


class History:
    def __init__(self):
        self.stack = []
        self.entries = []
        self.seq = 0

    def push(self, action, rid, inverse):
        self.seq += 1
        self.entries.append((self.seq, action, rid))
        if len(self.entries) > 500:
            self.entries = self.entries[-500:]
        if inverse is None:
            return
        self.stack.append(inverse)
        if len(self.stack) > UNDO_CAP:
            self.stack = self.stack[-UNDO_CAP:]

    def depth(self):
        return len(self.stack)

    def record(self, store, rid, tag, direction):
        rec = store.get(rid)
        if rec is None:
            return False
        if direction == "add":
            if tag in rec["tags"]:
                return True
            if len(rec["tags"]) >= MAX_TAGS:
                return False
            rec["tags"].append(tag)
            return True
        if tag not in rec["tags"]:
            return False
        rec["tags"].remove(tag)
        return True


def apply_inverse(store, inv):
    op = inv["op"]
    rid = inv["id"]
    if op == "DEL":
        store.drop(rid)
        return True
    if op == "RESTORE":
        store.put(inv["rec"])
        return True
    if op == "FIELDS":
        rec = store.get(rid)
        if rec is None:
            return False
        rec["sev"] = inv["sev"]
        rec["ts"] = inv["ts"]
        rec["msg"] = inv["msg"]
        return True
    if op == "STATUS":
        rec = store.get(rid)
        if rec is None:
            return False
        rec["status"] = inv["status"]
        return True
    return False


def cmd_undo(store, hist, tokens):
    if len(tokens) != 1:
        return ["ERR ARG"]
    while hist.stack:
        inv = hist.stack.pop()
        op = inv["op"]
        rid = inv["id"]
        if op == "RMTAG":
            ok = hist.record(store, rid, inv["tag"], "remove")
        elif op == "ADDTAG":
            ok = hist.record(store, rid, inv["tag"], "add")
        else:
            ok = apply_inverse(store, inv)
        if ok:
            return ["UNDO " + op + " " + str(rid)]
    return ["ERR EMPTY"]


def cmd_history(store, hist, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    limit = parse_int(tokens[1])
    if limit is None or limit < 1 or limit > 500:
        return ["ERR ARG"]
    rows = []
    index = len(hist.entries) - 1
    while index >= 0 and len(rows) < limit:
        rows.append(hist.entries[index])
        index -= 1
    lines = ["HIST " + str(len(rows))]
    for entry in rows:
        lines.append(str(entry[0]) + " " + entry[1] + " " + str(entry[2]))
    return lines


def cmd_depth(hist):
    return ["DEPTH " + str(hist.depth())]
