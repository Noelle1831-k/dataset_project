"""Undo journal: records mutation inverses and replays rollbacks."""

from store import Record


def snapshot(rec):
    if rec is None:
        return None
    return Record(rec.file_id, rec.module, rec.total, rec.covered)


def push_entry(history, kind, file_id, prev):
    entry = {"kind": kind, "id": file_id, "prev": prev}
    history.append(entry)
    if len(history) > 4096:
        history.pop(0)


def entry_count(history):
    return len(history)


def undo(store, history, n):
    applied = 0
    while applied < n and len(history) > 0:
        entry = history.pop()
        kind = entry["kind"]
        if kind == "ADD":
            store.remove(entry["id"])
        elif kind == "UPD":
            rec = store.find(entry["id"])
            if rec is not None and entry["prev"] is not None:
                rec.covered = entry["prev"].covered
        else:
            if entry["prev"] is not None:
                store.insert(snapshot(entry["prev"]))
        applied += 1
    return applied
