"""Undo stack storing inverse snapshots for every state mutation."""

import store

MAX_HISTORY = 1000


def record(state, kind, ex_id, snapshot):
    stack = state.get("history")
    if stack is None:
        stack = []
        state["history"] = stack
    if len(stack) >= MAX_HISTORY:
        stack.pop(0)
    stack.append({"kind": kind, "id": ex_id, "snap": snapshot})


def depth(state):
    return len(state.get("history", []))


def undo(state):
    stack = state.get("history", [])
    if not stack:
        return None
    action = stack.pop()
    kind = action["kind"]
    ex_id = action["id"]
    snap = action["snap"]
    if kind == "ADD":
        store.delete(state, ex_id)
    elif kind == "REMOVE":
        if snap is not None and len(state["exercises"]) < store.MAX_EXERCISES:
            state["exercises"].append(store.clone(snap))
    else:
        target = store.lookup(state, ex_id)
        if target is not None and snap is not None:
            store.restore(target, snap)
    return kind, ex_id


def peek_kind(state):
    stack = state.get("history", [])
    if not stack:
        return None
    return stack[-1]["kind"]


def clear(state):
    state["history"] = []
