"""State transitions for clips; every success records an inverse snapshot."""

from store import make_item
from ranking import score_of


def add_clip(store, history, item_id, duration_ms, quality, cuts):
    if store.contains(item_id):
        return "ERR DUPLICATE"
    item = make_item(item_id, duration_ms, quality, cuts)
    if not store.insert(item):
        return "ERR CAPACITY"
    history.push("ADD", item_id, None)
    return "OK ADD {} {}".format(item_id, score_of(item))


def edit_clip(store, history, item_id, cut_ms, transition_ms, boost):
    item = store.find(item_id)
    if item is None:
        return "ERR NOT_FOUND"
    previous = dict(item)
    item["cut_ms"] = cut_ms
    item["transition_ms"] = transition_ms
    item["boost"] = boost
    item["edits"] = item["edits"] + 1
    history.push("EDIT", item_id, previous)
    return "OK EDIT {} {}".format(item_id, score_of(item))


def delete_clip(store, history, item_id):
    item = store.find(item_id)
    if item is None:
        return "ERR NOT_FOUND"
    previous = dict(item)
    store.remove(item_id)
    history.push("DEL", item_id, previous)
    return "OK DEL {}".format(item_id)


def undo_clip(store, history):
    snapshot = history.pop()
    if snapshot is None:
        return "ERR UNDO_EMPTY"
    op = snapshot["op"]
    item_id = snapshot["id"]
    if op == "ADD":
        store.remove(item_id)
    else:
        previous = snapshot["previous"]
        if previous is not None:
            store.replace(dict(previous))
    return "OK UNDO {} {}".format(op, item_id)
