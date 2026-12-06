"""Undo stack that records inverse mutations in last-in first-out order."""

import store

MAX_HISTORY = 4096
entries = []


def reset():
    del entries[:]


def push_list_add(list_id):
    record({"kind": "LIST_ADD", "list_id": list_id})


def push_item_add(item_id):
    record({"kind": "ITEM_ADD", "item_id": item_id})


def push_item_update(item):
    record(
        {
            "kind": "ITEM_UPDATE",
            "item_id": item["id"],
            "qty": item["qty"],
            "price": item["price"],
            "priority": item["priority"],
        }
    )


def push_item_remove(item):
    record({"kind": "ITEM_REMOVE", "item_id": item["id"], "record": dict(item)})


def push_check(item_id):
    record({"kind": "CHECK", "item_id": item_id})


def record(entry):
    """Append an inverse action, discarding the oldest one when full."""
    if len(entries) >= MAX_HISTORY:
        del entries[0]
    entries.append(entry)


def depth():
    return len(entries)


def undo():
    """Replay the newest inverse action and echo the reverted command name."""
    if not entries:
        print("ERR EMPTY_HISTORY")
        return
    entry = entries.pop()
    kind = entry["kind"]
    if kind == "LIST_ADD":
        store.remove_list(entry["list_id"])
    elif kind == "ITEM_ADD":
        store.remove_item(entry["item_id"])
    elif kind == "ITEM_UPDATE":
        target = store.find_item(entry["item_id"])
        if target is not None:
            target["qty"] = entry["qty"]
            target["price"] = entry["price"]
            target["priority"] = entry["priority"]
    elif kind == "ITEM_REMOVE":
        store.add_item(entry["record"])
    elif kind == "CHECK":
        target = store.find_item(entry["item_id"])
        if target is not None:
            target["done"] = 0
    print("OK UNDO " + kind)
