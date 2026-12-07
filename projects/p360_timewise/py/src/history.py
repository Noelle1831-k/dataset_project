"""Undo stack recording inverse operations for every mutation."""

import store

HISTORY_LIMIT = 1000


def new_history():
    """Fresh empty history buffer."""
    return {"stack": []}


def depth(hist):
    """Number of replayable records."""
    return len(hist["stack"])


def record(hist, kind, payload):
    """Push one inverse record, dropping the oldest beyond the limit."""
    entry = {"kind": kind, "payload": payload}
    hist["stack"].append(entry)
    while len(hist["stack"]) > HISTORY_LIMIT:
        hist["stack"].pop(0)


def undo(db, hist):
    """Replay the newest inverse operation and report it."""
    if len(hist["stack"]) == 0:
        return "ERR EMPTY"
    entry = hist["stack"].pop()
    kind = entry["kind"]
    payload = entry["payload"]
    task_id = payload["id"]
    if kind == "ADD":
        removed = store.remove_task(db, task_id)
        if removed is None:
            return "ERR STATE"
        return "OK UNDO ADD " + str(task_id)
    if kind == "UPDATE":
        old = payload["old"]
        if not store.replace_task(db, store.clone_task(old)):
            return "ERR STATE"
        return "OK UNDO UPDATE " + str(task_id)
    if kind == "DEL":
        task = store.clone_task(payload["task"])
        if not store.insert_task(db, task):
            return "ERR STATE"
        return "OK UNDO DEL " + str(task_id)
    if kind == "DONE":
        old = payload["old"]
        if not store.replace_task(db, store.clone_task(old)):
            return "ERR STATE"
        return "OK UNDO DONE " + str(task_id)
    return "ERR STATE"
