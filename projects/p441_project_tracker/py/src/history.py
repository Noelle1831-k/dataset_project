"""Undo stack: records inverse snapshots and replays rollbacks."""

import store

stack = []


def reset():
    del stack[:]


def depth():
    return len(stack)


def record(kind, snapshot, tid):
    snap = None
    if snapshot is not None:
        snap = dict(snapshot)
    stack.append({"kind": kind, "id": tid, "snap": snap})


def peek_kind():
    if not stack:
        return ""
    return stack[-1]["kind"]


def _apply(entry):
    kind = entry["kind"]
    if kind == "ADD":
        store.remove_by_id(entry["id"])
        return True
    if kind == "DEL":
        return store.restore_task(entry["snap"])
    idx = store.find_index(entry["id"])
    if idx < 0:
        return False
    store.replace_at(idx, entry["snap"])
    return True


def undo(n):
    total = len(stack)
    if n < 1 or n > total:
        return None
    applied = 0
    while applied < n:
        entry = stack.pop()
        if not _apply(entry):
            return None
        applied += 1
    return applied, len(stack)
