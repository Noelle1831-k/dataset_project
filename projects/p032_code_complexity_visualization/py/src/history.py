"""Undo stack that replays inverse state snapshots."""

import store

MAX_HISTORY = 4096


def record(state, action, snapshot):
    stack = state["undo"]
    if len(stack) >= MAX_HISTORY:
        stack.pop(0)
    stack.append({"action": action, "snapshot": snapshot})
    return len(stack)


def can_undo(state):
    return len(state["undo"]) > 0


def pending(state):
    if not can_undo(state):
        return None
    return state["undo"][-1]["action"]


def undo(state):
    if not can_undo(state):
        return "ERR UNDO"
    entry = state["undo"].pop()
    store.restore(state, entry["snapshot"])
    return "OK UNDO " + entry["action"]
