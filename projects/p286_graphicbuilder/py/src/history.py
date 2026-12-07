"""Bounded mutation journal with exact inverse replay."""

from store import clone_shape, find_index, insert_at, remove_at

MAX_HISTORY = 1000


def push_history(state, entry):
    """Append one inverse record and evict the oldest when saturated."""
    state["history"].append(entry)
    if len(state["history"]) > MAX_HISTORY:
        del state["history"][0]


def record_add(state, shape_id):
    """Undo of creation removes the shape."""
    push_history(state, {"kind": "add", "id": shape_id})


def record_update(state, before):
    """Undo of update reinstates the prior complete record."""
    push_history(state, {"kind": "update", "before": clone_shape(before)})


def record_delete(state, index, before):
    """Undo of deletion restores the former array position."""
    push_history(state, {"kind": "delete", "index": index, "before": clone_shape(before)})


def undo_state(state):
    """Replay one inverse record and report the resulting shape count."""
    if not state["history"]:
        return "ERR EMPTY"
    entry = state["history"].pop()
    if entry["kind"] == "add":
        index = find_index(state["shapes"], entry["id"])
        if index >= 0:
            remove_at(state["shapes"], index)
    elif entry["kind"] == "update":
        before = entry["before"]
        index = find_index(state["shapes"], before["id"])
        if index >= 0:
            state["shapes"][index] = clone_shape(before)
    else:
        insert_at(state["shapes"], entry["index"], clone_shape(entry["before"]))
    return "OK " + str(len(state["shapes"]))
