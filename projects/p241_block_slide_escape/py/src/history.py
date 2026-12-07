"""Undo snapshots and inverse replay."""

import store


def push_snapshot(state):
    state["history"].append(store.snapshot_core(state))


def history_depth(state):
    return len(state["history"])


def can_undo(state, count):
    return 1 <= count <= len(state["history"])


def undo(state, count):
    depth = len(state["history"])
    if count < 1:
        return False
    if count > depth:
        return False
    target = state["history"][depth - count]
    keep = depth - count
    while len(state["history"]) > keep:
        state["history"].pop()
    store.restore_core(state, target)
    state["stats"]["undos"] += 1
    return True
