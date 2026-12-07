"""Bounded undo stack: records inverse snapshots and replays them."""

from store import clone_item


def push(store, action, snapshot, item_id=None):
    extra = {"alerts": store.alerts, "threshold": store.threshold, "id": item_id}
    if snapshot is not None:
        extra["id"] = snapshot["id"]
    return store.push(action, snapshot, extra)


def depth(store):
    return len(store.history)


def undo(tokens, store):
    if len(tokens) != 0:
        return "ERR SYNTAX"
    return apply_undo(store)


def apply_undo(store):
    entry = store.pop()
    if entry is None:
        return "ERR EMPTY"
    extra = entry["extra"]
    store.alerts = extra["alerts"]
    store.threshold = extra["threshold"]
    action = entry["action"]
    snapshot = entry["item"]
    if action == "ADD":
        target = extra["id"]
        if target is not None:
            store.remove(target)
    elif action == "DEL":
        if snapshot is not None:
            store.put(clone_item(snapshot))
    elif action == "SET":
        pass
    else:
        if snapshot is not None:
            store.put(clone_item(snapshot))
    return "OK UNDO %s" % action
