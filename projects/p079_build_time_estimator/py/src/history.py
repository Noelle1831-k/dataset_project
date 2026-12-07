"""Undo journal with inverse replay of successful committed actions."""

import store as store_mod


def init_history():
    """Create a bounded logical journal; Python does not need a hard cap."""
    return {"actions": []}


def record(hist, kind, ident, field=None, old=None, snapshot=None):
    """Append one inverse operation after a successful mutation."""
    hist["actions"].append(
        {
            "kind": kind,
            "id": ident,
            "field": field,
            "old": old,
            "snapshot": snapshot,
        }
    )


def cmd_undo(store, hist):
    """Pop and invert the newest action, returning one protocol line."""
    actions = hist["actions"]
    if not actions:
        return "ERR NO_UNDO"
    action = actions.pop()
    kind = action["kind"]
    ident = action["id"]
    if kind == "ADD":
        removed = store_mod.remove_item(store, ident)
        if removed is None:
            return "ERR NOT_FOUND"
        return "OK UNDO ADD " + ident
    if kind == "SET":
        item = store_mod.find_item(store, ident)
        if item is None or action["field"] is None:
            return "ERR NOT_FOUND"
        store_mod.set_field(item, action["field"], action["old"])
        return "OK UNDO SET " + ident
    if kind == "DEL":
        restored = store_mod.restore_item(store, action["snapshot"])
        if restored is None:
            return "ERR EXISTS"
        return "OK UNDO DEL " + ident
    return "ERR NO_UNDO"
