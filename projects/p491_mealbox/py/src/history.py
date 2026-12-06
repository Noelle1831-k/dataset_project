"""Undo stack: frame recording plus inverse replay of every mutation kind."""

import store


def record(state, frame):
    """Push one inverse-action frame, keeping the stack bounded."""
    if len(state["history"]) >= store.MAX_HISTORY:
        return False
    state["history"].append(frame)
    return True


def stack_depth(state):
    return len(state["history"])


def restore_box(box, frame):
    """Reapply the status, money and slot snapshot captured before the op."""
    box["status"] = frame["prev_status"]
    box["subtotal"] = frame["prev_subtotal"]
    box["total"] = frame["prev_total"]
    box["slot"] = frame["prev_slot"]
    return True


def undo_last(state):
    """Pop the newest frame and invert it; return the reverted kind or None."""
    if len(state["history"]) == 0:
        return None
    frame = state["history"].pop()
    kind = frame["kind"]
    if kind == "DISH":
        store.remove_dish(state, frame["a"])
    elif kind == "BOX":
        store.remove_box(state, frame["a"])
    elif kind == "PICK":
        box = store.find_box(state, frame["a"])
        if box is not None:
            index = frame["index"]
            if index >= 0 and index < len(box["picks"]) and box["picks"][index] == frame["b"]:
                del box["picks"][index]
            else:
                fallback = store.pick_index(box, frame["b"])
                if fallback >= 0:
                    del box["picks"][fallback]
    elif kind == "DROP":
        box = store.find_box(state, frame["a"])
        if box is not None:
            index = frame["index"]
            if index < 0 or index > len(box["picks"]):
                index = len(box["picks"])
            box["picks"].insert(index, frame["b"])
    elif kind == "CONFIRM" or kind == "CANCEL":
        box = store.find_box(state, frame["a"])
        if box is not None:
            restore_box(box, frame)
    else:
        return None
    return kind
