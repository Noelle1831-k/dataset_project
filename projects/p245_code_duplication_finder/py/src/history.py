"""Bounded inverse-operation history and deterministic rollback."""

import store


def record(store_state, kind, old_block):
    entries = store_state["history"]
    entries.append({"kind": kind, "block": store.clone_block(old_block)})
    while len(entries) > store.MAX_HISTORY:
        entries.pop(0)


def undo(store_state):
    entries = store_state["history"]
    if not entries:
        return "ERR HISTORY", None
    entry = entries.pop()
    kind = entry["kind"]
    old = entry["block"]
    if kind == store.ADD:
        store.remove_block(store_state, old["id"])
    elif kind == store.UPDATE:
        store.replace_block(store_state, store.clone_block(old))
    elif kind == store.DELETE:
        store.insert_block(store_state, store.clone_block(old))
    return None, "OK UNDO {} {}".format(kind, old["id"])
