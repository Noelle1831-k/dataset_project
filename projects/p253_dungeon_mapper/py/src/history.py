"""Bounded snapshot history and single-step rollback."""
from parser import CliError
import store


def is_empty(state):
    return len(state["history"]) == 0


def trim(state):
    removed = 0
    while len(state["history"]) > store.MAX_HISTORY:
        state["history"].pop(0)
        removed += 1
    return removed


def record(state):
    snap = store.snapshot_map(state)
    state["history"].append(snap)
    trim(state)
    return len(state["history"])


def undo(state):
    store.ensure_ready(state)
    if is_empty(state):
        raise CliError("EMPTY_HISTORY")
    snap = state["history"].pop()
    store.restore_map(state, snap)
    return snap


def depth(state):
    return len(state["history"])
