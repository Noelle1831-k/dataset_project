"""Bounded full-snapshot undo history for successful mutations."""

import parser
import store

MAX_HISTORY = 512
_HISTORY = []


def record(world):
    """Capture the world immediately before a successful state change."""
    if len(_HISTORY) >= MAX_HISTORY:
        _HISTORY.pop(0)
    _HISTORY.append(store.copy_world(world))


def clear_history():
    """Discard all snapshots, normally when INIT resets the world."""
    del _HISTORY[:]


def depth():
    """Return the number of currently replayable snapshots."""
    return len(_HISTORY)


def undo_command(world, tokens):
    """Restore the last k snapshots, rejecting all-or-nothing overflow."""
    if len(tokens) != 2:
        return False, "ARGS"
    count = parser.parse_int(tokens[1], 1, MAX_HISTORY)
    if count is None:
        return False, "TROOPS"
    if count > len(_HISTORY):
        return False, "NO_HISTORY"
    for _ in range(count):
        snapshot = _HISTORY.pop()
        world["provinces"] = snapshot["provinces"]
    return True, "UNDO %d" % count
