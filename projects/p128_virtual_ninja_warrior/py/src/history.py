"""Undo stack: record pre-mutation snapshots and replay them."""

import store


def record(state):
    stack = state["history"]
    if len(stack) >= store.MAX_HISTORY:
        del stack[0]
    saved = store.snapshot(state)
    stack.append(saved)


def depth(state):
    return len(state["history"])


def undo(state):
    stack = state["history"]
    if len(stack) == 0:
        return None
    saved = stack.pop()
    saved["history"] = stack
    tick = saved["tick"]
    state.clear()
    state.update(saved)
    return tick


def clear(state):
    state["history"] = []
    return 0
