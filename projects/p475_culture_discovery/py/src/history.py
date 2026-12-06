"""Undo stack and inverse state replay."""

from store import copy_entry, store_insert, store_remove


def new_history():
    return []


def record_action(history, action, item_id, before):
    history.append({
        "action": action,
        "id": item_id,
        "before": copy_entry(before),
    })


def history_depth(history):
    return len(history)


def undo_last(store, history):
    if not history:
        return None
    record = history.pop()
    action = record["action"]
    item_id = record["id"]
    before = record["before"]
    if action == "ADD":
        store_remove(store, item_id)
    elif action == "UPDATE":
        if before is not None:
            store["items"][item_id] = copy_entry(before)
    elif action == "DELETE":
        if before is not None and item_id not in store["items"]:
            store_insert(store, before)
    store["order"] += 1
    return record


def peek_action(history):
    if not history:
        return None
    last = history[-1]
    return (last["action"], last["id"])
