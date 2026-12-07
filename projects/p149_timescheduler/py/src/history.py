"""Bounded snapshot stack supporting deterministic undo."""

from store import clone_state, restore_state, HISTORY_LIMIT


def record(state, command):
    snapshot = clone_state(state)
    entry = {"command": command, "snapshot": snapshot}
    state["history"].append(entry)
    if len(state["history"]) > HISTORY_LIMIT:
        state["history"].pop(0)


def undo(state):
    if not has_history(state):
        return None
    entry = state["history"].pop()
    command = entry["command"]
    restore_state(state, entry["snapshot"])
    return command


def has_history(state):
    return depth(state) > 0


def depth(state):
    return len(state["history"])


def peek_command(state):
    if len(state["history"]) == 0:
        return None
    return state["history"][-1]["command"]
