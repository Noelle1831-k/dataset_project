"""Undo stack: snapshot capture before mutations and inverse replay."""

from store import MAX_HISTORY, copy_state, restore_state


def push_history(state, label):
    stack = state["history"]
    entry = {"label": label, "snap": copy_state(state)}
    stack.append(entry)
    while len(stack) > MAX_HISTORY:
        stack.pop(0)


def depth(state):
    return len(state["history"])


def last_label(state):
    stack = state["history"]
    if len(stack) == 0:
        return "NONE"
    return stack[len(stack) - 1]["label"]


def cmd_undo(state, args):
    if len(args) != 0:
        return "ERR ARG_COUNT"
    stack = state["history"]
    if len(stack) == 0:
        return "ERR NO_HISTORY"
    entry = stack.pop()
    restore_state(state, entry["snap"])
    state["history"] = stack
    return "OK UNDO cmd=%s" % entry["label"]
