"""Undo stack: action recording and inverse state replay."""

import store


def record(state, entry):
    """Push a mutation entry, keeping at most MAX_HISTORY entries."""
    state["history"].append(entry)
    while len(state["history"]) > store.MAX_HISTORY:
        state["history"].pop(0)


def pop_entry(state):
    if len(state["history"]) == 0:
        return None
    return state["history"].pop()


def undo(state):
    """Replay the inverse of the most recent mutation."""
    entry = pop_entry(state)
    if entry is None:
        return ["ERR EMPTY"]
    kind = entry["kind"]
    if kind == "ADD":
        pending = entry["ids"]
        removed = 0
        for fid in pending:
            folder = store.find_folder(state, fid)
            if folder is not None:
                store.remove_folder(state, folder)
                removed += 1
        return ["OK UNDO ADD %d" % removed]
    if kind == "UPD":
        folder = store.find_folder(state, entry["id"])
        if folder is not None:
            folder["size"] = entry["size"]
            folder["files"] = entry["files"]
        return ["OK UNDO UPD %d" % entry["id"]]
    restored = 0
    for row in entry["records"]:
        if store.find_folder(state, row["id"]) is None:
            store.insert_folder(state, dict(row))
            restored += 1
    return ["OK UNDO DEL %d" % restored]
