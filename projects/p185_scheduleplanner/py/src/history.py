"""LIFO snapshot stack used to roll the planner back to earlier state."""

import store

MAX_HISTORY = 100


def push(state, snap):
    stack = state["hist"]
    if len(stack) >= MAX_HISTORY:
        stack.pop(0)
    stack.append(snap)
    return len(stack)


def depth(state):
    return len(state["hist"])


def peek(state):
    stack = state["hist"]
    if not stack:
        return None
    return stack[-1]


def undo(state):
    stack = state["hist"]
    if not stack:
        return "NO_UNDO"
    snap = stack.pop()
    store.restore(state, snap)
    return None


def clear(state):
    state["hist"] = []
    return True


def replay_depth(state, steps):
    total = 0
    while steps > 0 and depth(state) > 0:
        stack = state["hist"]
        snap = stack.pop()
        store.restore(state, snap)
        total += 1
        steps -= 1
    return total
