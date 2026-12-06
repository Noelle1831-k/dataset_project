"""Bounded undo stack with inverse actions for all shape mutations."""

import store


def record(state, action, shape):
    """Record a snapshot before a successful state transition."""
    state["history"].append({
        "type": action,
        "shape": store.copy_shape(shape),
    })
    if len(state["history"]) > store.MAX_HISTORY:
        state["history"].pop(0)


def undo(state):
    """Pop one record and replay its inverse; return the consumed record."""
    if len(state["history"]) == 0:
        return None
    rec = state["history"].pop()
    shape = rec["shape"]
    if rec["type"] == "DEF":
        index = store.find_index(state, shape["id"])
        if index >= 0:
            store.remove_at(state, index)
        return rec
    index = store.find_index(state, shape["id"])
    restored = store.copy_shape(shape)
    if index >= 0:
        state["shapes"][index] = restored
    elif not store.add_shape(state, restored):
        return "FULL"
    return rec


def cmd_undo(state, toks):
    """Handle the protocol command and report the reverted action."""
    if len(toks) != 1:
        print("ERR SYNTAX")
        return False
    rec = undo(state)
    if rec is None:
        print("ERR EMPTY")
        return False
    if rec == "FULL":
        print("ERR FULL")
        return False
    print("OK UNDO %s %s" % (rec["type"], rec["shape"]["id"]))
    return True
