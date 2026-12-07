"""Bounded snapshot stack implementing single step undo of the match."""

import copy

MAX_HISTORY = 64


def count(stack):
    return len(stack)


def available(stack):
    if len(stack) == 0:
        return False
    return True


def push(state, stack):
    if len(stack) >= MAX_HISTORY:
        stack.pop(0)
    stack.append(copy.deepcopy(state))


def undo(state, stack):
    if not state["ready"]:
        return "NOINIT"
    if not available(stack):
        return "UNDO"
    saved = stack.pop()
    state.clear()
    state.update(saved)
    return None


def reset(stack):
    stack.clear()
