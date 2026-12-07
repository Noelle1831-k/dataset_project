"""Snapshot stack providing single-step rollback of successful mutations."""

HISTORY_LIMIT = 200
STACK = []


def clear():
    del STACK[:]


def record(state, name):
    """Capture the pre-mutation state so UNDO can replay it."""
    if len(STACK) >= HISTORY_LIMIT:
        del STACK[0]
    STACK.append((name, state.snapshot()))


def depth():
    return len(STACK)


def undo(state):
    """Restore the newest snapshot and return the undone command name."""
    if not STACK:
        return None
    name, snapshot = STACK.pop()
    state.restore(snapshot)
    return name


def peek_name():
    if not STACK:
        return None
    return STACK[-1][0]
