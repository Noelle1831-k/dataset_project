"""Bounded undo stack storing complete pre-action state snapshots."""

import store

MAX_HISTORY = 512


def can_undo(state):
    return len(state["history"]) > 0


def prune_history(state):
    excess = len(state["history"]) - MAX_HISTORY
    for _ in range(excess):
        state["history"].pop(0)


def push_history(state):
    snapshot = store.snapshot_state(state)
    state["history"].append(snapshot)
    prune_history(state)


def undo_command(state):
    if not can_undo(state):
        print("ERR NO_HISTORY")
        return
    snapshot = state["history"].pop()
    store.restore_state(state, snapshot)
    state["undos"] += 1
    print("OK UNDO actions=%d oxygen=%d" % (state["ops"], state["oxygen"]))
