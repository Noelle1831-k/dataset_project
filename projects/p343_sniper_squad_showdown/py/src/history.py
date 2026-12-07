"""Undo stack built from full state snapshots."""

import store

MAX_HISTORY = 64


def push(state, stack):
    """Record the pre-command state, dropping the oldest entry when full."""
    if len(stack) >= MAX_HISTORY:
        stack.pop(0)
    stack.append(store.clone_state(state))
    return len(stack)


def depth(stack):
    """Number of restorable snapshots."""
    return len(stack)


def undo(state, stack, count):
    """Restore up to count snapshots, newest first; returns how many were used."""
    used = 0
    while used < count and len(stack) > 0:
        snap = stack.pop()
        state.clear()
        state.update(store.clone_state(snap))
        used += 1
    return used


def cmd_undo(state, toks, stack):
    """UNDO <n> rewinds the most recent mutating commands."""
    import parser
    if len(toks) != 2:
        return ["ERR SYNTAX"]
    ok_n, count = parser.parse_range(toks[1], 1, 32)
    if not ok_n:
        return ["ERR DOMAIN"]
    if depth(stack) == 0:
        return ["ERR STATE"]
    used = undo(state, stack, count)
    return ["OK UNDO %d tick %d" % (used, state["tick"])]


def is_mutating(command):
    """Commands that capture a snapshot before they run."""
    if command == "RECRUIT" or command == "TARGET":
        return True
    return command == "PLAN" or command == "STEP"
