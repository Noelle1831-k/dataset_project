"""Bounded undo stack: capture a snapshot before every mutating command."""

from store import MAX_HISTORY, clone_state, restore_state


def push_snapshot(state, label):
    stack = state["history"]
    while len(stack) >= MAX_HISTORY:
        stack.pop(0)
    snap = clone_state(state)
    snap["label"] = label
    stack.append(snap)
    return True


def drop_snapshot(state):
    stack = state["history"]
    if not stack:
        return None
    snap = stack.pop()
    return snap.get("label")


def undo_last(state):
    stack = state["history"]
    if not stack:
        return None
    snap = stack.pop()
    label = snap.get("label")
    restore_state(state, snap)
    return label


def depth(state):
    total = 0
    for _entry in state["history"]:
        total += 1
    return total
