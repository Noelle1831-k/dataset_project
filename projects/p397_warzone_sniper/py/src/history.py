"""Bounded snapshot history used by the mission-wide undo command."""

from store import MAX_HISTORY, clone_state


def clear(history):
    """Discard all snapshots, normally when a fresh mission is initialized."""
    history.clear()


def record(history, state):
    """Push a deep snapshot before a validated state transition."""
    if len(history) >= MAX_HISTORY:
        history.pop(0)
    history.append(clone_state(state))


def depth(history):
    """Expose the number of currently replayable actions."""
    return len(history)


def restore(history, state, steps):
    """Replay exactly steps snapshots backwards, updating state in place."""
    if steps < 1 or steps > len(history):
        return False
    for _ in range(steps):
        snapshot = history.pop()
        state.clear()
        state.update(snapshot)
    return True
