"""Undo stack recording transitions and replaying their inverses."""

import parser

MAX_UNDO = 10000


class History:
    def __init__(self):
        self.records = []

    def reset(self):
        self.records = []

    def push(self, record):
        self.records.append(record)

    def depth(self):
        return len(self.records)

    def pop(self):
        if not self.records:
            return None
        return self.records.pop()


_HISTORY = History()


def reset():
    _HISTORY.reset()


def depth():
    return _HISTORY.depth()


def record_add(store, qid):
    _HISTORY.push({"op": "ADD", "qid": qid})


def record_update(store, qid, snapshot):
    _HISTORY.push({"op": "UPDATE", "qid": qid, "snapshot": snapshot})


def record_delete(store, qid):
    _HISTORY.push({"op": "DELETE", "qid": qid})


def apply_inverse(store, record):
    op = record["op"]
    qid = record["qid"]
    if op == "ADD":
        store.drop(qid)
        return True
    if op == "UPDATE":
        quest = store.find(qid)
        if quest is None:
            return False
        quest.restore(record["snapshot"])
        return True
    if op == "DELETE":
        return store.mark_deleted(qid, False)
    return False


def undo(store, count):
    applied = 0
    remaining = count
    while remaining > 0:
        record = _HISTORY.pop()
        if record is None:
            break
        if apply_inverse(store, record):
            applied += 1
        remaining -= 1
    return applied


def cmd_undo(store, args):
    if len(args) > 1:
        print("ERR BAD_ARGS")
        return
    count = 1
    if len(args) == 1:
        parsed = parser.parse_uint(args[0])
        if parsed is None:
            print("ERR BAD_ARGS")
            return
        if parsed > MAX_UNDO:
            print("ERR RANGE")
            return
        count = parsed
    applied = undo(store, count)
    print("UNDO %d" % applied)
