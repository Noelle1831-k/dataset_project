"""Inverse-action history for deterministic undo."""

import store as store_mod

MAX_HISTORY = 1000


def record(store, kind, ident, previous):
    if len(store["history"]) >= MAX_HISTORY:
        store["history"].pop(0)
    entry = {"kind": kind, "id": ident, "previous": store_mod.copy_item(previous) if previous else None}
    store["history"].append(entry)


def undo(store):
    if not store["history"]:
        return ["ERR EMPTY"]
    action = store["history"].pop()
    kind = action["kind"]
    ident = action["id"]
    if kind == "ADD":
        store_mod.remove_item(store, ident)
    elif kind == "UPDATE":
        if action["previous"] is not None:
            store_mod.replace_item(store, action["previous"])
    else:
        if action["previous"] is not None:
            store_mod.insert_item(store, action["previous"])
    return ["OK UNDO " + kind + " " + ident]
