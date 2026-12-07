"""Bounded snapshot undo stack and inverse replay."""

from store import clone_state, restore_state

MAX_HISTORY = 1000
HISTORY = []


def record_state(state):
    if len(HISTORY) >= MAX_HISTORY:
        HISTORY.pop(0)
    HISTORY.append(clone_state(state))


def depth():
    return len(HISTORY)


def clear_history():
    del HISTORY[:]


def undo_command(state, tokens):
    if len(tokens) != 2:
        return "ERR SYNTAX"
    from parser import parse_uint
    count = parse_uint(tokens[1], 1, MAX_HISTORY)
    if count is None:
        return "ERR RANGE"
    if not HISTORY:
        return "ERR UNDO_EMPTY"
    done = 0
    while done < count and HISTORY:
        snapshot = HISTORY.pop()
        restore_state(state, snapshot)
        done += 1
    return "UNDONE {} {}".format(done, len(HISTORY))
